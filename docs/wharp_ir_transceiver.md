<!-- Build: 2026-10-20 09:46 -->

# WHARP IR Transceiver

A low-cost ESP32 infrared transmitter/receiver board that gives Home Assistant an IR blaster. Use it when you can't (or don't want to) attach IR hardware to your WHARP ESP32, for example when the equipment you want to control is in another room.
![IR Transceiver](../assets/ir-transceiver.png)


The ESPHome configuration it describes is `wharp_ir_transceiver.yaml` which is in the ``stand-alone-ir-transceiver`` folder under ``packages`` in the repo.

## What it does and doesn't do

**It does:**

- Transmit IR commands from Home Assistant to TVs, amps and other IR-controlled equipment, through Home Assistant's native infrared platform.
- Receive IR from ordinary IR remotes and show the decoded code in Home Assistant, which is handy for learning the codes your own equipment uses.

**It does not:**

- **Receive from the WHARP remote.** The WHARP remote is a wireless remote that talks to a USB dongle plugged into the WHARP receiver (an ESP32-S3 acting as a USB host). If a WHARP remote sends some IR commands then the IR receiver **MUST** be attached to the same board as the dongle. This board's USB-C port is power only, so the dongle can't be plugged into it either. WHARP key presses (RF or IR) always reach Home Assistant through the WHARP receiver; this board is an output (and code-learning) device that Home Assistant then drives.

## Hardware

Sold under names like "ESP32E-N4 Infrared Transmitter Receiver" (ESP32-WROOM-32E module, PCB marked `ESP32_IR_TR_WIFI_V1.1`). It arrives running a stock firmware with a built-in web portal.

| Function | GPIO | Notes |
|---|---|---|
| IR receiver | GPIO14 | Inverted |
| IR transmitter LED | GPIO4 | Carrier duty 50% |
| IR power enable | GPIO21 | **Must be HIGH** or the IR LED and receiver are unpowered |

- The PCB silkscreen is misleading (the "D5" label is not the receiver pin). Use the table above.
- The USB-C port is **power only**. It is not a serial/programming port.
- The 6-pin header is `GND, 5V, RX, TX, IO0, GND`.
- The IR LED and the receiver face different directions because of the fixed component orientation. If range is poor, angle the board or extend the LED on wires.

## Requirements

- Home Assistant 2026.4 or newer (for the native infrared platform).
- A recent ESPHome with the `ir_rf_proxy` component. This component is still marked experimental in the ESPHome documentation.

## First flash (via the stock web portal)

The key points: **build the OTA `.bin`, not the factory image**, and **don't give the stock firmware your Wi-Fi details**.

1. Copy `wharp_ir_transceiver.yaml` into ESPHome Device Builder and make sure `wifi_ssid`, `wifi_password` and `ap_password` are in your `secrets.yaml`. Your Wi-Fi details go into the ESPHome config, not the stock portal.
2. In Device Builder choose **Install → Manual download** and wait for the compile to finish.
3. Download the **OTA update** file. Don't use **Factory** (the portal rejects it with `Update Failed: Wrong Magic Byte`) and ignore **ELF** (debug only).
4. Power the board over USB-C. It starts its own Wi-Fi access point (named something like `IR_WIFI`). Join it, preferably from a computer, and browse to `192.168.4.1`.
5. Open the portal's **Update** option and upload the OTA `.bin`.
6. The board reboots into ESPHome, joins your Wi-Fi using the details in the YAML, and Home Assistant discovers it. Future updates can be done wirelessly from Device Builder.

### If you already entered your Wi-Fi in the stock portal

The stock firmware then reboots, joins your network, and **its web server stops listening**, so the upload page is gone. Options:

- Flash over serial using the header (below). This is the reliable route.
- Reset the stock firmware: a reporter in the community thread says that powering the board with the **RX and TX header pins jumpered together** returns it to the stock access point. We haven't verified this ourselves.

## Flashing over serial (fallback)

Because the USB-C port is power only, serial flashing uses the header and a 3.3 V USB-serial adapter.

1. Connect adapter GND to board GND, adapter TX to board RX and adapter RX to board TX. If you see nothing, swap TX and RX. Power the board over USB-C or the 5V pin, but not both.
2. Jumper **IO0 to GND**, then power the board up (or reset it) so it enters the bootloader.
3. Flash the **Factory** image from Device Builder (or with esptool).
4. Remove the jumper and power-cycle.

## In Home Assistant

| Entity | Purpose |
|---|---|
| IR Proxy Transmitter | Native infrared transmit entity. Integrations that support Home Assistant's infrared platform send IR through this. |
| IR Proxy Receiver | Native infrared receive entity. |
| Last IR Received (diagnostic) | Decoded code from the last IR received, for NEC, Samsung, Sony, LG, RC5 and Panasonic. Other protocols appear in the device log only. |
| Test IR Send (diagnostic) | Sends a test Samsung power code. Handy with a phone camera to check the LED, or on a Samsung TV. |

The power-enable pin (GPIO21) is switched on at boot and deliberately hidden from Home Assistant so it can't be turned off by accident.

Notes:

- Home Assistant only provides the transmit entity. Something needs to use it to turn a code into a TV or amp command. Check the documentation of the integration you intend to use for infrared-platform support.
- Commands sent through the native infrared entity arrive as raw timings, so the device can't report which protocol or code was sent. **Last IR Received** covers receive only.

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| `Update Failed: Wrong Magic Byte` in the portal | You uploaded the Factory image. Use the OTA update file. |
| Stock web portal no longer reachable | Wi-Fi was entered in the stock portal. Flash over serial or try the RX/TX reset. |
| No LED output at all | GPIO21 power pin not high, or wrong transmit pin (GPIO4 on this board). |
| Receiver shows nothing | Check GPIO14 with `inverted: true`; check the board is facing the remote. |
| Short range | LED and receiver point different ways; angle the board or extend the LED. |
| Device not discovered | Check Wi-Fi details in `secrets.yaml`; look for the `wharp-ir-transceiver-fallback` access point. |

## Credits

Pinout and flashing guidance came from the Home Assistant community thread "[Solution] ESP32 Infrared WiFi Module (ESP32E-N4 Infrared Transmitter Receiver) - Correct Pinout for ESPHome" (community.home-assistant.io/t/1003067), in particular posts by balu79 and coreystup.
