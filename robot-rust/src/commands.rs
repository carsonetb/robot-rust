//! The commands system, a state machine built to work within the ECS. Not a
//! binding to WPILib's Commands system and works differently.

use std::marker::PhantomData;

use bevy_ecs::{system::Local, world::World};

use crate::{
    ecs::{CommandSettings, CompoundCommandsPeriodic},
    prelude::*,
};

/// Used as an input to a system, gets a reference to any command registered
/// with [`State::register_command`]. Commands also have some extra functions.
pub type Command<'a, T> = Resource<'a, CommandInternal<T>>;

/// Used as an input to a system, gets a mutable reference to any command
/// registered with [`State::register_command`]. Commands also have some extra
/// functions.
pub type CommandMut<'a, T> = ResourceMut<'a, CommandInternal<T>>;

pub(crate) trait AnyCommand {
    fn enable(&mut self);
    fn disable(&mut self);
    fn enabled(&self) -> bool;
    fn disabled(&self) -> bool {
        !self.enabled()
    }
    #[allow(unused)]
    fn just_ended(&self) -> bool;
    #[allow(unused)]
    fn just_started(&self) -> bool;
}

/// Internal data for a command wrapper. [`Command`] and [`CommandMut`] are
/// specifically used for inputs to systems, whereas this is where the actual
/// data is stored.
///
/// These values are updated in a seperate schedule, so they will always be
/// synchronized before robot code.
#[derive(DerefMut, Deref, Clone)]
pub struct CommandInternal<T> {
    #[deref]
    #[deref_mut]
    pub(crate) command: T,
    pub(crate) enabled: bool,
    pub(crate) just_ended: bool,
    pub(crate) just_started: bool,
}

impl<T> CommandInternal<T> {
    pub(crate) fn new(command: T) -> Self {
        Self {
            command,
            enabled: false,
            just_ended: false,
            just_started: false,
        }
    }

    /// Enable this command, which will set [`Self::just_started`] to true. Any
    /// systems that rely on `just_started` should be explicitly ran after
    /// the one that enables it.
    pub fn enable(&mut self) {
        if !self.enabled {
            self.just_started = true;
        }
        self.enabled = true;
    }

    /// Enable this command, which will set [`Self::just_ended`] to true. Any
    /// systems that rely on `just_ended` should be explicitly ran after
    /// the one that enables it.
    pub fn disable(&mut self) {
        if self.enabled {
            self.just_ended = true;
        }
        self.enabled = false;
    }

    /// If the command is currently enabled.
    pub fn enabled(&self) -> bool {
        self.enabled
    }

    /// If the command was just disabled.
    pub fn just_ended(&self) -> bool {
        self.just_ended
    }

    /// If the command was just enabled.
    pub fn just_started(&self) -> bool {
        self.just_started
    }
}

impl<T> AnyCommand for CommandInternal<T> {
    fn enable(&mut self) {
        self.enable();
    }

    fn disable(&mut self) {
        self.disable();
    }

    fn enabled(&self) -> bool {
        self.enabled()
    }

    fn just_ended(&self) -> bool {
        self.just_ended()
    }

    fn just_started(&self) -> bool {
        self.just_started()
    }
}

#[derive(Default)]
pub(crate) struct CommandSystemData {
    was_enabled: bool,
}

pub(crate) fn command_system<C: 'static>(world: &mut World, mut data: Local<CommandSystemData>) {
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

/// Behavior for a [CompoundCommand].
#[derive(Debug, Clone, Copy)]
pub enum CompoundBehavior {
    /// Wrap just one command.
    Just,
    /// Run each command until completion, in order.
    Sequence,
    /// Run every command, ending when the last command ends.
    Parallel,
    /// Run every command, ending when the first command ends.
    Race,
}

type CommandGroupGetter = fn(&mut World) -> Option<&mut dyn AnyCommand>;

/// Manages multiple commands in a state-machine-like way, similar to WPILib's
/// commands. You should prefer using simpler methods such as pure systems if
/// possible.
pub struct CompoundCommand<T> {
    sequence_index: usize,
    group: Vec<CommandGroupGetter>,
    behavior: CompoundBehavior,
    _t: PhantomData<T>,
}

