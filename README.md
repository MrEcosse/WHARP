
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

It is easiest to organise the system around ‘Activities’, such as Watch TV or Watch Blu-ray. You create a Home Assistant scripts to start these. Examples are provided.

I also provide a Home Assistant Routing Blueprint that routes each remote key press to the appropriate device within the Activity.

The remote does not need to track the current activity. The Up key always sends the same command; the routing Blueprint directs it to the correct device.

Whichever way you select an activity, the remote will always control the correct devices.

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

## Preparing the S3 Board

| Image | Description |
|---|---| 
| ![Board with Dongle](assets/board-with-dongle.jpg) |The ESP32-S3 board you need has two USB-C ports. The one on the left is where the dongle lives; it is marked USB on the underside. |
| ![Board Underside](assets/board-underside.jpg) | The other one is labelled COM and is where you connect your computer for the initial upload of ESPHome. |
|![Board Solder](assets/board-solder-jumper.jpg)|Also on the underside are the small solder jumper pads that you need to bridge. This is labelled USB-OTG. When you make that bridge, the USB port becomes an OTG port, which means it can supply power to the remote's dongle. As you can see, my soldering isn't the best, but it works.|


 
**Once that join has been made, the left USB port SUPPLIES 5V instead of receiving it, so DO NOT connect your computer to that port after the pads have been bridged; otherwise, bad things will happen.**

To be safe, I recommend installing ESPHome via a cable before bridging the pads. All updates after that will be made wirelessly, so there is no danger to your equipment.

## Status LED

The board also has an onboard addressable RGB LED, separate from its fixed
red power LED. Some boards need a second solder-jumper bridge (labelled
`RGB`, near the LED) before it will light at all - on others it's already
bridged from the factory, so check yours before assuming it's dead.

Its data pin varies by board revision - the original v1.0 boards use
**GPIO48**, v1.1 moved it to **GPIO38**. If you're not sure which you have,
flash a minimal test config with a `light: platform: esp32_rmt_led_strip`
entry on GPIO48 first, and try GPIO38 if nothing lights up.

Uncomment `wharp-status-light.yaml` in the `packages:` block once you've
confirmed your pin (override `wharp_status_light_pin` in your own
`substitutions:` if it isn't GPIO48) to get:

| Colour | Meaning |
|---|---|
| Off | Booting (deliberately not lit until wifi connects - see the comment in `wharp-status-light.yaml` if you're curious why) |
| Solid magenta | The USB Host / HID Host drivers failed to install - the remote will never work at all, whatever wifi/HA report. Worst problem, always wins over the states below. |
| Solid red | Wifi is down |
| Solid amber | Wifi is up, waiting to hear from Home Assistant |
| Solid dim green | Healthy - USB HID host ready, wifi and the Home Assistant API both connected |
| Fast cyan strobe | OTA update in progress (independent of the health states above) |

There's also a "USB HID Host Ready" sensor alongside the LED, if you'd
rather check that from Home Assistant than by eye.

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

## Setting up a new device

1. Copy `examples/my-device.yaml` into your own ESPHome config folder and rename it.
2. Give the device its own `name` in `substitutions:` (defaults to `wharp-remote`, with a display name of "WHARP Remote" in Home Assistant - override `wharp_friendly_name` if you want something else; `name` drives entity IDs/hostname, `wharp_friendly_name` is cosmetic only).
3. Add your wifi credentials and a fresh API encryption key to your own `secrets.yaml` (see below).
4. Uncomment the IR packages in the `packages:` block once you've wired up the transmitter/receiver hardware if you are using it. The [IR Installation Documentation](/docs/using-ir.md) includes details on how to wire and use the IR transmit and receive capabilities . 
5. `esphome run my-device.yaml`.

Your `secrets.yaml` (kept alongside your device YAML, outside this repo) needs:

```yaml
wharp_api_encryption_key: "<32-byte base64 key - esphome can generate one>"
wifi_ssid: "your-wifi-name"
wifi_password: "your-wifi-password"
```

### Keeping up to date

Every `packages:` entry has a `refresh:` setting (`1d` in the example).
ESPHome re-fetches this repo at that interval, so pushing a change here
reaches every device referencing it without any per-device edits. Pin
`ref:` to a tag instead of `main` if you'd rather update more deliberately.

## Home Assistant setup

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

## Status

Actively developed; hardware testing and wider distribution polish (the
reason this repo exists) are still in progress. It is currently private;
the goal is to make it public once it has been proven out on real
hardware, including a second remote and the IR transmit/receive hardware.
