
<p align="center"><img src="assets/wharp-logo-square-btv-on-light.png" alt="WHARP logo"> </p>

# WHARP - Wireless Home Assistant Remote Project

WHARP has been developed to provide an open source, activity-based universal remote for Home Assistant.

> **Set up once. Use any remote.**
>
> Tell WHARP about your devices and activities once. After that, every remote in the room works with all of them: a $25 handheld, a [dashboard](/docs/dashboard-cards.md) on your phone, a [Tessera wall panel](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) or a [MASS display](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md). There's no separate remote to design for each activity. Adding a [dashboard remote](/docs/dashboard-cards.md) to a working WHARP room took about three minutes.

Because sometimes a simple remote control is all you need, whether you're changing channels, adjusting the volume, pausing or playing. In these situations, unlocking your phone or walking to a wall-mounted touch panel isn't convenient.

Several Home Assistant-compatible remote controls are available, but each has drawbacks. Many are expensive, require separate programming in addition to Home Assistant, or do not operate entirely locally.

WHARP changes that. It works with inexpensive 'Air Mouse' remotes, keeps all configuration within Home Assistant, and is both local and open source.

A wide range of Air Mouse remotes is available, so you should be able to find one that suits your needs. We have some recommendations that have been tested as working.

WHARP extends well beyond the physical remote. There are Blueprints to help you create an intelligent AV control system with multiple devices and activities, all within Home Assistant.


## How it works

WHARP uses Home Assistant and ESPHome to turn inexpensive, basic Air Mouse remotes into smart controllers.

The remote communicates with its dongle, while the ESP32 board captures each key press and sends it to Home Assistant. Home Assistant can then use those inputs to trigger any action in your home.

![Schematic](assets/wharp-overview.svg)

Each key press appears in Home Assistant as an event, which you can use in your own automations.

The complete WHARP system takes this further by providing a set of Blueprints to help you create Home Assistant automations and scripts to control your AV equipment. This is based on the **Activity** principle, and each activity is started by changing an Input Select helper in Home Assistant.

The WHARP Router Blueprint sends each key press from the remote to the Device Mapper for the activity that is running.

WHARP Device Mapper Blueprints then turn each key press into a command for the device's Home Assistant integration.

To launch each activity, the WHARP Start Activity Blueprint intelligently turns on the required devices and selects their inputs. The WHARP Off Activity Blueprint turns the system off.

Where there is no Device Mapper for your device, you can use the generic TV or Disc Player Device Mappers, which work with any remote entity such as an IR blaster, or create your own.

**It is important to remember that WHARP does not control equipment on its own. You must have a working Home Assistant integration for each of the devices you wish to control.**

If there is no Home Assistant integration for a device but it can be controlled by IR, you can add an IR transmitter (and receiver) to the WHARP receiver, or use any IR transceiver that works with Home Assistant.

## Why simple 'dumb' remotes work

These remotes work with the system because they don't need to keep track of which activity is running. That is all handled within Home Assistant by the WHARP Router and Device Mappers.

You have a choice of remotes to use with WHARP, with varying numbers of buttons and features. See [supported remotes](/docs/remotes-known-to-work.md) for more details.

## Selecting and changing activities

This depends on which remote you choose and what else you have in your system. The main point is that you have a choice.

Firstly, the WHARP Router Blueprint lets you choose a default activity to start when the system is off and the power button is pressed. This is ideal for your most common activity.

![Remote Close Up](assets/spare-buttons.png)

Some remotes have 'spare' icon buttons that you can assign to different activities. The WHARP Router lets you choose which activity starts when one of these buttons is pressed.

WHARP activities are started by a change to an Input Select helper in Home Assistant, so anything that changes the Input Select starts that activity.

![Activity Selector](assets/activity-selector.png)

If you have a touch panel in the room, you can use it to select an activity.

![Touchpanel](assets/touchpanel.jpg)<br>
*4" screen running [Tessera](https://tessera-maxgramser.on-forge.com/)*