impl<T> Clone for CompoundCommand<T> {
    fn clone(&self) -> Self {
        Self {
            sequence_index: 0,
            group: self.group.clone(),
            behavior: self.behavior,
            _t: PhantomData,
        }
    }
}

impl<T: 'static> CompoundCommand<T> {
    /// Create a new empty compound command.
    pub fn new(behavior: CompoundBehavior) -> Self {
        Self {
            sequence_index: 0,
            group: Vec::new(),
            behavior,
            _t: PhantomData,
        }
    }

    /// Add a command to this command group.
    pub fn add<C: 'static>(mut self) -> Self {
        self.group
            .push(Self::getter_function::<CommandInternal<C>>());
        self
    }

    /// Registers this command group to the state, returning command
    /// settings for the entire group.
    pub fn add_to(self, state: &'_ mut State) -> CommandSettings<'_, Self> {
        state
            .register_command(self)
            .with_handler(CompoundCommandsPeriodic, Self::handler)
    }

    fn getter_function<C: AnyCommand + 'static>() -> CommandGroupGetter {
        |world| {
            // println!("get {}", std::any::type_name::<C>());
            world
                .get_non_send_mut::<C>()
                .map(|res| res.into_inner() as &mut dyn AnyCommand)
        }
    }

    fn handler(world: &mut World) {
        let this = world.non_send_mut::<CommandInternal<Self>>().clone();

        if this.just_ended() {
            for getter in &this.group {
                getter(world).unwrap().disable();
            }
        }

        if this.disabled() {
            return;
        }

        if this.just_started() {
            for getter in &this.group {
                getter(world).unwrap().disable();
            }

            match this.behavior {
                CompoundBehavior::Just | CompoundBehavior::Sequence => {
                    world.non_send_mut::<CommandInternal<Self>>().sequence_index = 0;
                    if !this.group.is_empty() {
                        // println!("enable this:");
                        this.group[0](world).unwrap().enable();
                        // dbg!(this.group[0](world).unwrap().enabled());
                    }
                }
                CompoundBehavior::Parallel | CompoundBehavior::Race => {
                    for getter in &this.group {
                        getter(world).unwrap().enable();
                    }
                }
            }

            return;
        }

        let mut disable = false;
        match this.behavior {
            CompoundBehavior::Just => {
                let command = this.group[0](world).unwrap();
                if command.disabled() {
                    disable = true;
                }
            }
            CompoundBehavior::Sequence => {
                if this.sequence_index < this.group.len() {
                    let command = this.group[this.sequence_index](world).unwrap();
                    if command.disabled() {
                        world.non_send_mut::<CommandInternal<Self>>().sequence_index += 1;
                        if this.sequence_index + 1 >= this.group.len() {
                            disable = true;
                        } else {
                            this.group[this.sequence_index + 1](world).unwrap().enable();
                        }
                    }
                } else {
                    disable = true;
                }
            }
            CompoundBehavior::Parallel => {
                let mut all_disabled = true;
                for getter in &this.group {
                    if getter(world).unwrap().enabled() {
                        all_disabled = false;
                    }
                }
                disable = all_disabled;
            }
            CompoundBehavior::Race => {
                let mut any_disabled = false;
                for getter in &this.group {
                    if getter(world).unwrap().disabled() {
                        any_disabled = true;
                    }
                }
                disable = any_disabled;
            }
        }

        if disable {
            world.non_send_mut::<CommandInternal<Self>>().disable();
            for getter in &this.group {
                getter(world).unwrap().disable();
            }
        }
    }
}

/// Creates a command group. See the `command_group` example for usage.
#[macro_export]
macro_rules! command {
    ($state:expr, $vis:vis $Name:ident: $Type:ident($($Member:ty),*) $(.$trigger:ident($condition:expr))?) => {
        ::paste::paste! {
            struct [<$Name ID>];
            $vis type $Name = CompoundCommand<[<$Name ID>]>;
            $Name::new(CompoundBehavior::$Type)
                $(.add::<$Member>())*
                .add_to(&mut $state)
                $(.$trigger($condition))?;
        }
    };
}
