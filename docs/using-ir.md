# Using IR

The most reliable device control is over IP control and fortunately many devices are supported by home assistant.  But there are still many devices that require IR control from Disc Players through to Air Conditioning units.

Home Assistant has recently updated how IR is integrated and WHARP supports this latest methodology.

When adding IR to your WHARP hub you need to consider if the IR signals need to travel long distances.  If your hub is close to the device(s) to be controlled by IR you should be able to use devices like this:

![TX-RX](../assets/ir-rx-tx.png) 

The receiver board is only required if you need to learn IR codes (so you might disconnect it once you have learnt all the codes you need)

If you need the signals to travel longer distances then a device like this will work for you. 

![IR Blaster](../assets/ir-blaster-board.png)

This is capable of blasting IR signals longer distances over 360 degrees.

To use these devices you need to connect the GND and VCC to a spare 5v and Ground Pin on the S3 board.  Connect the REC or OUT pin to GPIO5 on the S3 board, and the SND or DAT pin to GPIO4 on the S3 board.

Once compiled and uploaded you will see the Receiver and Transmitter in Home Assistant.

![IR in Home Assistant](../assets/IR-in-HA.png)

The IR Test Blip sends a IR signal to the transmitter board that you should be able to see with your camera phone.

IR suport in Home Assistant is a bit odd (in my opinion) requiring devices to be baked into Home Asssistant itself and is currently rather limited.

But don't pull your hair out - use HAIR instead!  https://github.com/DAB-LABS/HAIR

This is a great way of learning your existing remotes and then using them within Home Assistant and of course WHARP.  Go and check out the repository. Note I am not in any way associated with this project - but I do use it!

Of course if you put your boards into a case you need to make sure the IR blasters and Receivers can see the outside world!

