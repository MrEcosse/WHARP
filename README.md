
<p align="center"><img src="assets/WHARP-logo-medium.png" alt="WHARP logo"> </p>

# WHARP - Wireless Home Assistant Remote Project

Sometimes, a simple remote control is all you need—whether you’re changing channels, adjusting the volume, pausing, or playing. In these situations, unlocking your phone or walking to a wall-mounted touch panel isn't convenient.

Several Home Assistant-compatible remote controls are available, but each has drawbacks. Many are expensive, require separate programming in addition to Home Assistant, or do not operate entirely locally.

WHARP changes that. It works with inexpensive ‘Air Mouse’ remotes, keeps all configuration within Home Assistant, and is both local and open source.

A wide range of airmouse remotes are available, so you should be able to find one that suits your needs.

WHARP acts as a wireless receiver for the remote by plugging the remote’s dongle into an ESP32-S3 development board. You can also add an infrared transmitter and receiver to extend the capabilities and create a complete AV control hub.


##  How it works
WHARP uses Home Assistant to turn an inexpensive, basic remote into a smart controller.

The remote communicates with its dongle, while the ESP32 board captures each key press and sends it to Home Assistant. Home Assistant can then use those inputs to trigger any action in your home.

![Schematic](assets/wharp-overview.svg)

The complete WHARP system then uses Blueprints to create Home Assistant Automations and Scripts to control your AV equipment.  This is based on the <b>Activity</b> principal triggered by an ``Input Select`` in Home Assistant.

Blueprints are also supplied for various Device Mappers that simplify the mapping of the remote keys to individual devices.

You can easily create and expand the system as required by creating your own Blueprints and Automations based on the key presses received from the remote.

The remote does not need to track the current activity. The Up key always sends the same command; the routing Blueprint directs it to the correct device.

The next question is how to select or change an activity from the remote.

For a start, the Blueprint lets you choose a default Activity that starts when the system is off and you press the Power button.

Then on some remotes there are 'spare' icon buttons that you can assign to different activities.


![Remote Close Up](assets/spare-buttons.png)

Alternatively, you can use a separate touch panel or your phone to select or switch activities.

You can also select an activity using a voice assistant.

But the main aim of the remote and the project is primarily to allow control of the Activity.

On the subject of voice control, the remotes’ microphone cannot currently communicate with Home Assistant, and future support is uncertain. However, you can use the remote’s microphone button to wake your voice assistant.

Although these remotes are often called Air Mice, WHARP ignores their gyroscopic movement.

There is further documentation for programming your [Activity Scripts](/docs/writing-activity-scripts.md) and using the Routing Blueprint within the Blueprint itself.

## What you will need:
| Image | Description |
|---|---| 
| ![S3 Board](assets/ESP32-S3.avif) | **S3 Development Board**<br> The expansion board is not necessary, but it does make wiring a little easier<br>US $10 |
| ![Remote 01](assets/air-remote-01.png) ![Remote 02](assets/air-remote-02.png) | **AirMouse Remote Control**<br>There are many models available, and the ones that have been tested will be listed below. You need one with a dongle, not just Bluetooth or infrared.<br>Approx US $9.50|
| ![OTG](assets/otg-dongle.png) | **OTG Adapter**<br>To convert the USB output on the board to USB-A for the dongle<br>US $1 |
| ![TX-RX](assets/ir-rx-tx.png) ![IR Blaster](assets/ir-blaster-board.png)| **Optional IR Receiver and Transmitter**<br>US $2.25|

### Total cost under US $25!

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



## Home Assistant Blueprint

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

## Remotes Known to Work

Some of these I don't have an exact model for but use the images to search for the product on your favourite shopping site.
| Remote | Derscription |
|---|---|
| ![Remote 01](assets/air-remote-01.png)  | **Model Number Unknown**<br>This remote has Bluetooth and IR learning capapbilities, but we use it in 'out of the box' mode with its dongle |
|![Remote 02](assets/air-remote-02.png) | **MRSVI MX3**<br>This remote has a full keyboard on the rear which can be used with media players to help search |
|![Remote 03](assets/G20S-PRO.png) | **G20S PRO**<br>The non-Bluetooth version as we only use the communication via the dongle|

If you are are evaluating another remote for use with WHARP try there are a number of things to bear in mind.  Any key on the remote you want to use MUST send a command to the remote's dongle.  There are some remotes where the 'special' keys will only send an IR command or are used to switch the remote into a different mode.  These are not suitable as it will not be possible to use those keys withing WHARP.

If you have a remote with a key that is not recognised by WHARP create an Issue giving as much details as possible about the remote and the key that is not recognised.

## Status

Actively developed; hardware testing and wider distribution polish (the
reason this repo exists) are still in progress. It is currently private;
the goal is to make it public once it has been proven out on real
hardware, including a second remote and the IR transmit/receive hardware.
