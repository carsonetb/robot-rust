# Deploy Times

One of the perks of `robot-rust` is that it's quite fast to deploy. Rust already builds fast after the first time, and we only need to upload the binary (plus a few other checks). Most of the time deploying is spent uploading the binary, and there are a few things we can do to improve this.

The first is using release mode, and stripping debug symbols. Make sure this is in your `Cargo.toml`:

```toml
[profile.release]
strip = true
```

Then deploy using `cargo robot deploy --release`. Note that this will make it hard to trace runtime errors, so use at your own risk.

The second is using `rsync`, which is an alternate tool (compared to `scp` which is the default), which calculates the _diff_ between the binary on the machine and the new binary. For this, you will need to install `rsync` on the roboRIO, which does require connecting it to the internet (which can be done pretty easily by plugging the RIO's ethernet cord directly into a wall ethernet port). You can then `ssh` into the RIO and install it using `opkg update && opkg install rsync`.

Then pass `--rsync` into `cargo robot deploy`.
