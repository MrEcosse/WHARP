# Initial Installation on ESP32 Device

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

Once the USB-OTG pads are bridged, the dongle is powered from the board's 5V supply, so that supply has to come from somewhere reliable. How the two USB ports and the 5V pins are wired together varies between boards, so **do not assume** that powering the board through the COM port also puts 5V on the board's 5V pin.

On the board we tested, the 5V and GND pins were only live when power came in through the **USB** port (the one the dongle uses), and **not** when it came in through the COM port. COM still ran the ESP32, but nothing wired to the 5V pin, such as an IR board, got power from it. Check your own board with a multimeter (5V pin to GND) before you wire anything to it.

The options, from simplest to neatest:

1. **Power the 5V and GND pins from a small 5V supply.** The board, the dongle (through the bridged USB port) and any IR boards all run from it. Keep COM for flashing and viewing logs only.
2. **Power through the USB port itself** using an OTG adapter that has a power input ("OTG with charging" or "host and charge"). The dongle plugs into the adapter and the power lead goes into its other socket. Use a power supply or charger, never a computer's USB port (see the warning above), and unplug COM from your computer when you do.
3. **Check your board's schematic.** Some boards connect the COM port to the 5V pin through a diode or a second jumper. If yours does, powering through COM alone is enough.

If you add the [IR boards](using-ir.md), allow for them: an amplified IR blaster draws noticeable current in short bursts, so use a supply rated at 1 A or more. If the board resets whenever it transmits IR, the supply is the first thing to check.

Because of this, a build with a dongle and IR boards in one box needs a little more than "two USB leads": plan for one of the options above.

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

Congratulations you have a working WHARP remote.