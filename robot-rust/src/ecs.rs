//! High-level interfaces to the robot.

use std::marker::PhantomData;
use std::time::{Duration, Instant};

use bevy_ecs::prelude::*;
use bevy_ecs::schedule::{ScheduleLabel, SingleThreadedExecutor};
use bevy_ecs::system::{ScheduleSystem, SystemParam};
use derive_more::Display;
use num_enum::TryFromPrimitive;

use crate::commands::CommandInternal;
#[cfg(feature = "ctre")]
use crate::ffi;
use crate::prelude::*;
use crate::sim::runtime::{BasicRuntime, SimRuntime};
use crate::{ds, hal};

/// Where this code is running.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Display)]
#[non_exhaustive]
pub enum Model {
    /// This code is running on SystemCore.
    Competition,
    /// This code is running on some other device.
    Simulation,
}

/// The current mode of the robot program.
#[derive(Debug, Clone, Copy, PartialEq, Eq, Display, Default)]
#[non_exhaustive]
pub enum Mode {
    #[default]
    None,
    Disabled,
    Autonomous,
    Teleop,
    Utility,
}

/// Exactly which part of the field the robot (or at least the driver station)
/// is on.
#[derive(TryFromPrimitive, Debug, Clone, Copy)]
#[repr(i32)]
pub enum AllianceStation {
    Unknown = 0,
    Red1 = 1,
    Red2 = 2,
    Red3 = 3,
    Blue1 = 4,
    Blue2 = 5,
    Blue3 = 6,
}

impl AllianceStation {
    pub fn to_alliance(&self) -> Alliance {
        match *self {
            AllianceStation::Unknown => Alliance::Unknown,
            AllianceStation::Red1 => Alliance::Red,
            AllianceStation::Red2 => Alliance::Red,
            AllianceStation::Red3 => Alliance::Red,
            AllianceStation::Blue1 => Alliance::Blue,
            AllianceStation::Blue2 => Alliance::Blue,
            AllianceStation::Blue3 => Alliance::Blue,
        }
    }
}

/// The current alliance the robot is on. See [`AllianceStation`] for the
/// specific side of the alliance.
#[derive(Debug, Clone, Copy)]
pub enum Alliance {
    Unknown,
    Red,
    Blue,
}

/// System information provided by the HAL.
#[derive(Debug, Clone, Default)]
#[non_exhaustive]
pub struct SystemInfo {
    /// If this system information is valid.
    pub valid: bool,
    /// If the system outputs are currently active.
    pub active: bool,
    /// If the system is in a browned out state.
    pub brownout: bool,
    /// The number of times the system has been disabled due to communication
    /// errors with the Dirver Station.
    ///
    /// On Systemcore the count is kept by the communication daemon, so it
    /// persists across robot program restarts.
    pub comms_disable_count: i32,
    /// The number of times the system has entered a brownout.
    pub brownout_count: i32,
    pub cpu_utilization: f64,
    /// The amount of RAM currently available, in bytes.
    pub ram_available: i64,
    /// The amount of storage currently available, in bytes.
    pub storage_available: i64,
    /// The team number, for example 3636.
    pub team_number: i32,
}

impl AutoLog for SystemInfo {
    fn append_to(self, logger: &mut Logger, path: &str) {
        logger.append_value(&format!("{path}/Valid"), self.valid);
        logger.append_value(&format!("{path}/Active"), self.active);
        logger.append_value(&format!("{path}/Brownout"), self.brownout);
        logger.append_value(
            &format!("{path}/Comms Disable Count"),
            self.comms_disable_count,
        );
        logger.append_value(&format!("{path}/Brownout Count"), self.brownout_count);
        logger.append_value(&format!("{path}/CPU Utilization"), self.cpu_utilization);
        logger.append_value(&format!("{path}/RAM Available (bytes)"), self.ram_available);
        logger.append_value(
            &format!("{path}/Storage Available (bytes)"),
            self.storage_available,
        );
    }
}

/// Ran at the start of the robot program.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct Init;

/// Ran when the robot enters the disabled mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct DisabledInit;

/// Ran when the robot enters the teleop mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TeleopInit;

/// Ran when the robot enters the autonomous mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct AutonomousInit;

/// Ran when the robot enters the test mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TestInit;

/// Ran when the robot exits the disabled mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct DisabledExit;

/// Ran when the robot exits the teleop mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TeleopExit;

/// Ran when the robot exits the autonomous mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct AutonomousExit;

/// Ran when the robot exits the test mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TestExit;

/// Ran every ~20ms.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct Periodic;

/// Ran every ~20ms when the robot is in the disabled mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct DisabledPeriodic;

