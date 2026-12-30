# Initial Installation on ESP32 Device

*Step 7 of the [installation guide](installation.md) · Next: [Choose the remote in the Router](installation.md#step-7-set-up-the-receiver)*

The simplest way to create your WHARP hub on your ESP32 device is via ESPHome Builder.

Open ESPHome Builder and click on the **+Create Device** button at the bottom right hand side of the screen.

Select the `Create a New Project` option. 

Then type `ESP32-DevKit` into the search box and select the `DevKitC-1` option.

![Selecting the board](../assets/DevKit-select.png)

You now need to give your device a friendly and meaningful name such as `WHARP Lounge Remote`. Then click on Finish Setup.

![Naming the board](../assets/board-setup.png)

This will produce the initial configuration for the board as shown below.

![Initial Configuration](../assets/initial-config.png)

Now upload this to your board via a USB cable by clicking on `Install Now`. The easiest way is to connect the device by plugging it into your computer.  Use the USB port marked `COM` on the board. Follow the instructions given and upload the intial configuration.

Once this has been completed and you have sucessfully connected to your new WHARP hub over WiFi you are ready to configure it fully.

Next in Home Assistant you need to adopt the board.  This will be discovered automatically but you need to add it into Home Assistant from within **Settings → Integrations**.


## Preparing the S3 Board

Now **disconnect the power** from the board.

| Image | Description |
|---|---| 
| ![Board with Dongle](../assets/board-with-dongle.jpg) |The ESP32-S3 board you need has two USB-C ports. The one on the left is where the dongle lives; it is marked USB on the underside. |
| ![Board Underside](../assets/board-underside.jpg) | The other one is labelled COM and is where you connect your computer for the initial upload of ESPHome. |
|![Board Solder](../assets/board-solder-jumper.jpg)|Also on the underside are the small solder jumper pads that you need to bridge. This is labelled USB-OTG. When you make that bridge, the USB port becomes an OTG port, which means it can supply power to the remote's dongle. As you can see, my soldering isn't the best, but it works.|


 
**Once that join has been made, the left USB port SUPPLIES 5V instead of receiving it, so DO NOT connect your computer to that port after the pads have been bridged; otherwise, bad things will happen.**

That's why we recommend preparing the intial installation over a USB cable before making the solder join.

Ensure the power is disconnected from the board.  Now plug in the Remote's dongle via the OTG adaptor.  We recommend that you do not unplug or plug the dongle whilst the board is powered.

With the dongle connected **power up** the ESP32 again.

### Powering the board

How you power the board depends on whether you are adding [IR boards](using-ir.md). The board has two solder pads that matter (one on the underside one on the topside):

| Pad | What it does | Default |
|---|---|---|
| **USB-OTG** | Ties the 5V of the two USB-C sockets together, so the dongle in the USB socket is powered from whatever is powering the board. This is on the underside. | Open |
| **IN-OUT** | Connects the USB 5V to the board's **5V pin**. Left open, the pin does not carry the USB power and an IR board wired to it gets nothing. This is on the topside.| Open |

Choose the row that matches your build:

| Your build | Bridge | Power the board from |
|---|---|---|
| **Dongle only** (no IR boards) | USB-OTG | The **COM** port, with a USB charger or any 5V USB supply. |
| **Dongle and IR boards, one lead** | USB-OTG **and** IN-OUT | The **COM** port, with a USB charger. Wire the IR boards to the 5V and GND pins. |
| **Dongle and IR boards, separate supply** | USB-OTG only | A 5V supply connected to the **5V and GND pins**. Leave IN-OUT open and do not plug in a USB charger at the same time. |

Whichever you choose:

- **Use one power source at a time.** Bridging IN-OUT while also feeding the 5V pin from an external supply sets two supplies against each other and can push power back into the USB charger or computer. After USB-OTG is bridged, never connect a computer to the USB socket, and do not connect a computer to COM and the USB socket together.
- **Bridging IN-OUT removes a diode** that protects the USB supply. Check your IR wiring before you power the board, and measure the 5V pin to GND with a multimeter (set to DC volts) before connecting an IR board for the first time.
- **Use a decent supply.** An amplified IR blaster draws noticeable current in short bursts, so use a charger or supply rated at 1 A or more. If the board resets whenever it sends IR, check the supply first.
- **Board variations.** These pads are on the ESP32-S3 DevKitC-1 style boards used for WHARP. Other boards may name them differently or wire them differently, so check with a multimeter before assuming anything.

## Finalising the ESPHome YAML Code

Now add the following code you your WHARP remote YAML by clicking on the `Edit` button from within ESPHome Builder.

The wharp-core package is necessary, the others are optional depending on your setup.

If you are intending to send or receive IR take a look at the section on [using IR](/docs/using-ir.md)

```yaml

packages:
  wharp_core:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-core.yaml]
    refresh: 1d

  # Uncomment either or both once the IR hardware is wired up:
  # wharp_ir_tx:
  #   url: https://github.com/MrEcosse/WHARP
  #   ref: main
  #   files: [packages/wharp-ir-transmitter.yaml]
  #   refresh: 1d
  # wharp_ir_rx:
  #   url: https://github.com/MrEcosse/WHARP
  #   ref: main
  #   files: [packages/wharp-ir-receiver.yaml]
  #   refresh: 1d


```

Leave the `wifi:` section that ESPHome Builder created as it is, including its `ap:` fallback hotspot and `captive_portal:`. WHARP doesn't supply a fallback hotspot of its own, so that the hotspot password is yours rather than one published in this repository.

Install this updated version over WiFi and it will pull in the latest WHARP package and finalise your WHARP hub.

### Status LED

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
`substitutions:` if it isn't GPIO48). It isn't exposed to Home Assistant as
a light - it's status-only - but it does add three controls:

| Control | Type | What it does |
|---|---|---|
| Status LED Enabled | switch | Turns the LED off entirely (colors and key-press flash both) |
| Status LED Brightness | slider, % | Brightness of whichever status color is currently showing |
| Status LED Flash Brightness | slider, % | Brightness of the white flash on every key press |

The color itself depends on just two things - whether a dongle is currently
plugged in, and whether Home Assistant is connected:

| Colour | Dongle | Home Assistant |
|---|---|---|
| Off | - | - | Booting, or the Status LED Enabled switch is off |
| Solid green | Attached | Connected | Healthy |
| Solid magenta | Not attached | Connected | |
| Solid orange | Attached | Not connected | |
| Solid red | Not attached | Not connected | |

There's also a "USB HID Host Ready" sensor alongside the LED, if you'd
rather check that from Home Assistant than by eye - it reflects whether the
receiver's own USB stack came up, which is a different (and rarer) failure
than simply having no dongle plugged in.

## Home Assistant Page

If all the options have been enabled then Home Assistant will show the following page for the remote.

![HA Page](../assets/HA-interface.png)

When you press a key on your remote the LED Status light will flash (if enabled) and the details of the key you pressed will appear in Home Assistant.

Congratulations, your remote is now talking to Home Assistant. Next, [choose it in the Router](installation.md#step-7-set-up-the-receiver).