A touch panel can do more than choose the activity. With the [WHARP - Send Key](/docs/software-remote.md) script it becomes a software WHARP remote that works alongside the physical one: its play, pause, D-pad, volume and number keys send the same WHARP keys, and the Router handles them exactly as if they came from the remote. The panel never needs to know which devices are in the room, so changing a TV or adding an activity means no changes to the panel. The same works from dashboard buttons and automations. The [AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) plugin gives Tessera the tiles for this, and [Tessera wall panels](/docs/software-remote.md#tessera-wall-panels) has ready-made key settings.

[MASS](https://github.com/MrEcosse/MASS), the Music Assistant display, can be a WHARP remote too. Its [Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md) has a button for each activity and shows the controls that suit the one that is running.

![The MASS Sources page](assets/mass-sources-page.jpg)

No remote yet? The [WHARP dashboard cards](/docs/dashboard-cards.md) put one on a Home Assistant dashboard, built from segments that join together, so you can set up and test everything else first.

![Dashboard remote](assets/dashboard-remote-horizontal.png)

### Which remote for what

Use any mix of these in a room. They all work from the same Router, Activity Selector and Device Mappers.

| Remote | Good for | Shows the running activity | Volume repeats when held |
|---|---|---|---|
| **Air Mouse remote** ([tested models](/docs/remotes-known-to-work.md)) | Everyday use from the sofa | No | Yes |
| **[Dashboard cards](/docs/dashboard-cards.md)** | A phone, tablet or PC, and testing before a remote arrives | Yes | Yes |
| **[Tessera AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls)** | A small touch screen on the wall | Yes, with the Selector grid | No, one step per tap |
| **[MASS Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md)** | A room that already has a MASS music display | Yes | Yes |

You can also select an activity using a voice assistant, including by pressing the remote's microphone button. See [Voice Assist](/docs/voice-assist.md). Home Assistant Voice works best for this.

And, of course, you can use the Home Assistant companion app on your phone. Just create a simple dashboard to select the activity.

The main aim of the remote is simple, convenient control, such as changing channels and navigating menus: things you don't want to open an app for.

### Microphone and mouse control

On the subject of voice control, the remote's microphone cannot currently communicate with Home Assistant, and future support is uncertain. However, you can use the remote's microphone button to wake your voice assistant and choose an activity by speaking. See [Voice Assist](/docs/voice-assist.md).

Although these remotes are often called Air Mice, WHARP ignores their gyroscopic movement.

## What you will need

| Image | Description |
|---|---|
| ![S3 Board](assets/ESP32-S3.avif) ![Cased 01](assets/wharp-cased-01.jpg) ![Cased 02](assets/wharp-cased-02.jpg)| **S3 Development Board**<br>You need the board with two USB ports as shown.  Whilst 8MB is fine, 16MB gives the headroom for further expansion. Cases are available which give a more finished look.<br>from US $10 excluding case |
| ![Remotes](assets/wharp-remotes-2.png)  | **Air Mouse Remote Control**<br>There are many models available, and the ones that have been tested are listed in [supported remotes](/docs/remotes-known-to-work.md). You need one with a dongle, not just Bluetooth or infrared.<br>Approx. From US $9.50 |
| ![OTG](assets/otg-dongle.png) | **OTG Adapter**<br>Converts the USB output on the board to USB-A for the dongle. You can also use an OTG lead if you are powering your ESP32 board via USB as shown above.<br>From US $1 |
| ![TX-RX](assets/ir-rx-tx.png) ![IR Blaster](assets/ir-blaster-board.png)| **Optional IR Receiver and Transmitter**<br>You may need these if you have equipment that must be controlled by IR.<br>from US $2.25 |

### Total cost from under US $25!

You will also need a 5V power supply and some Dupont wires if you are connecting IR boards. There is also a small amount of soldering, but it is really easy - honest!

## Using IR Control with WHARP

As already mentioned, WHARP does not control devices directly. It needs a working Home Assistant integration for every device. If you have devices that need IR control, you can add IR hardware to the same ESP32 board, and the project provides the code to enable it. There are also suggestions for learning codes and creating your own IR integrations for Home Assistant. See the [IR Help Page](/docs/using-ir.md) for more information.

The same IR hardware also rescues remote buttons that can only send *learned* IR codes. WHARP can teach those buttons a code of its own and turn them into normal WHARP keys, or into one-touch activity buttons. See [IR key slots](/docs/using-ir.md#ir-key-slots-learned-ir-buttons).

## Using RF Control with WHARP
Although not usually used for AV equipment you may have RF controlled blinds or an RF projector screen as part of your set up.  It is possible to add an additional RF board to the ESP32 S3 board to control these.  See [Using RF](/docs/using-rf.md) for more details.

## Installation Process

### Step 1
[Set up the ESP32 board](/docs/initial-install.md) in ESPHome and flash the WHARP program to it. Then attach the remote dongle and test receiving commands.

### Step 2
Create the [WHARP Activity Selector](/docs/activity-input-select.md) in Home Assistant, with an option for each of your activities and one for Off.

### Step 3
Use the [WHARP Start Activity Blueprint](/docs/start-activity-blueprint.md) to create your activities, and the [WHARP Off Activity Blueprint](/docs/off-activity-blueprint.md) to set what happens when the system is turned off.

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
| `packages/wharp-rf.yaml` | Optional. A CC1101 433 MHz radio: learn and send fixed-code RF signals for blinds, drapes and screens. |
| `packages/wharp-rf-dooya.yaml` | Optional (needs wharp-rf.yaml). Dooya blind support for the community Dooya RF Covers integration. |
| `packages/wharp-rf-covers.yaml` | Optional (needs wharp-rf.yaml). Two learnable RF covers, such as a projector screen and a window covering, with Open, Close and Stop. |

### Home Assistant blueprints

| Path | What it is |
|---|---|
| `blueprints/wharp_activity.yaml` | **WHARP - Start Activity.** An automation blueprint, one per activity, that starts when the Activity Selector changes to that activity. Powers on and readies your equipment, selects inputs, and sets the lights and drapes. |
| `blueprints/wharp_off_activity.yaml` | **WHARP - Off Activity.** The counterpart that runs when the Activity Selector changes to Off. Turns equipment off, sets the room, then cuts master power after a delay. |
| `blueprints/wharp_av_remote_router.yaml` | **WHARP AV Remote Router.** An automation blueprint, one per remote, that turns Power and activity keys into Activity Selector changes, handles volume, and sends every other key to the Device Mapper for the running activity. |
| `blueprints/wharp_send_key.yaml` | **WHARP - Send Key.** A script blueprint that presses a WHARP key from software (a dashboard button, an automation or a touch screen), handled by the Router as if it came from the remote. |
| `blueprints/wharp_device_*.yaml` | **WHARP Device Mappers.** Script blueprints, one per device, that turn a WHARP key name into a command for that device's Home Assistant integration: Android TV, Apple TV, disc players, Fire TV, Hisense VIDAA, LG webOS, Roku, Samsung, Sky, Sonos, WiiM, and generic IR-controlled TVs. |

### Dashboard cards

| Path | What it is |
|---|---|
| `dashboard/wharp-remote-cards.js` | Seven dashboard cards (head, D-pad, transport, volume and channel, number pad, spare keys, activities) that join into one on-screen remote and press keys through the Send Key script. |

### Related projects

| Project | What it adds to WHARP |
|---|---|
| [Tessera AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) | Transport, D-pad, volume and channel, number pad and activity tiles for Tessera touch screens. |
| [MASS](https://github.com/MrEcosse/MASS) | A Music Assistant display whose Sources page is a WHARP remote. |

### Documentation

| Path | What it covers |
|---|---|
| `docs/initial-install.md` | Setting up the ESP32 board in ESPHome. |
| `docs/activity-input-select.md` | Creating the Activity Selector helper. |
| `docs/start-activity-blueprint.md` | Installing and configuring the Start Activity blueprint. |
| `docs/off-activity-blueprint.md` | Installing and configuring the Off Activity blueprint. |
| `docs/device-mappers.md` | Installing and configuring Device Mappers, and creating and submitting new ones. |
| `docs/av-remote-router.md` | Installing and configuring the Router. |
| `docs/software-remote.md` | Pressing keys from dashboards, automations, Tessera wall panels and MASS displays with the Send Key script. |
| `docs/dashboard-cards.md` | Installing the dashboard cards and laying out an on-screen remote. |
| `docs/voice-assist.md` | Choosing an activity by voice, using the remote's microphone key and an Assist satellite. |
| `docs/using-ir.md` | Adding IR transmit and receive hardware, and the IR key slots for learned-IR buttons. |
| `docs/using-rf.md` | Adding a CC1101 for 433 MHz blinds, drapes and screens. |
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