/// Ran every ~20ms when the robot is in the autonomous mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct AutonomousPeriodic;

/// Ran every ~20ms when the robot is in the teleop mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TeleopPeriodic;

/// Ran every ~20ms when the robot is in the test mode.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct TestPeriodic;

/// Ran every ~20ms after user code to update the simulator state.
#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub struct SimulatorPeriodic;

#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub(crate) struct CommandsPeriodic;

#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub(crate) struct CompoundCommandsPeriodic;

#[derive(ScheduleLabel, Debug, Clone, PartialEq, Eq, Hash)]
pub(crate) struct CommandTriggers;

/// Used as an input to a system, gets a reference to any resource registered
/// with [`State::insert_resource`].
pub type Resource<'a, T> = NonSend<'a, T>;

/// Used as an input to a system, gets a mutable reference to any resource
/// registered with [`State::insert_resource`].
pub type ResourceMut<'a, T> = NonSendMut<'a, T>;

/// Used to setup a robot program. See the book to learn how this is used.
///
/// There are some resources that are automatically set up for you:
///
/// - [`Model`]
/// - [`Mode`]
/// - [`Alliance`]
/// - [`AllianceStation`]
/// - [`SystemInfo`]
pub struct State<R: SimRuntime = BasicRuntime> {
    world: World,
    runtime: Option<R>,
}

impl<R: SimRuntime> State<R> {
    /// Create a new state. Can fail if the HAL fails to initialize.
    ///
    /// This method initializes the [`Logger`] resource, configuring it to use
    /// networktables. If you want to change this functionality, insert it
    /// again.
    pub fn new() -> Option<Self> {
        if !hal::init() {
            println!("HAL failed to initialize.");
            return None;
        }
        hal::start();

        let _ = *crate::math::START_TIME;

        let mut world = World::new();

        let mut schedules = world.get_resource_or_init::<Schedules>();
        schedules.insert(Schedule::new(Init));
        schedules.insert(Schedule::new(DisabledInit));
        schedules.insert(Schedule::new(TeleopInit));
        schedules.insert(Schedule::new(AutonomousInit));
        schedules.insert(Schedule::new(TestInit));
        schedules.insert(Schedule::new(DisabledExit));
        schedules.insert(Schedule::new(TeleopExit));
        schedules.insert(Schedule::new(AutonomousExit));
        schedules.insert(Schedule::new(TestExit));
        schedules.insert(Schedule::new(Periodic));
        schedules.insert(Schedule::new(DisabledPeriodic));
        schedules.insert(Schedule::new(TeleopPeriodic));
        schedules.insert(Schedule::new(AutonomousPeriodic));
        schedules.insert(Schedule::new(TestPeriodic));
        schedules.insert(Schedule::new(CommandsPeriodic));
        schedules.insert(Schedule::new(CompoundCommandsPeriodic));
        schedules.insert(Schedule::new(CommandTriggers));
        schedules.insert(Schedule::new(SimulatorPeriodic));

        world.insert_non_send(Logger::new("log.wpilog", true));

        #[cfg(not(simulation))]
        let model = Model::Competition;
        #[cfg(simulation)]
        let model = Model::Simulation;
        world.insert_non_send(model);
        world.insert_non_send(Mode::None);
        world.insert_non_send(SystemInfo::default());
        world.insert_non_send(ds::MatchState::get());

        Self::insert_alliance(&mut world);

        Some(Self {
            world,
            runtime: None,
        })
    }

    /// Subscribe to [tracing] logs, printing them out.
    pub fn subscribe(&self) {
        let subscriber = tracing_subscriber::FmtSubscriber::new();
        tracing::subscriber::set_global_default(subscriber).unwrap();
    }

