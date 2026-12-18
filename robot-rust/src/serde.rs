use serde::Deserialize;

#[derive(Deserialize)]
pub(crate) struct SerializedCANDevice {
    pub(crate) id: i32,
    pub(crate) bus: String,
}
