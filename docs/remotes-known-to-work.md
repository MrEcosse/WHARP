## Remotes Known to Work


| Remote | Derscription |
|---|---|
| ![Remote 01](../assets/air-remote-01.png)  | **Model Number Unknown**<br>This remote has Bluetooth and IR learning capapbilities, but we use it in 'out of the box' mode with its dongle. Do a web image search to find on your favoured shopping site. Pros: Feels nice in the hand and DPad easy to use. Enough keys for simple setups.  Cons: Slightly odd volume control arrangement not immediately obvious. No spare keys for activity switching.|
|![Remote 02](../assets/air-remote-02.png) | **MRSVI MX3**<br>This remote has a full keyboard on the rear which can be used with media players to help search.  This requires that the Home Assistant integration for the device supports text entry.  Pros: Has a keyboard if useful for your set up. Has some spare keys for activity selection. Cons: Feels a bit cheap, DPad not recessed. Coloured buttons are IR only. |
|![Remote 03](../assets/G20S-PRO.png) | **G20S PRO**<br>The non-Bluetooth version as we only use the communication via the dongle. Pros: Good allround remote, easy in the hand and good DPad.  Page keys are used for Channel changing and are opposite to what you might expect.|

If you are are evaluating another remote for use with WHARP it is possible that it will be supported if not you may need to Buy Me a Coffee so I can get one in to test myself!


<a href="https://buymeacoffee.com/mrecosse" target="_blank">
  <img src="../assets/bmc-button.png" alt="Buy Me a Coffee">
</a>

If you have a remote with a key that is not recognised by WHARP create an Issue giving as much details as possible about the remote and the key that is not recognised.

## Mouse or Gyro Button
I have not found a remote yet that sends a message when this button is pressed.  They do however change the mode of the remote. WHARP detects this and does not send the gyroscope messages to Home Assistant.  It does set a flag to show gyro mode is active.

I would not advise programming from this flag as it may not be reliable.  Some remotes will turn off Gyro or Mouse mode if the remote does not move for a period of time.

## How to use remotes with IR learning buttons

Some of these remotes have buttons that do not send RF signals to the dongle and a reserved for transmitting learnt IR commands.

The MRSVI MX3 has four coloured buttons that work in this way.  You have two choices on how to use such buttons with WHARP.

The simplest method is to restrict these to controlling a single device.  In the instance of coloured buttons these may only be relevant for your TV.  If so follow the instructions that come with the remote in order to learn the specific codes to each button.

If you want to use these for multiple devices or for a device that is not in line of sight then you will need to add an IR receiver in line of sight of the remote.  See the section on [using IR](/docs/using-ir.md) for more details on this.  It is advisable in this instance to teach the remote IR codes that are not used by any of your equipment natively. That way you won't accidentally mis-control any of your equipment.  