    /// Step the program once. This is useful for testing.
    pub fn step(&mut self) -> Result<(), hal::HALError> {
        #[cfg(simulation)]
        hal::sim_before_periodic();

        let &model = self.world.non_send::<Model>();

        if !ds::refresh() {
            warn!("DS failed to refresh data.");
            std::thread::sleep(Duration::from_millis(20));
            return Ok(()); // TODO: better error reporting
        }

        let word = hal::ControlWord::new().unwrap();
        hal::observe(word);

        let mode = if word.disabled() {
            Mode::Disabled
        } else if word.robot_mode().autonomous() {
            Mode::Autonomous
        } else if word.robot_mode().teleoperated() {
            Mode::Teleop
        } else if word.robot_mode().utility() {
            Mode::Utility
        } else {
            Mode::None
        };

        *self.world.non_send_mut::<SystemInfo>() = SystemInfo {
            valid: true,
            active: hal::get_system_active()?,
            brownout: hal::get_browned_out()?,
            comms_disable_count: hal::get_comms_disable_count()?,
            brownout_count: hal::get_brownout_count()?,
            cpu_utilization: hal::get_cpu_utilization()?,
            ram_available: hal::get_ram_available()?,
            storage_available: hal::get_storage_available()?,
            team_number: hal::get_team_number(),
        };

        Self::insert_alliance(&mut self.world);
        *self.world.non_send_mut::<Mode>() = mode;
        *self.world.non_send_mut::<ds::MatchState>() = ds::MatchState::get();

        // to ensure commands are updated for the compound commands, and
        // that they get updated after compound commands
        // modify them.
        self.world.run_schedule(CommandTriggers);
        self.world.run_schedule(CommandsPeriodic);
        self.world.run_schedule(CompoundCommandsPeriodic);

        let last_mode = *self.world.non_send::<Mode>();
        if mode != last_mode {
            debug!("Exit mode {last_mode} into {mode}");
            match last_mode {
                Mode::Disabled => self.world.run_schedule(DisabledExit),
                Mode::Autonomous => self.world.run_schedule(AutonomousExit),
                Mode::Teleop => self.world.run_schedule(TeleopExit),
                Mode::Utility => self.world.run_schedule(TestExit),
                _ => {}
            }

            match mode {
                Mode::Disabled => self.world.run_schedule(DisabledInit),
                Mode::Autonomous => self.world.run_schedule(AutonomousInit),
                Mode::Teleop => self.world.run_schedule(TeleopInit),
                Mode::Utility => self.world.run_schedule(TestInit),
                _ => {}
            }
        }

        match mode {
            Mode::Disabled => self.world.run_schedule(DisabledPeriodic),
            Mode::Autonomous => self.world.run_schedule(AutonomousPeriodic),
            Mode::Teleop => self.world.run_schedule(TeleopPeriodic),
            Mode::Utility => self.world.run_schedule(TestPeriodic),
            _ => {}
        }

        self.world.run_schedule(Periodic);

        if model == Model::Simulation {
            self.world.run_schedule(SimulatorPeriodic);
            std::thread::sleep(Duration::from_millis(20));
        }

        #[cfg(simulation)]
        hal::sim_after_periodic();

        Ok(())
    }

    /// Run the main loop, starting by running the Init schedule. The loop
    /// follows a specific order:
    ///
    /// - Refresh DS data.
    /// - Update commands data.
    /// - Run *Exit schedules.
    /// - Run *Init schedules.
    /// - Run *Periodic schedules.
    /// - Run Periodic schedule.
    pub fn run(&mut self) {
        let &model = self.world.non_send::<Model>();
        info!("Running in {model} mode.");

        if model == Model::Simulation && self.runtime.is_none() {
            warn!("Robot code is in simulation but no simulation runtime has been applied.");
            warn!("Use state.set_runtime(BasicRuntime) for a basic simulation runtime.")
        }

        debug!("Run user init code.");
        self.world.run_schedule(Init);

        loop {
            match self.step() {
                Ok(_) => (),
                Err(err) => {
                    error!("Program step failed: {}", err.message)
                }
            }
        }
    }

    /// Set the simulation runtime that will be used in simulation. WPILib
    /// style simulation, you can use [BasicRuntime]. This function does nothing
    /// when not in simulation.
    pub fn set_runtime(&mut self, #[allow(unused)] mut runtime: R) {
        #[cfg(simulation)]
        {
            if let Some(_) = &self.runtime {
                panic!("Simulation runtime set when it already was set!")
            }
            info!("Initializing simulation runtime {}", R::NAME);
            runtime.init(self);
            self.runtime = Some(runtime);
        }
    }

    /// Add a system(s) that will run on a schedule. See the book chapter called
    /// `3. Systems, Resources, and Schedules` if you don't know what this is.
    pub fn add_systems<L: ScheduleLabel + Clone, M, S: IntoScheduleConfigs<ScheduleSystem, M>>(
        &mut self,
        label: L,
        systems: S,
    ) {
        StateRes::new(&mut self.world).add_systems(label, systems);
    }

