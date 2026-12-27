# Using RF (433 MHz)

Many blinds, drapes, projector screens and simple remote sockets are controlled by a 433 MHz radio remote. With a **CC1101** radio module on your WHARP board, Home Assistant can listen to those remotes and send the same signals itself. A blind or screen then becomes an ordinary Home Assistant cover, so your [Start Activity](start-activity-blueprint.md) automations can open the drapes or lower the screen for you.

> **Status: tested on real hardware.** Receiving, learning and sending fixed-code remotes, and Dooya blinds, have been confirmed working with a CC1101 on an ESP32-S3. Results will vary with the device and its remote, and Somfy and other rolling-code systems are not supported. Please open an issue with what you find.

## What it can and cannot do

| Works | Does not work |
|---|---|
| **Fixed-code** remotes. Each button always sends the same code. This is most cheap blind, screen and socket remotes. | **Rolling-code** systems, such as Somfy RTS. Copying a button press does not work because the code changes every time. These need a dedicated package. |
| **Dooya** one-way (DC series) blind motors and their rebrands (Zemismart, AM43, Cherub, Raex), through the community Dooya integration. | **Two-way** motors, such as Dooya DD series and Motionblinds CMD-02-P. |
| 433.92 MHz, the most common frequency. | Other frequencies need the `rf_frequency` setting changed, and not every remote uses a standard protocol. |

Blind positions are **estimates**: a one-way motor never reports where it is.

## What you need

- The WHARP S3 board, set up as in [initial install](initial-install.md).
- A **CC1101** 433 MHz module. Boards such as the green E07 are common. They run at **3.3 V only**; never connect one to 5V.
- Dupont wires. For better range, replace the coil antenna with a straight 17.3 cm wire.

## Wiring

The default pins avoid the USB pins (GPIO19 and 20), the IR pins (4 and 5), the status LED, and the strapping and flash pins.

| CC1101 pin | ESP32-S3 | Setting |
|---|---|---|
| VCC | 3V3 | |
| GND | GND | |
| CSN | GPIO10 | `rf_cs_pin` |
| SCK | GPIO12 | `rf_sck_pin` |
| MOSI (SI) | GPIO11 | `rf_mosi_pin` |
| MISO (SO) | GPIO13 | `rf_miso_pin` |
| GDO0 | GPIO6 | `rf_tx_pin` (transmit) |
| GDO2 | GPIO7 | `rf_rx_pin` (receive) |

Check your module's silkscreen before you connect power. On some modules the VCC and GND pins are the other way round, and the PCB colour is not a reliable guide. Override any pin in your own `substitutions:` block.

### Connecting the module with Cat5 cable

If the CC1101 sits away from the board, an ordinary Cat5 patch or network cable has exactly the eight wires needed. The colours are only labels, so use any mapping you like as long as both ends match. This one keeps the signals sensibly paired (T568B colours):

| Pair | Wire | CC1101 signal |
|---|---|---|
| Brown | solid | VCC (3V3) |
| Brown | white/brown | GND |
| Blue | solid | SCK |
| Blue | white/blue | GDO2 (receive) |
| Orange | solid | MOSI |
| Orange | white/orange | MISO |
| Green | solid | CSN |
| Green | white/green | GDO0 (transmit) |

Why this arrangement:

- **Power pair.** VCC and GND share a twisted pair, which keeps the supply loop small. Fit a 10 uF and a 100 nF capacitor across VCC and GND at the CC1101 end.
- **SCK with GDO2.** SCK is the fast, noisy line. GDO0 and GDO2 are slow here, so they tolerate crosstalk, and the SPI bus is mostly idle once the board has started.

Avoid:

- Splitting VCC and GND across different pairs.
- Pairing SCK with MISO or CSN, because a glitch on those corrupts SPI transfers.
- 5 V. The CC1101 is 3.3 V only.

Practical points:

- There is no spare ground wire, so keep the cable short. Up to about 1 to 2 m is fine at the default SPI speed; 5 m or more is not recommended.
- Use screw-terminal breakouts or terminate the cable yourself. Never plug it into a network switch or router, as some ports carry PoE voltage.
- Keep the CC1101 antenna in the open, away from the cable and any metal box.

## Adding the packages

Add this to your ESPHome YAML (it is also in the example YAML, commented out):

```yaml
packages:
  wharp_rf:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-rf.yaml]
    refresh: 1d
```

This needs **ESPHome 2026.5 or newer**. If the board is also used for [IR](using-ir.md), both can be installed together.

## Learning a remote's code

