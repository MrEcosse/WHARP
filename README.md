
<p align="center"><img src="assets/wharp-hero-readme.jpg" alt="The WHARP logo beside a selection of handheld Air Mouse remotes and their USB dongles"></p>

# WHARP - Wireless Home Assistant Remote Project

<p align="center">
  <a href="https://github.com/MrEcosse/WHARP/releases/latest"><img src="https://img.shields.io/github/v/release/MrEcosse/WHARP?label=release&color=0796CF" alt="Latest release"></a>
  <a href="LICENSE"><img src="https://img.shields.io/github/license/MrEcosse/WHARP?color=2f6f4f" alt="Licence: AGPL-3.0"></a>
  <a href="https://www.home-assistant.io"><img src="https://img.shields.io/badge/Home%20Assistant-2024.10%2B-18BCF2?logo=homeassistant&logoColor=white" alt="For Home Assistant 2024.10 and later"></a>
  <a href="https://esphome.io"><img src="https://img.shields.io/badge/ESPHome-ESP32--S3-000000?logo=esphome&logoColor=white" alt="Receiver built with ESPHome on an ESP32-S3"></a>
  <a href="docs/device-mappers.md"><img src="https://img.shields.io/badge/device%20mappers-17-5319e7" alt="17 Device Mappers"></a>
  <a href="https://github.com/MrEcosse/WHARP-Dashboard-Cards"><img src="https://img.shields.io/github/v/tag/MrEcosse/WHARP-Dashboard-Cards?sort=semver&label=dashboard%20cards&color=0796CF" alt="WHARP Dashboard Cards"></a>
  <a href="https://github.com/MrEcosse/WHARP/discussions"><img src="https://img.shields.io/github/discussions/MrEcosse/WHARP?label=community&color=6b5b95" alt="Community discussions"></a>
  <a href="https://buymeacoffee.com/MrEcosse"><img src="https://img.shields.io/badge/buy%20me%20a%20coffee-support%20WHARP-FFDD00?logo=buymeacoffee&logoColor=black" alt="Buy me a coffee"></a>
</p>

WHARP is an open source, activity-based universal remote for Home Assistant. Its main aim is to make a simple, inexpensive 'Air Mouse' remote the day-to-day control for even the most sophisticated AV system.

Why? Because sometimes a simple remote control is all you need, whether you're changing channels, adjusting the volume, or pausing and playing. At those moments, unlocking your phone or walking to a wall-mounted touch panel isn't convenient.

But WHARP takes this much further, with one idea: **set up once, use any remote**.

Alongside a physical handheld remote, from around $25 including the receiver, you can use a [dashboard](/docs/dashboard-cards.md) on your phone, a [Tessera wall panel](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) or a [MASS display](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md). There is no separate remote to design for each activity: one dashboard or panel layout works for them all.

There are other remote controls that work with Home Assistant, but they have drawbacks. Many are expensive, need separate programming alongside Home Assistant, or are not entirely local or open source.

WHARP changes that. It works with inexpensive remotes, keeps all the configuration within Home Assistant, and is both local and open source. A wide range of Air Mouse remotes is available, so you should be able to find one that suits you. These ones have been [tested and are known to work](/docs/remotes-known-to-work.md). Many others should work too, although we can't promise that every one will.

WHARP includes everything you need to connect an Air Mouse to Home Assistant through ESPHome, along with the Blueprints and dashboard cards to create a complete universal remote control system, along the lines of the Logitech Harmony range and its companion remote.

> **Try it before you buy anything.** You can set up and test WHARP with just Home Assistant and the equipment you already have, using a remote on your dashboard. Add the handheld remote when you are happy with it. See the [installation guide](/docs/installation.md).

## How it works

WHARP uses Home Assistant and ESPHome to turn inexpensive, basic Air Mouse remotes into smart controllers.

The remote talks to its own USB dongle, just as it was designed to. The difference is that the dongle is plugged into an ESP32 board, which captures each key press and sends it to Home Assistant. WHARP's Blueprints then route each key press to the right equipment. This diagram shows how it all fits together.

![How the parts of WHARP fit together](assets/wharp-overview.svg)