    /// Insert a resource that can be used by systems using `Resource<R>` or
    /// `ResourceMut<R>`. See the book chapter called `3. Systems, Resources,
    /// and Schedules` if you don't know what this is.
    pub fn insert_resource<T: 'static>(&mut self, resource: T) {
        StateRes::new(&mut self.world).insert_resource(resource);
    }

    /// Register a command. Registering a command doesn't run it, it just spawns
    /// it in in a disabled state. If you would like to enable the command
    /// immediately, call `.enabled()` on the output of this function.
    ///
    /// Under the hood, a command is just a resource. But
    /// this also registers a special system that will help update all the
    /// command's values.
    pub fn register_command<C: 'static>(&'_ mut self, command: C) -> CommandSettings<'_, C> {
        self.insert_resource(CommandInternal::new(command));
        self.add_systems(CommandsPeriodic, command_system::<C>);
        CommandSettings::<C>::new(StateRes {
            world: &mut self.world,
        })
    }

    fn insert_alliance(world: &mut World) {
        match hal::get_alliance() {
            Ok(alliance) => match AllianceStation::try_from_primitive(alliance) {
                Ok(alliance) => {
                    world.insert_non_send(alliance);
                    world.insert_non_send(alliance.to_alliance());
                }
                Err(err) => {
                    error!("Failed to convert alliance side: {err}");
                    ds::alert(
                        AlertType::Error,
                        &format!("Failed to convert alliance side: {err:?}"),
                    );
                    world.insert_non_send(Alliance::Unknown);
                    world.insert_non_send(AllianceStation::Unknown);
                }
            },
            Err(err) => {
                error!("Failed to get alliance side: {err:?}");
                ds::alert(
                    AlertType::Error,
                    &format!("Failed to get alliance side: {err:?}"),
                );
                world.insert_non_send(Alliance::Unknown);
                world.insert_non_send(AllianceStation::Unknown);
            }
        };
    }
}

/// The same as [`State`], but can be used as a parameter to a system. Because
/// of this, a [`StateRes`] can't be created nor does it have a `run` function.
///
/// To keep the commands implementation simple, and to discourage the user from
/// writing bad code, you can't register a new command using this. Remember that
/// registering a command in Rust is different than in C++ or Java. When a
/// command is registered, it is *disabled* by default, and you can enable it
/// later.
#[derive(SystemParam)]
pub struct StateRes<'w> {
    world: &'w mut World,
}

impl<'w> StateRes<'w> {
    fn new(world: &'w mut World) -> Self {
        Self { world }
    }

    /// Add a system(s) that will run on a schedule. See the book chapter called
    /// `3. Systems, Resources, and Schedules` if you don't know what this is.
    pub fn add_systems<L: ScheduleLabel + Clone, M, S: IntoScheduleConfigs<ScheduleSystem, M>>(
        &mut self,
        label: L,
        systems: S,
    ) {
        let mut schedules = self.world.resource_mut::<Schedules>();

        if let Some(schedule) = schedules.get_mut(label.clone()) {
            schedule.add_systems(systems);
        } else {
            let mut schedule = Schedule::new(label.clone());
            schedule.set_executor(SingleThreadedExecutor::new());
            schedule.add_systems(systems);

            schedules.insert(schedule);
        }
    }

    /// Insert a resource that can be used by systems using `Resource<R>` or
    /// `ResourceMut<R>`. See the book chapter called `3. Systems, Resources,
    /// and Schedules` if you don't know what this is.
    pub fn insert_resource<R: 'static>(&mut self, resource: R) {
        self.world.insert_non_send(resource);
    }

    pub fn get_resource<R: 'static>(&self) -> Option<&R> {
        self.world.get_non_send()
    }

    pub fn get_resource_mut<R: 'static>(&'_ mut self) -> Option<Mut<'_, R>> {
        self.world.get_non_send_mut()
    }
}

fn enable_command<C: 'static>(world: &mut World) {
    // println!("enable command {}", std::any::type_name::<C>());
    world.non_send_mut::<CommandInternal<C>>().enabled = true;
    dbg!(world.non_send_mut::<CommandInternal<C>>().enabled());
}

fn disable_command<C: 'static>(world: &mut World) {
    // println!("disable command {}", std::any::type_name::<C>());
    world.non_send_mut::<CommandInternal<C>>().enabled = false;
}

/// Used to apply extra settings to a command.
pub struct CommandSettings<'w, C: 'static> {
    _phantom: PhantomData<C>,
    state: StateRes<'w>,
}

