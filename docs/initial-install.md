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

## Status LED

The board also has an onboard addressable RGB LED, separate from its fixed
red power LED. 

This can be used to show the status of your hub.  If you want to use it then proceed as follows:

Some boards need a second solder-jumper bridge (labelled
`RGB`, near the LED) before it will light at all - on others it's already
bridged from the factory, so check yours before assuming it's dead.

Its data pin varies by board revision - the original v1.0 boards use
**GPIO48**, v1.1 moved it to **GPIO38**. If you're not sure which you have,
flash a minimal test config with a `light: platform: esp32_rmt_led_strip`
entry on GPIO48 first, and try GPIO38 if nothing lights up.

Once you are happy add the following lines underneath the others in the packages block.

```yaml
  # overide wharp_status_light_pin above if yours is GPIO38 instead:
   wharp_status_light:
     url: https://github.com/MrEcosse/WHARP
     ref: main
     files: [packages/wharp-status-light.yaml]
     refresh: 1d

```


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

If you have added these lines install onto your device again.

## Home Assistant Page

If all the options have been enabled then Home Assistant will show the following page for the remote.

![HA Page](../assets/HA-interface.png)

When you press a key on your remote the LED Status light will flash (if enabled) and the details of the key you pressed will appear in Home Assistant.

Congratulations you have a working WHARP remote.