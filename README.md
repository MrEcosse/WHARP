# WHARP - Wireless Home Assistant Remote Project

A USB HID wireless remote receiver for [ESPHome](https://esphome.io) on an
ESP32-S3, built to sit behind a Home Assistant-driven home cinema hub - the
receiving end of any USB-dongle wireless remote (air-mouse/gyro remotes,
media remotes, etc.), plus optional IR transmit/receive for controlling
gear that has no other smart integration.

Everything reusable lives in this repository. Your own device config
references it via ESPHome's `packages:` mechanism and always pulls the
latest version - there's nothing to copy or keep in sync by hand.

## What's in here

| Path | What it is |
|---|---|
| `components/wharp_remote/wharp_remote.h` | The custom component: installs the ESP32-S3 USB Host stack, parses HID keyboard/consumer/mouse reports from the dongle, and publishes key events. |
| `packages/wharp-core.yaml` | Required. Sensors/event entity, the `esphome:` block that wires up `wharp_remote.h`, and the common ESP32-S3/logger/OTA/wifi-AP/captive-portal boilerplate. |
| `packages/wharp-ir-transmitter.yaml` | Optional. IR blaster support (raw replay + `climate_ir` for AC units) via ESPHome's `remote_transmitter`. |
| `packages/wharp-ir-receiver.yaml` | Optional. IR capture/decode via ESPHome's `remote_receiver`, so you can read codes off an existing remote. |
| `blueprints/wharp_av_remote_router.yaml` | Home Assistant automation blueprint that routes the remote's key events to whichever AV source is currently active. |
| `examples/my-device.yaml` | A minimal starting point for your own device config. |

## Setting up a new device

1. Copy `examples/my-device.yaml` into your own ESPHome config folder and rename it.
2. Give the device its own `name` in `substitutions:` (defaults to `wharp-remote`, with a display name of "WHARP Remote" in Home Assistant - override `wharp_friendly_name` if you want something else; `name` drives entity IDs/hostname, `wharp_friendly_name` is cosmetic only).
3. Add your wifi credentials and a fresh API encryption key to your own `secrets.yaml` (see below) - **never commit secrets to this repo**.
4. Uncomment the IR packages in the `packages:` block once you've wired up the transmitter/receiver hardware (see comments in `wharp-ir-transmitter.yaml`/`wharp-ir-receiver.yaml` for wiring).
5. `esphome run my-device.yaml`.

Your `secrets.yaml` (kept alongside your device YAML, outside this repo) needs:

```yaml
wharp_api_encryption_key: "<32-byte base64 key - esphome can generate one>"
wifi_ssid: "your-wifi-name"
wifi_password: "your-wifi-password"
```

### Keeping up to date

Every `packages:` entry has a `refresh:` setting (`1d` in the example) -
ESPHome re-fetches this repo at that interval, so pushing a change here
reaches every device referencing it without any per-device edits. Pin
`ref:` to a tag instead of `main` if you'd rather update deliberately.

## Home Assistant setup

Copy `blueprints/wharp_av_remote_router.yaml` into
`config/blueprints/automation/` in your Home Assistant config (or a
subfolder of it), reload blueprints, and create an automation from it -
one copy per physical remote, each pointing at that remote's own
"Key Pressed" event entity.

## Status

Actively developed - hardware testing and wider distribution polish (the
reason this repo exists) still in progress. Currently private; the goal
is to make this public once it's been proven out on real hardware,
including a second remote and the IR transmit/receive hardware.