WHARP is based on **activities**, such as *Watch TV* or *Listen to CD*. The activity that is running is held in one place, the **Activity Selector**, which is a Dropdown (Input Select) helper in Home Assistant. Change the selector and the activity changes.

Four kinds of Blueprint do the work:

- **Start Activity** turns on the devices an activity needs and selects their inputs.
- **Off Activity** turns the system off.
- The **Router** sends each key press to the Device Mapper for the activity that is running.
- **Device Mappers** turn each key press into a command for a device's Home Assistant integration.

If there is no Device Mapper for your device, you can create your own, or use the generic TV or Disc Player one. The generic ones work with any remote entity, such as an IR blaster.

**It is important to remember that WHARP does not control equipment on its own. You must have a working Home Assistant integration for each of the devices you wish to control.**

If a device has no Home Assistant integration but can be controlled by IR, you can add an IR transmitter (and receiver) to the WHARP receiver, or use any IR transceiver that works with Home Assistant.

## Why simple 'dumb' remotes work

These remotes work because they don't need to keep track of which activity is running. That is all handled within Home Assistant by the WHARP Router and Device Mappers.

The same is true of a dashboard or touch panel. It only has to say which key was pressed, so it never needs to know which devices are in the room. Change your TV, and only its Device Mapper changes.

## Selecting and changing activities

### With the physical remote

This depends on the remote you choose. With any of them, you can set which activity starts when you press the power button while the system is off. This is ideal for your most common activity.

Some remotes also have 'spare' icon buttons, like the ones highlighted here. The WHARP Router lets you choose which activity each one starts.

![Spare buttons on a remote, highlighted](assets/spare-buttons.png)

### With anything that can change the Activity Selector

Because an activity starts whenever the Activity Selector changes, anything in Home Assistant that can change it can start an activity.

![The WHARP Activity Selector in Home Assistant](assets/activity-selector.png)

That gives you three more control methods to choose from. Each one lets you pick the activity and also has the keys to control it. The keys go through the [WHARP - Send Key](/docs/software-remote.md) script, so the Router handles them exactly as if they came from the physical remote.

### Dashboard cards

The [WHARP dashboard cards](/docs/dashboard-cards.md) put a complete remote on any Home Assistant dashboard, including the companion app on your phone. It is built from segments that join together, so you can lay it out vertically or horizontally with just the keys you want. It is also a good way to set up and test WHARP before a physical remote arrives.

![A WHARP remote on a Home Assistant dashboard](assets/dashboard-remote-horizontal.png)

### Tessera touch panels

