
<p align="center"><img src="assets/WHARP-logo-medium.png" alt="WHARP logo"> </p>

# WHARP - Wireless Home Assistant Remote Project

WHARP has been developed to provide an open source activity based Home Assistant universal remote.

Because sometimes, a simple remote control is all you need—whether you’re changing channels, adjusting the volume, pausing, or playing. In these situations, unlocking your phone or walking to a wall-mounted touch panel isn't convenient.

Several Home Assistant-compatible remote controls are available, but each has drawbacks. Many are expensive, require separate programming in addition to Home Assistant, or do not operate entirely locally.

WHARP changes that. It works with inexpensive ‘Air Mouse’ remotes, keeps all configuration within Home Assistant, and is both local and open source.

A wide range of airmouse remotes are available, so you should be able to find one that suits your needs. We have some recommendations that have been tested as working.

WHARP extends well beyond the physical remote.  There are Blueprints to help you create an intelligent AV control system with multiple devices and activities, all within Home Assistant.


##  How it works
WHARP uses Home Assistant and ESPHome to turn an inexpensive, basic airmouse remotes into a smart controllers.

The remote communicates with its dongle, while the ESP32 board captures each key press and sends it to Home Assistant. Home Assistant can then use those inputs to trigger any action in your home.

![Schematic](assets/wharp-overview.svg)

A key pressed event is then available within Home Assistant which you can use in automations.

The complete WHARP system takes this further by providing a set of Blueprints to help you create Home Assistant Automations and Scripts to control your AV equipment.  This is based on the <b>Activity</b> principal and is triggered by an ``Input Select`` in Home Assistant.

The WHARP Router Blueprint sends the received remote key press to the current active source Device Mapper.

WHARP Device Mapper Blueprints then take the key-presses and pass the command to the underlying Home Assistant integration.

To launch each activity (and turn the system off) a WHARP Activity Blueprint is provided which intelligently turns on the required devices and selects inputs.

Where a specific Device Mapper is not available you can use the generic TV or Media Player Blueprints to create your own.

<b>It is important to remember that WHARP does not control equipment on its own.  You must have a working Home Assistant integration for each of the devices you wish to control.</b>

If a Home Assistant integration does not exist but the device is controlled by IR then it is possible to add IR Transmitters (and receivers) to the WHARP Receiver.

##  Why simple 'dumb' remotes work
These remotes work with the system because they do not need to keep track of which Activity is currently active. That is all maintained within Home Assistant.  The WHARP Router and WHARP Mappers take care of all of that.

You have a choice of remotes to use with WHARP with varying numbers of buttons and features.  See [supported remotes](/docs/remotes-known-to-work.md) for more details.

##  Selecting and Changing Activities

This depends on which remote you choose and what other elements you have in your system.  The main point is that you have a choice.

Firstly the WHARP Router Blueprint enables you to choose a default activity to start when the system is off and the power button is pressed. Ideal to set the most common activity.

![Remote Close Up](assets/spare-buttons.png)

On some remotes there are 'spare' icon buttons that you can assign to different activities.  The WHARP Router enables you to select which Activity is launched when one of these buttons is pressed.

WHARP Actvities are triggered by the change of an Input Select within Home Assistant.  So anything that changes the Input Select will change the source.

![Activity Selector](assets/activity-selector.png)

If you have a touch panel in the room you can use this to select the source from.

![Touchpanel](assets/touchpanel.jpg)<br>
*_4" Screen running [Tessera](https://tessera-maxgramser.on-forge.com/)_*

You can also select an activity using a voice assistant, including by pressing the remote's microphone button. See [Voice Assist](/docs/voice-assist.md). Home Assistant Voice works best for this.

And of course from the Home Assistant companion phone app.  Just create a simple dashboard to select the Activity.

The main aim of the remote is the convenience of simple control such as channel changing and menu navigation.  Things you don't want to crack open an app for.

###  Microphone and Mouse Control

On the subject of voice control, the remotes’ microphone cannot currently communicate with Home Assistant, and future support is uncertain. However, you can use the remote’s microphone button to wake your voice assistant and choose an activity by speaking. See [Voice Assist](/docs/voice-assist.md).

Although these remotes are often called Air Mice, WHARP ignores their gyroscopic movement.

## What you will need:
| Image | Description |
|---|---| 
| ![S3 Board](assets/ESP32-S3.avif) | **S3 Development Board**<br> The expansion board is not necessary, there are also cases available for the board.<br>US $10 |
| ![Remote 01](assets/air-remote-01.png) ![Remote 02](assets/air-remote-02.png) | **AirMouse Remote Control**<br>There are many models available, and the ones that have been tested are listed here. You need one with a dongle, not just Bluetooth or infrared.<br>Approx US $9.50|
| ![OTG](assets/otg-dongle.png) | **OTG Adapter**<br>To convert the USB output on the board to USB-A for the dongle. You can also use an OTG lead if you are powering your ESP32 board via USB.<br>US $1 |
| ![TX-RX](assets/ir-rx-tx.png) ![IR Blaster](assets/ir-blaster-board.png)| **Optional IR Receiver and Transmitter** You may need these if you have some equipment that you need to control via IR<br>US $2.25|

### Total cost from under US $25!

You will also need a 5V power supply and some Dupont wires if you are connecting IR boards. There is also a small amount of soldering, but it is really easy - honest!

## Using IR Control with WHARP

As already mentioned WHARP does not control devices directly - it requires a working Home Assistant Integration for every device.  If you have devices that require IR control you can add IR hardware to the same ESP32 board and we provide the code to enable these as part of the project.  We also have suggestions for learning and creating your own IR Integrations for Home Assistant.  See the [IR Help Page](/docs/using-ir.md) for more information.

