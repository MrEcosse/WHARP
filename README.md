
<p align="center"><img src="assets/WHARP-logo-medium.png" alt="WHARP logo"> </p>

# WHARP - Wireless Home Assistant Remote Project

WHARP has been developed to provide an open source activity based Home Assistant universal remote.

Because sometimes, a simple remote control is all you need—whether you’re changing channels, adjusting the volume, pausing, or playing. In these situations, unlocking your phone or walking to a wall-mounted touch panel isn't convenient.

Several Home Assistant-compatible remote controls are available, but each has drawbacks. Many are expensive, require separate programming in addition to Home Assistant, or do not operate entirely locally.

WHARP changes that. It works with inexpensive ‘Air Mouse’ remotes, keeps all configuration within Home Assistant, and is both local and open source.

A wide range of airmouse remotes are available, so you should be able to find one that suits your needs. We have some recommendations that have been tested as working.


##  How it works
WHARP uses Home Assistant to turn an inexpensive, basic airmouse remotes into a smart controller.

The remote communicates with its dongle, while the ESP32 board captures each key press and sends it to Home Assistant. Home Assistant can then use those inputs to trigger any action in your home.

![Schematic](assets/wharp-overview.svg)

A key pressed event is then available within Home Assistant which you can use in automations.

The complete WHARP system takes this further by providing a set of Blueprints to help you create Home Assistant Automations and Scripts to control your AV equipment.  This is based on the <b>Activity</b> principal triggered by an ``Input Select`` in Home Assistant.

A WHARP Router Blueprint is available to send the received remote commands to the current active source Device Mapper.

WHARP Device Mapper Blueprints then take the key-presses and pass the command to the underlying Home Assistant integration.

To launch each activity (and turn the system off) a WHARP Activity Blueprint is provided which intelligently turns on the required devices and selects inputs.

Where a specific Device Mapper is not available you can use the generic TV or Media Player Blueprints to create your own.

It is important to remember that WHARP does not control equipment on its own.  You must have a working Home Assistant integration for each of the devices you wish to control.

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

![Touchpanel](assets/touchpanel.jpg)

You can also select an activity using a voice assistant.

And of course from the Home Assistant companion phone app.  Just create a simple dashboard to select the Activity.

The main aim of the remote is the convenience of simple control such as channel changing and menu navigation.  Things you don't want to crack open an app for.

###  Microphone and Mouse Control

On the subject of voice control, the remotes’ microphone cannot currently communicate with Home Assistant, and future support is uncertain. However, you can use the remote’s microphone button to wake your voice assistant.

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


## This repository

Everything reusable lives in this repository. Your own device config
references it via ESPHome's `packages:` mechanism and always pulls the
latest version; there is nothing to copy or keep in sync by hand.

## What's in here

| Path | What it is |
|---|---|
| `components/wharp_remote/wharp_remote.h` | The custom component: installs the ESP32-S3 USB Host stack, parses HID keyboard/consumer/mouse reports from the dongle, and publishes key events. |
| `packages/wharp-core.yaml` | Required. Sensors/event entity, the `esphome:` block that wires up `wharp_remote.h`, and the common ESP32-S3/logger/OTA/wifi-AP/captive-portal boilerplate. |
| `packages/wharp-ir-transmitter.yaml` | Optional. IR blaster support (raw replay + `climate_ir` for AC units) via ESPHome's `remote_transmitter`. |
| `packages/wharp-ir-receiver.yaml` | Optional. IR capture/decode via ESPHome's `remote_receiver`, so you can read codes off an existing remote. |
| `packages/wharp-status-light.yaml` | Optional. Drives the board's onboard addressable RGB LED to show boot/wifi/HA-connection status at a glance, plus an instant flash on every key press. See "Status LED" below. |
| `blueprints/wharp_av_remote_router.yaml` | Home Assistant automation blueprint that routes the remote's key events to whichever AV source is currently active. |
| `examples/my-device.yaml` | A minimal starting point for your own device config. |


### Keeping up to date

Every `packages:` entry has a `refresh:` setting (`1d` in the example).
ESPHome re-fetches this repo at that interval, so pushing a change here
reaches every device referencing it without any per-device edits. Pin
`ref:` to a tag instead of `main` if you'd rather update more deliberately.

## Setting up a new device

Follow the Initial Install [Initial Install](/docs/initial-install.md) instructions



## Home Assistant Blueprints

Copy `blueprints/wharp_av_remote_router.yaml` into
`config/blueprints/automation/` in your Home Assistant config (or a
subfolder of it), reload blueprints, and create an automation from it:
one copy per physical remote, each pointing at that remote's own
"Key Pressed" event entity.

## Creating the Current Activity helper

The Blueprint needs somewhere to keep track of which AV activity is
currently active, so it knows where to route each key press and whether
the system counts as "off". This is an ordinary Home Assistant **helper**
you create once yourself - WHARP doesn't create it for you.

1. Go to **Settings → Devices & Services → Helpers → + Create Helper → Dropdown**.
2. Give it a name, e.g. `AV Source` (this creates `input_select.av_source`).
3. Add one option for **Off**, plus one option per activity - using the
   exact same names you'll use as the top-level keys in the Blueprint's
   routing table (e.g. `Apple TV`, `Kodi`, `Watch Fire TV`). Matching is
   case-insensitive, but the words themselves need to match.
4. Save it.

Then, when you create your automation from the Blueprint:
- Point **Active source entity** at this helper (`input_select.av_source`).
- Set **Off state** to whatever you called the off option (`Off` by default).

## Create your Activity Scripts

Your activity scripts are what actually keep the helper in sync - the
Blueprint only ever reads it:
- Each activity-start script (the one launched by `power_on_script`, or
  one you trigger yourself when switching activities) should call
  `input_select.select_option` against this helper with its own activity
  name, as one of its first actions.
- Your `power_off_script` should set it back to the Off option.

There is more help available to create your [Activity Scripts](/docs/writing-activity-scripts.md).

The remote itself never needs to know which activity is active - the
helper, kept up to date by your own scripts, is what makes the Blueprint's
routing table find the right entry for every key press.



## Status

Actively developed; hardware testing and wider distribution polish (the
reason this repo exists) are still in progress. It is currently private;
the goal is to make it public once it has been proven out on real
hardware, including a second remote and the IR transmit/receive hardware.