[Tessera](https://tessera-maxgramser.on-forge.com/) turns inexpensive ESP32 touch screens into Home Assistant panels. The [AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) plugin adds tiles for activities, transport, D-pad, volume, channels and numbers, which can sit alongside your heating, curtains and lighting scenes. See [Tessera wall panels](/docs/software-remote.md#tessera-wall-panels) for ready-made key settings.

![A Tessera panel with the AV controls alongside heating, curtains and lighting scenes](assets/tessera-av-panel.jpg)

### MASS displays

[MASS](https://github.com/MrEcosse/MASS) is a display for Music Assistant that can be a WHARP remote too. Its [Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md) has a button for each activity and shows the controls that suit the one that is running. See [MASS displays](/docs/software-remote.md#mass-displays) for how to connect it.

![The MASS Sources page](assets/mass-sources-page.jpg)

### Which remote for what

Use any mix of these in a room. They all work with the same Router, Activity Selector and Device Mappers.

| Remote | Good for | Shows the running activity | Volume repeats when held |
|---|---|---|---|
| **Air Mouse remote** ([tested models](/docs/remotes-known-to-work.md)) | Everyday use from the sofa | No | Yes |
| **[Dashboard cards](/docs/dashboard-cards.md)** | A phone, tablet or PC, and testing before a remote arrives | Yes | Yes |
| **[Tessera AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls)** | A touch screen on the wall or a table | Yes, with the Selector grid | No, one step per tap |
| **[MASS Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md)** | A room that already has a MASS music display | Yes | Yes |

### Using your voice

You can also choose an activity with a voice assistant. Home Assistant Voice works best for this.

If your remote has a microphone button, WHARP can use it to wake your voice assistant, so you press the button and say the activity you want. The remote's own microphone isn't used, as it cannot currently send sound to Home Assistant, and future support is uncertain. See [Voice Assist](/docs/voice-assist.md).

### A note on 'Air Mouse'

Although these remotes are often called Air Mice, WHARP ignores their gyroscopic movement and only uses their keys.

## What you will need

These are the parts for the handheld remote. You don't need any of them to [set up and test WHARP](/docs/installation.md) with a dashboard remote.

| Image | Description |
|---|---|
| ![ESP32-S3 development board with two USB-C ports](assets/esp32-s3-board.png) ![Cased 01](assets/wharp-cased-01.jpg) ![Cased 02](assets/wharp-cased-02.jpg)| **S3 Development Board**<br>You need the board with two USB ports as shown.  Whilst 8MB is fine, 16MB gives the headroom for further expansion. Cases are available which give a more finished look. The green terminal base in some of our photos is optional: it is handy for testing, but a case looks neater.<br>from US $10 excluding case |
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

## Installation

The [installation guide](/docs/installation.md) takes you through WHARP step by step, starting with the parts that need no new hardware.

## This repository

Everything reusable lives in this repository. The ESP32 receiver's config
references it through ESPHome's `packages:` mechanism and always pulls the
latest version, so there is nothing to copy or keep in sync by hand. The
Blueprints are imported into Home Assistant, and the
[dashboard cards](https://github.com/MrEcosse/WHARP-Dashboard-Cards) are installed from the Home Assistant
Marketplace.

## What's in here

### ESPHome (the receiver)

| Path | What it is |
|---|---|
| `components/wharp_remote/wharp_remote.h` | The custom component: installs the ESP32-S3 USB Host stack, parses HID keyboard/consumer/mouse reports from the dongle, and publishes key events. |
| `packages/wharp-core.yaml` | Required. Sensors/event entity, the `esphome:` block that wires up `wharp_remote.h`, and the common ESP32-S3/logger/OTA boilerplate. Your own device YAML supplies Wi-Fi, the API key and the fallback hotspot. |
| `packages/wharp-ir-transmitter.yaml` | Optional. IR blaster support (raw replay + `climate_ir` for AC units) via ESPHome's `remote_transmitter`. |
| `packages/wharp-ir-receiver.yaml` | Optional. IR capture/decode via ESPHome's `remote_receiver`, so you can read codes off an existing remote. |
| `packages/wharp-ir-keys.yaml` | Optional (needs both IR packages). 12 slots that turn learned-IR remote buttons into normal WHARP key presses. |
| `packages/wharp-status-light.yaml` | Optional. Drives the board's onboard addressable RGB LED to show boot/wifi/HA-connection status at a glance, plus an instant flash on every key press. |
| `examples/my-device.yaml` | A minimal starting point for your own device config. |
| `examples/my-device-local-test.yaml` | The same example, pointing at a local copy of this repo instead of GitHub. Handy for testing your own changes before they are on GitHub. |
| `packages/wharp-rf.yaml` | Optional. A CC1101 433 MHz radio: learn and send fixed-code RF signals for blinds, drapes and screens. |
| `packages/wharp-rf-dooya.yaml` | Optional (needs wharp-rf.yaml). Dooya blind support for the community Dooya RF Covers integration. |
| `packages/wharp-rf-covers.yaml` | Optional (needs wharp-rf.yaml). Two learnable RF covers, such as a projector screen and a window covering, with Open, Close and Stop. |
| `packages/stand-alone-ir-transceiver/wharp_ir_transceiver.yaml` | Optional. A separate ESP32 IR transceiver board for equipment the WHARP board can't reach. See `docs/wharp_ir_transceiver.md`. |

### Home Assistant blueprints

| Path | What it is |
|---|---|
| `blueprints/wharp_activity.yaml` | **WHARP - Start Activity.** An automation blueprint, one per activity, that starts when the Activity Selector changes to that activity. Powers on and readies your equipment, selects inputs, and sets the lights and drapes. |
| `blueprints/wharp_off_activity.yaml` | **WHARP - Off Activity.** The counterpart that runs when the Activity Selector changes to Off. Turns equipment off, sets the room, then cuts master power after a delay. |
| `blueprints/wharp_av_remote_router.yaml` | **WHARP AV Remote Router.** An automation blueprint, one per remote, that turns Power and activity keys into Activity Selector changes, handles volume, and sends every other key to the Device Mapper for the running activity. |
| `blueprints/wharp_voice_assist.yaml` | **WHARP - Voice Assist.** A script blueprint that asks "What would you like to do?" on an Assist satellite and sets the Activity Selector from the answer. |
| `blueprints/wharp_send_key.yaml` | **WHARP - Send Key.** A script blueprint that presses a WHARP key from software (a dashboard button, an automation or a touch screen), handled by the Router as if it came from the remote. |
| `blueprints/wharp_device_*.yaml` | **WHARP Device Mappers.** Script blueprints, one per device, that turn a WHARP key name into a command for that device's Home Assistant integration: Android TV, Apple TV, disc players, Fire TV, Hisense VIDAA, LG (webOS and infrared), Music Assistant, Roku, Samsung (Smart TV and infrared), Sky, Sony Bravia, Sonos, WiiM, and generic IR-controlled TVs. |

### Related projects

| Project | What it adds to WHARP |
|---|---|
| [WHARP Dashboard Cards](https://github.com/MrEcosse/WHARP-Dashboard-Cards) | Seven dashboard cards (head, D-pad, transport, volume and channel, number pad, spare keys, activities) that join into one on-screen remote. |
| [Tessera AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) | Transport, D-pad, volume and channel, number pad and activity tiles for Tessera touch screens. |
| [MASS](https://github.com/MrEcosse/MASS) | A Music Assistant display whose Sources page is a WHARP remote. |

### Documentation

| Path | What it covers |
|---|---|
| `docs/installation.md` | Start here: installing and testing WHARP, step by step. |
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
| `docs/wharp_ir_transceiver.md` | Setting up the optional stand-alone IR transceiver board. |
| `docs/release-notes-1.0.1.md` | What's new in 1.0.1. |
| `docs/release-notes-1.0.0.md` | What's new in 1.0.0. |
| `docs/release-notes-0.9.0.md` | What's new in 0.9.0. |
| `docs/release-notes-0.1.0.md` | What's new in 0.1.0. |

The `assets/` folder holds the images used in the docs.

### Keeping up to date

**Receiver firmware.** The examples use `ref: main`, which always points at
the latest WHARP release. This is the easiest choice for most people.

Your receiver doesn't update itself, and Home Assistant won't tell you when
there is a new WHARP release. The new version is picked up the next time the
firmware is built, which happens when you:

- **update ESPHome** on the device, which brings in the latest WHARP at the
  same time, or
- **choose Install** for the device in ESPHome Builder, at any time.

The **WHARP Build** sensor shows which version the receiver is running. If it
hasn't changed after an install, ESPHome may have used its saved copy, which
it keeps for up to a day (`refresh: 1d`). Try again the next day, or set
`refresh: always` for that install.

If you'd rather choose when WHARP changes, set `ref:` to a release tag such
as `v1.0.1`. The receiver then stays on that release until you change the tag
and install again.

To update a Blueprint, choose **Re-import blueprint** from its menu in Home
Assistant. New versions of the dashboard cards appear under **Settings >
Updates**.

## Status

Current release: **1.0.1**. See the [1.0.1](docs/release-notes-1.0.1.md) and
[1.0.0](docs/release-notes-1.0.0.md) release notes, and the [0.9.0 release notes](docs/release-notes-0.9.0.md) for everything
that is new since 0.1.0.

> **A note on the branches.** Use `main`, which is what the ESPHome examples
> (`ref: main`) and the blueprint Import links point at. The `dev` branch is
> where work in progress happens: it can change or break at any time, so
> don't point a device or a blueprint at it unless you are testing
> something specific. To update more deliberately, pin `ref:` to a release
> tag such as `v1.0.1`.

Device Mappers marked with an asterisk in the
[Device Mappers](docs/device-mappers.md) list haven't yet been tested on
real equipment. Reports, either way, are very welcome as GitHub issues.

## Licence

WHARP is licensed under the [GNU Affero General Public License v3.0](LICENSE)
(AGPL-3.0) from version 1.0.1. Releases up to and including 1.0.0 were
published under the MIT licence.
