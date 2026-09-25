![WHARP logo](assets/WHARP-logo.jpg)
# WHARP - Wireless Home Assistant Remote Project

Sometimes you just need a simple remote control - changing channels, adjusting volume, pause and play. Unlocking your phone or heading to a wall mounted touch panel just isn't convenient.

There are a number of Home Assistant compatible remote controls available but they have their own disadvantages.  Often they are expensive, require programming alongside Home Assistant or are not truly local.

WHARP changes all of this.  It makes use of inexpensive 'Air Mouse' remotes, all programming takes place in Home Assistant and it remains local and open source.

There's a wide choice of remote designs available - hopefully one fits your needs.

WHARP creates a wireless receiver for the remote - you just plug the dongle into an ESP32-S3 development board.  You can also add an Infrared Transmitter and Receiver to further extend control and create a complete AV control hub.

##  How it works
WHARP works by making a cheap dumb remote smart by harnessing the power of Home Assistant.

The remote communicates with it's dongle and the ESP32 board captures the key presses and sends them to Home Assistant.  Once received these keypresses can be used to trigger whatever you like in your home.  

It is best to think in terms of 'Activities' such as Watch TV, Watch Blu-ray and so on.  You will then create Home Assistant Scripts for each of these.  

I provide a Home Assistant Blueprint which then routes the remote control key presses to the correct devices.

The remote control does not need to keep in synch with the current activity - the Up key is always the Up key - the routing blueprint is where the magic happens.

So it doesn't matter how you select the activity - from your phone, touchpanel or voice assistant.  The remote will always control the current activity.

Which brings us onto the question how do you select or change actvity from the remote.  

The Blueprint has the option to select a default Activity to start when the system is off and the Power button is pressed.

You have a number of options, some remotes have 'spare' buttons with icons which can be used to trigger a change of activity.

![Remote Close Up](assets/spare-buttons.png)

Alternatively you could rely on a separate touchpanel or your phone to select or swap activity.

Finally you can also use a voice assistant to select the activity.

Talking of voice please note that it is currently not possible to use the microphone in the remotes to communicate with Home Assistant.  Maybe we can at some point - but possibly not. However you can use the mic button on the remote to wake up your voice assistant.

Finally although these remotes are often called Air Mice - the Gyro movements of the remote are ignored.

There is further documentation provided for programming your Activity Scripts and using the Routing Blueprint.

What you will need:
| Image | Description |
|---|---| 
| ![S3 Board](assets/ESP32-S3.avif) | **S3 Development Board**<br> The expansion board is not necessary but does make wiring a little easier<br>US $10 |
| ![Remote 01](assets/air-remote-01.png) ![Remote 02](assets/air-remote-02.png) | **Airmouse Remote Control**<br>There are many types available models that have been tested will be listed below. You need one with a dongle, not just Bluetooth or Infrared.<br>Approx US $9.50|
| ![OTG](assets/otg-dongle.png) | **OTG Adapater**<br>To convert the USB output on the board to USB A for the dongle<br>US $1 |
| ![TX-RX](assets/ir-rx-tx.png) | **Optional IR Receiver and Transmitter**<br>US $2.25|

### Total cost under US  $25!

You will also need to do one small amount of soldering - but it is really easy honest!

## Preparing the S3 Board

| Image | Description |
|---|---| 
| ![Board with Dongle](assets/board-with-dongle.jpg) |The ESP32-S3 board you need has two USB C ports.  The one on the left is where the dongle will live, it is marked USB on the underside. |
| ![Board Underside](assets/board-underside.jpg) | The other one is labelled COM and is where you connect your computer for the initial upload of ESPHome. |
|![Board Solder](assets/board-solder-jumper.jpg)|Also on the underside is the small solder jumper pads that you need to bridge.  This is labelled USB-OTG.  When you make that bridge the USB port becomes an OTG port which means that it can supply power to the remote's dongle. As you can see my soldering isn't the best - but it works.|


 
**Once that join has been made the left USB port SUPPLIES 5v as opposed to RECEIVING it so DO NOT connect your computer to that port once the pads have been bridged - otherwise bad things will happen.**

To be safe I recommend installing ESPHome via a cable before bridging the pads.  All updates after that will be made wirelessly, so there is no danger to your equipment.

## This repository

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