impl<'w, C: 'static> CommandSettings<'w, C> {
    fn new(state: StateRes<'w>) -> Self {
        Self {
            _phantom: PhantomData,
            state,
        }
    }

    /// Enable the command immediately.
    pub fn enabled(&mut self) -> &mut Self {
        enable_command::<C>(self.state.world);
        self
    }

    /// Add a system specifically designed to respond to when this command is
    /// enabled.
    pub fn with_handler<L: ScheduleLabel + Clone, M, S: IntoScheduleConfigs<ScheduleSystem, M>>(
        mut self,
        label: L,
        systems: S,
    ) -> Self {
        self.state.add_systems(label, systems);
        self
    }

    /// Add systems that will automatically enable and disable the command
    /// based on the value of the trigger. Do not call this function twice for
    /// the same command.
    ///
    /// If you wish the command to be ran when two triggers are true, or when
    /// one of two triggers are true, you can use `trigger.and(another)` or
    /// `trigger.or(another)`.
    pub fn while_trigger<M, T: SystemCondition<M, ()> + Clone>(mut self, trigger: T) -> Self {
        self.state
            .add_systems(CommandTriggers, enable_command::<C>.run_if(trigger.clone()));
        self.state
            .add_systems(CommandsPeriodic, disable_command::<C>.run_if(not(trigger)));
        self
    }

    /// Add systems that will automatically enable a command when a trigger's
    /// value gets set to true. Do not call this function twice for the same
    /// command.
    ///
    /// If you wish the command to be ran when two triggers are true, or when
    /// one of two triggers are true, you can use `trigger.and(another)` or
    /// `trigger.or(another)`.
    pub fn on_trigger<M, T: SystemCondition<M, ()> + Clone>(mut self, trigger: T) -> Self {
        self.state.add_systems(
            CommandTriggers,
            enable_command::<C>.run_if(condition_changed_to(true, trigger)),
        );
        self
    }

    /// Add systems that will automatically enable a command when a trigger's
    /// value gets set to true and disable the command when the trigger's value
    /// gets set to false. Do not call this function twice for the same
    /// command.
    ///
    /// If you wish the command to be ran when two triggers are true, or when
    /// one of two triggers are true, you can use `trigger.and(another)` or
    /// `trigger.or(another)`.
    pub fn with_trigger<M, T: SystemCondition<M, ()> + Clone>(mut self, trigger: T) -> Self {
        self.state.add_systems(
            CommandTriggers,
            enable_command::<C>.run_if(condition_changed_to(true, trigger.clone())),
        );
        self.state.add_systems(
            CommandTriggers,
            disable_command::<C>.run_if(condition_changed_to(false, trigger)),
        );
        self
    }

    /// Add systems that will automatically disable a command when a trigger's
    /// value get sets to true. Do not call this function twice for the same
    /// command.
    ///
    /// If you wish the command to be stopped when two triggers are true, or
    /// when one of two triggers are true, you can use
    /// `trigger.and(another)` or `trigger.or(another)`.
    pub fn until_trigger<M, T: SystemCondition<M, ()> + Clone>(mut self, trigger: T) -> Self {
        self.state.add_systems(
            CommandTriggers,
            disable_command::<C>.run_if(condition_changed_to(true, trigger)),
        );
        self
    }
}

#[derive(Default)]
struct CommandSystemData {
    was_enabled: bool,
}

fn command_system<C: 'static>(world: &mut World, mut data: Local<CommandSystemData>) {
    let mut command = world.non_send_mut::<CommandInternal<C>>();
    let enabled = command.enabled();
    // println!("{} {enabled}", std::any::type_name::<C>());

    if command.just_started {
        command.just_started = false;
    }
    if command.just_ended {
        command.just_ended = false;
    }

    if enabled && !data.was_enabled {
        // println!("Just started");
        command.just_started = true;
    }
    if !enabled && data.was_enabled {
        // println!("Just ended");
        command.just_ended = true;
    }

    data.was_enabled = enabled;
}

#[derive(Debug, Clone)]
pub struct Timer {
    pub start: Instant,
    pub length: Duration,
    ended: bool,
    just_ended: bool,
    started: bool,
}

impl Timer {
    pub fn new(duration: Time) -> Self {
        Self {
            start: Instant::now(),
            length: Duration::from_secs_f64(duration.value),
            ended: false,
            just_ended: false,
            started: false,
        }
    }

    pub fn update(&mut self) {
        if !self.started {
            self.start = Instant::now();
        }

        let ended = (Instant::now() - self.start) > self.length;
        if self.just_ended {
            self.just_ended = false;
        }
        if !self.ended && ended {
            self.ended = true;
            self.just_ended = true;
        }
    }

    pub fn set_duration(&mut self, duration: Time) {
        self.length = Duration::from_secs_f64(duration.value)
    }

    pub fn start(&mut self) {
        self.reset();
        self.started = true;
    }

    pub fn reset(&mut self) {
        self.ended = false;
        self.just_ended = false;
        self.start = Instant::now();
    }

    pub fn is_ended(&self) -> bool {
        if !self.started { false } else { self.ended }
    }

    pub fn just_ended(&self) -> bool {
        if !self.started {
            false
        } else {
            self.just_ended
        }
    }
}
