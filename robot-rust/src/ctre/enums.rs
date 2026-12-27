//! Enums used by CTRE types.

/// Where to get feedback for feedback controllers.
#[allow(missing_docs)]
pub enum FeedbackSensorSource {
    RotorSensor = 0,
    RemoteCANcoder = 1,
    RemotePigeon2Yaw = 2,
    RemotePigeon2Pitch = 3,
    RemotePigeon2Roll = 4,
    FusedCANcoder = 5,
    SyncCANcoder = 6,
    RemoteCANdiPWM1 = 9,
    RemoteCANdiPWM2 = 10,
    RemoteCANdiQuadrature = 11,
    FusedCANdiPWM1 = 12,
    FusedCANdiPWM2 = 13,
    FusedCANdiQuadrature = 14,
    SyncCANdiPWM1 = 15,
    SyncCANdiPWM2 = 16,
}

/// Direction a motor spins.
#[allow(missing_docs)]
pub enum Direction {
    CounterClockwise = 0,
    Clockwise = 1,
}

/// What to do when zero voltage is applied to a motor.
#[allow(missing_docs)]
pub enum NeutralMode {
    Coast = 0,
    Brake = 1,
}