1. Hold the original remote close to the CC1101 and press a button.
2. In Home Assistant, read the **Last RF Code** sensor on the WHARP device. It looks like `rc_switch protocol=1 code=5592405`.
3. Note the **protocol** and **code** for each button you want, such as up, down and stop.

If nothing appears, change `dump:` in `wharp-rf.yaml` to `all` temporarily and read the ESPHome log. It shows signals that no protocol recognises. Put it back afterwards, since it is noisy.

## Sending a code

The device offers a **Wharp Rf Send Rc Switch** action that scripts and covers can call. It takes:

| Field | What to enter |
|---|---|
| `code` | The number after `code=`, in quotes. |
| `protocol` | The number after `protocol=` (1 to 8). |
| `bits` | The code length. Use 24 for the common EV1527 and PT2262 remotes. |
| `repeats` | How many times to send it. 5 is typical. |

For example, a **template cover** in Home Assistant can call it from its open, close and stop actions, using the codes you learned.

## Dooya blinds

For Dooya motors, add the Dooya package as well. **It requires the base RF package, so include both** or the config will not compile.

```yaml
packages:
  wharp_rf:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-rf.yaml]
    refresh: 1d
  wharp_rf_dooya:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-rf-dooya.yaml]
    refresh: 1d
```

This provides the `transmit_dooya` action and the `esphome.dooya_received` event that the community [Dooya RF Covers](https://github.com/dasimon135/ha-dooya) integration expects. Install that integration with HACS (as a custom repository), add each blind to it, and point it at this device. It learns a blind's ID when you press **Up** on the original remote near the CC1101. I am not associated with that project.

## Learnable devices: a projector screen and a window covering

For two ordinary fixed-code devices, add `wharp-rf-covers.yaml` as well. **It requires the base RF package, so include both.**

```yaml
packages:
  wharp_rf:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-rf.yaml]
    refresh: 1d
  wharp_rf_covers:
    url: https://github.com/MrEcosse/WHARP
    ref: main
    files: [packages/wharp-rf-covers.yaml]
    refresh: 1d
```

This gives you two covers in Home Assistant, **Projector Screen** and **Window Covering**, each with Open, Close and an optional Stop. Close means the window covering is covered, or the screen is down. Because they are normal covers, you can use them in any automation or script. To rename them, set `rf_dev1_name` / `rf_dev2_name` (and `rf_dev1_class` / `rf_dev2_class`) in your `substitutions:`.

**Teaching a code**

1. Press **Learn Projector Screen Open** in Home Assistant. **RF Learn Status** says it is listening, for 15 seconds.
2. Hold the original remote near the CC1101 and press its Open button until the status shows the code was stored.
3. Repeat for **Close** and, if the remote has one, **Stop**. Do the same for the second device.

The codes are stored on the board and survive a restart. The **... Code** diagnostic sensors show what is stored for each button. A button that was never learned does nothing (a warning appears in the ESPHome log).

**Settings**

- **RF Learn Bits** (default 24) is the code length used when sending. Most EV1527 / PT2262 remotes are 24 bits. Set it before you learn.
- **RF Send Protocol** (default 0, "as learned"). The same signal can be decoded as more than one protocol, for example 1 and 4. If a learned code does not move the device, try the other numbers.

**Staying in step.** If you press a learned button on the original remote, the cover in Home Assistant follows it. These covers do not know the real position (the remotes give no feedback), so the state is assumed.

**Limits.** Fixed codes of up to 32 bits only. Rolling-code remotes cannot be learned. Learning is shared between both devices, so only one button can be learned at a time.

## Tips

- **Range.** A radio in a metal cabinet will not reach far. If a blind is out of reach, consider a second small ESPHome node with a CC1101 near it.
- **One frequency at a time.** The radio listens on a single frequency. Devices on other frequencies would need a different `rf_frequency`.
- **Repeats.** A blind that sometimes ignores a command usually needs more repeats.

## Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| Config will not compile and mentions `rf_tx`, `rf_rx` or `wharp_cc1101`. | The Dooya package was added without the base RF package. Include both. |
| Last RF Code never changes. | Check the 3.3 V supply, the wiring, and the VCC and GND pins on your module. Make sure the remote's frequency matches `rf_frequency`. |
| Codes are received but nothing happens when sent. | Some ESPHome versions have reported transmit problems with the CC1101. Update ESPHome, and try building from the Home Assistant add-on rather than the command line. |
| A blind responds sometimes. | Increase the repeats, move the antenna, or add a closer node. |
