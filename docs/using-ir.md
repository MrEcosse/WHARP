# Using IR

The most reliable device control is over IP control and fortunately many devices are supported by Home Assistant.  But there are still many devices that require IR control from Disc Players through to Air Conditioning units.

Home Assistant has recently updated how IR is integrated and WHARP supports this latest methodology.

If adding IR to your WHARP hub you need to consider if the IR signals need to travel across the room or if the emitter will be placed close to the device.  

If your hub is close to the device(s) to be controlled by IR you should be able to use da device like the below which is not amplified:

![TX-RX](../assets/ir-rx-tx.png) 

The receiver board is only required if you need to learn IR codes (so you might disconnect it once you have learnt all the codes you need)

If you need the signals to travel longer distances then a device like this will work better as it is amplified. 

![IR Blaster](../assets/ir-blaster-board.png)

This is capable of blasting IR signals over longer distances and through 360 degrees.

To use these devices you need to connect the GND and VCC to a the 5V and Ground Pin on the S3 board.  Depending on the board(s) you use Connect the REC or OUT pin from the Receiver to GPIO5 on the ESP32-S3 board, and the SND or DAT pin from the Transmitter to GPIO4 on the S3 board. You can use Dupont wires for this to avoid soldering.

If you haven't done so already, uncomment the code that enables these to be used in the ESPHome Builder YAML. Then once compiled and uploaded you will see the Receiver and Transmitter in Home Assistant.

![IR in Home Assistant](../assets/IR-in-HA.png)

The IR Test Blip sends a IR signal to the transmitter board that you should be able to see with your camera phone.

Of course if you put your boards into a case you need to make sure the IR blasters and Receivers can see the outside world!

### Creating your own IR Integrations

IR suport in Home Assistant is a bit odd (in my opinion) requiring devices to be baked into Home Asssistant core itself. This means native device support is currently quite limited.

We have created device mapper blueprints for the official Home Assistant Samsung and LG IR integrations.  But see the notes on these regarding limitations.

My advice is don't pull your hair out - use HAIR instead! 

![Hair Logo](../assets/HAIR-readme-hero.png)

https://github.com/DAB-LABS/HAIR

This is a great way of learning your existing remotes and then using them within Home Assistant and of course WHARP.  Go and check out the repository. <b>Note I am not in any way associated with this project - but I do use it!</b>

## Alternative IR Transmitter and Receiver

If wiring the IR hardware to your ESP32 WHARP board is inconvenient you can use any piece of hardware compatible with the Home Assistant.

Code for a standalone ESPHome device is <i>coming soon</i>.