The same IR hardware also rescues remote buttons that can only send *learned* IR codes. WHARP can teach those buttons a code of its own and turn them into normal WHARP keys, or into one-touch activity buttons. See [IR key slots](/docs/using-ir.md#ir-key-slots-learned-ir-buttons).

## Installation Process

### Step 1
[Set up the ESP32 board](/docs/initial-install.md) in ESPHome and flash the WHARP program to it.  Then attach the remote dongle and test receiving commands.

### Step 2
Create the [WHARP Activity Selector](/docs/activity-input-select.md) in Home Assistant to name each of your activities. Also set up the actions to take place when the system is [turned off](/docs/off-activity-blueprint.md).

### Step 3 
Use the [WHARP Activity Blueprint](/docs/start-activity-blueprint.md) to create your actvities.

### Step 4
Configure the [WHARP Device Mappers](/docs/device-mappers.md) to pass commands to your Home Assistant device integrations.

### Step 5
Configure the [WHARP Router](/docs/av-remote-router.md) to pass the commands to the WHARP Mappers.


## This repository

Everything reusable lives in this repository. Your own device config
references it via ESPHome's `packages:` mechanism and always pulls the
latest version; there is nothing to copy or keep in sync by hand.

## What's in here

### ESPHome (the receiver)

| Path | What it is |
|---|---|
| `components/wharp_remote/wharp_remote.h` | The custom component: installs the ESP32-S3 USB Host stack, parses HID keyboard/consumer/mouse reports from the dongle, and publishes key events. |
| `packages/wharp-core.yaml` | Required. Sensors/event entity, the `esphome:` block that wires up `wharp_remote.h`, and the common ESP32-S3/logger/OTA/wifi-AP/captive-portal boilerplate. |
| `packages/wharp-ir-transmitter.yaml` | Optional. IR blaster support (raw replay + `climate_ir` for AC units) via ESPHome's `remote_transmitter`. |
| `packages/wharp-ir-receiver.yaml` | Optional. IR capture/decode via ESPHome's `remote_receiver`, so you can read codes off an existing remote. |
| `packages/wharp-ir-keys.yaml` | Optional (needs both IR packages). 12 slots that turn learned-IR remote buttons into normal WHARP key presses. |
| `packages/wharp-status-light.yaml` | Optional. Drives the board's onboard addressable RGB LED to show boot/wifi/HA-connection status at a glance, plus an instant flash on every key press. |
| `examples/my-device.yaml` | A minimal starting point for your own device config. |
| `examples/my-device-local-test.yaml` | The same example, pointing at a local copy of this repo instead of GitHub. Handy for testing before the repository is public. |

### Home Assistant blueprints

| Path | What it is |
|---|---|
| `blueprints/wharp_activity.yaml` | **WHARP - Start Activity.** An automation blueprint, one per activity, that starts when the Activity Selector changes to that activity. Powers on and readies your equipment, selects inputs, and sets the lights and drapes. |
| `blueprints/wharp_off_activity.yaml` | **WHARP - Off Activity.** The counterpart that runs when the Activity Selector changes to Off. Turns equipment off, sets the room, then cuts master power after a delay. |
| `blueprints/wharp_av_remote_router.yaml` | **WHARP AV Remote Router.** An automation blueprint, one per remote, that turns Power and activity keys into Activity Selector changes, handles volume, and sends every other key to the Device Mapper for the running activity. |
| `blueprints/wharp_device_*.yaml` | **WHARP Device Mappers.** Script blueprints, one per device, that turn a WHARP key name into a command for that device's Home Assistant integration: Android TV, Apple TV, disc players, Fire TV, Hisense VIDAA, LG webOS, Roku, Samsung, Sky, Sonos, WiiM, and generic IR-controlled TVs. |

### Documentation

| Path | What it covers |
|---|---|
| `docs/initial-install.md` | Setting up the ESP32 board in ESPHome. |
| `docs/activity-input-select.md` | Creating the Activity Selector helper. |
| `docs/start-activity-blueprint.md` | Installing and configuring the Start Activity blueprint. |
| `docs/off-activity-blueprint.md` | Installing and configuring the Off Activity blueprint. |
| `docs/device-mappers.md` | Installing and configuring Device Mappers, and creating and submitting new ones. |
| `docs/av-remote-router.md` | Installing and configuring the Router. |
| `docs/voice-assist.md` | Choosing an activity by voice, using the remote's microphone key and an Assist satellite. |
| `docs/using-ir.md` | Adding IR transmit and receive hardware, and the IR key slots for learned-IR buttons. |
| `docs/remotes-known-to-work.md` | Remotes that have been tested. |
| `docs/key-names.md` | Every key name WHARP can send, for filling in the Router and Device Mappers. |
| `docs/release-notes-0.1.0.md` | What's new in 0.1.0. |

Other files: `assets/` holds the images used in the docs, and `WHARP-alt-key-mapping.xlsx` is a worksheet for recording how a remote with a keyboard reports its ALT-key combinations.


### Keeping up to date

Every `packages:` entry has a `refresh:` setting (`1d` in the example).
ESPHome re-fetches this repo at that interval, so pushing a change here
reaches every device referencing it without any per-device edits. Pin
`ref:` to a tag instead of `main` if you'd rather update more deliberately.

## Status

Current release: **0.1.0**. WHARP is under active development, so expect
changes between releases. Hardware testing and wider distribution polish
are still in progress. The repository is currently private; the goal is to
make it public once it has been proven out on real hardware, including a
second remote and the IR transmit/receive hardware.
