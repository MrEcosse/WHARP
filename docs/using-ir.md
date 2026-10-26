# Using IR

The most reliable device control is over IP control and fortunately many devices are supported by Home Assistant.  But there are still many devices that require IR control from Disc Players through to Air Conditioning units.

You can use any standalone IR transmitter hardware that is compatible with Home Assistant.  You can also add IR boards to the same ESP32 that runs WHARP if that's more convenient.

Home Assistant has recently updated how IR is integrated and WHARP supports this latest methodology.

If adding IR to your WHARP hub you need to consider if the IR signals need to travel across the room or if the emitter will be placed close to the device.  

If your hub is close to the device(s) to be controlled by IR you should be able to use da device like the below which is not amplified:

![TX-RX](../assets/ir-rx-tx.png) 

The receiver board is only required if you need to learn IR codes (so you might disconnect it once you have learnt all the codes you need) or if you use the [IR key slots](#ir-key-slots-learned-ir-buttons) below, in which case it needs to stay connected.

If you need the signals to travel longer distances then a device like this will work better as it is amplified. 

![IR Blaster](../assets/ir-blaster-board.png)

This is capable of blasting IR signals over longer distances and through 360 degrees.

To use these devices you need to connect the GND and VCC to a the 5V and Ground Pin on the S3 board.  If you power the board over USB, the 5V pin has no power until you bridge the board's IN-OUT pads - see [Powering the board](initial-install.md#powering-the-board).  Depending on the board(s) you use Connect the REC or OUT pin from the Receiver to GPIO5 on the ESP32-S3 board, and the SND or DAT pin from the Transmitter to GPIO4 on the S3 board. You can use Dupont wires for this to avoid soldering.

If you haven't done so already, uncomment the code that enables these to be used in the ESPHome Builder YAML. Then once compiled and uploaded you will see the Receiver and Transmitter in Home Assistant.

![IR in Home Assistant](../assets/IR-in-HA.png)

The IR Test Blip sends a IR signal to the transmitter board that you should be able to see with your camera phone.

Of course if you put your boards into a case you need to make sure the IR blasters and Receivers can see the outside world!

## IR key slots (learned-IR buttons)

Some remotes have buttons that only send IR codes they have learned. They have no code of their own, so the WHARP dongle never sees them. With both the transmitter and receiver connected, WHARP can give those buttons a code to learn and turn them back into normal WHARP keys. No extra automations are needed.  **This REQUIRES that the IR receiver board is connected to the same ESP32 running WHARP.**

> **All three IR packages are required.** `wharp_ir_keys` only works alongside **both** `wharp_ir_transmitter` and `wharp_ir_receiver`: it sends its teach codes through the transmitter and listens for them on the receiver. If either is missing, ESPHome stops with a config error (about a missing `ir_tx` or `ir_rx`) and nothing compiles. If you don't need learned-IR buttons, leave `wharp_ir_keys` out; the two hardware packages work fine on their own.

Add the `wharp_ir_keys` package to your ESPHome YAML (it is in the example YAML, commented out, under the two IR packages) and upload. In the WHARP device's **Configuration** section in Home Assistant you will then see:

- **IR Slot 1 to 12 Key** - the WHARP key each slot fires, for example `guide`, `red` or `f1`.
- **IR Slot 1 to 12 Teach** - sends that slot's code for the remote to learn.
- **IR Code Set** - which of five WHARP code sets to use (see below).

To set up a button:

1. Choose the slot's **Key**.
2. Put your remote into learn mode for that button and point it at the WHARP transmitter.
3. Press the slot's **Teach** button. WHARP sends the code about ten times over five seconds.

From then on, pressing the button fires the chosen key on the *Key Pressed* event, exactly as if the dongle had sent it, so the Router and your Device Mappers handle it as normal. You can change a slot's key later without re-teaching the remote.

**Activity buttons.** For a button that should start an activity, set the slot's key to `activity_1` (up to `activity_8`), then add `activity_1` and the activity to the Router's [Activity keys](av-remote-router.md#activity-keys-optional).

**Code sets.** There are two kinds:

- **Extended 1 and 2** (recommended) use *extended* NEC codes, with an address that ordinary devices don't use, so they are very unlikely to clash with your equipment. Use these if your remote can learn them.
- **Basic 1, 2 and 3** use *standard* NEC codes. Every learning remote should be able to learn these, but some remotes can't learn extended codes, so the Basic sets are there for them. There is a small chance that one of your devices uses the same code, so only use them if the Extended sets won't learn.

If one of your devices ever reacts to a Teach, switch **IR Code Set** to another set and teach the buttons again. Codes on any other set, including the ones WHARP sends to your own equipment, are ignored.

**Where the receiver goes.** The dongle is radio, so it works from inside a cabinet, but IR needs to see the remote. If your hub is hidden away, put the receiver on an extension lead somewhere the remote is usually pointed.

Holding a learned button down fires it once. It doesn't repeat like the dongle's volume keys.

### Creating your own IR Integrations

IR suport in Home Assistant is a bit odd (in my opinion) requiring devices to be baked into Home Asssistant core itself. This means native device support is currently quite limited.

We have created device mapper blueprints for the official Home Assistant Samsung and LG IR integrations.  But see the notes on these regarding limitations.

If you need to create IR driver for other equipment, don't pull your hair out - use HAIR instead! 

![Hair Logo](../assets/HAIR-readme-hero.png)

https://github.com/DAB-LABS/HAIR

This is a great way of learning your existing remotes and then using them within Home Assistant and of course WHARP.  Go and check out the repository. **Note I am not in any way associated with this project - but I do use it!**

## Alternative IR Transmitter and Receiver

If wiring the IR hardware to your ESP32 WHARP board is inconvenient (because your equipment is in another room or central rack) you can use any piece of hardware compatible with the Home Assistant.

See [this guide](wharp_ir_transceiver.md) for a low cost stand alone IR transceiver.



