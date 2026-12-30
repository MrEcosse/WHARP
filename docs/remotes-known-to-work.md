## Remotes Known to Work


| Remote | Details |
|---|---|
| ![Remote 01](../assets/air-remote-01.png) | <b>Model number unknown</b><br>This remote has Bluetooth and IR learning capabilities, but we use it in 'out of the box' mode with its dongle. Do a web image search to find it on your favoured shopping site.<br><br><b>Pros</b><ul><li>Feels nice in the hand</li><li>D-pad is easy to use</li><li>Enough keys for simple setups</li></ul><b>Cons</b><ul><li>Slightly odd volume control arrangement that is not immediately obvious</li><li>No spare keys for activity switching</li></ul> |
| ![Remote 02](../assets/air-remote-02.png) | <b>MRSVI MX3</b><br>This remote has a full keyboard on the rear which can be used with media players to help search. This requires that the Home Assistant integration for the device supports text entry.<br><br><b>Pros</b><ul><li>Has a keyboard, if useful for your setup</li><li>Has some spare keys for activity selection</li></ul><b>Cons</b><ul><li>Feels a bit cheap</li><li>D-pad is not recessed</li><li>Coloured buttons are IR only</li></ul> |
| ![Remote 03](../assets/G20S-PRO.png) | <b>G20S PRO</b><br>The non-Bluetooth version, as we only use communication via the dongle.<br><br><b>Pros</b><ul><li>Good all-round remote</li><li>Easy in the hand</li><li>Good D-pad</li></ul><b>Cons</b><ul><li>Page keys are used for channel changing and are the opposite way round to what you might expect</li></ul> |
| ![Remote 03](../assets/g23-pro.png) | <b>G23 Pro</b><br>Nice quality remote, a little more expensive than the others at around $18. The coloured buttons send F1 to F4, so they need no IR learning. Use the Router's [Key translations](/docs/av-remote-router.md#key-translations-optional) to turn them into `red`, `green`, `yellow` and `blue`.<br><br><b>Pros</b><ul><li>Coloured buttons work over the dongle (<code>f1</code> to <code>f4</code>)</li><li>Spare buttons send letters and <code>tab</code>, which suit [Activity keys](/docs/av-remote-router.md#activity-keys-optional)</li><li>Esc and Backspace keys alongside Home and Back</li></ul><b>Cons</b><ul><li>The middle mouse button is reported as <code>mouse_middle</code> and has no standard meaning but can be mapped as required.</li><li>Spare key icons are not the most obvious for linking to activities.</li></ul> |

If you are evaluating another remote for use with WHARP, it is possible that it will be supported. If not, you may need to Buy Me a Coffee so I can get one in to test myself!


<a href="https://buymeacoffee.com/mrecosse" target="_blank">
  <img src="../assets/bmc-button.png" alt="Buy Me a Coffee">
</a>

If you have a remote with a key that is not recognised by WHARP, or a remote that works and isn't listed here, [open an issue with the remote form](https://github.com/MrEcosse/WHARP/issues/new?template=remote.yml). It asks for the details needed to add the key.

## Mouse or Gyro Button
I have not found a remote yet that sends a message when this button is pressed.  They do however change the mode of the remote. WHARP detects this and does not send the gyroscope messages to Home Assistant.  It does set a flag to show gyro mode is active.

I would not advise programming from this flag as it may not be reliable.  Some remotes will turn off Gyro or Mouse mode if the remote does not move for a period of time.

## How to use remotes with IR learning buttons

Some of these remotes have buttons that do not send RF signals to the dongle and are reserved for transmitting learned IR commands.

The MRSVI MX3 has four coloured buttons that work in this way.  You have two choices on how to use such buttons with WHARP.

The simplest method is to restrict these to controlling a single device.  In the case of coloured buttons, these may only be relevant for your TV.  If so follow the instructions that come with the remote in order to learn the specific codes to each button.

If you want to use these for multiple devices or for a device that is not in line of sight then you will need to add an IR receiver in line of sight of the remote.  See the section on [using IR](/docs/using-ir.md) for more details on this.  It is advisable in this instance to teach the remote IR codes that are not used by any of your equipment natively. That way you won't accidentally mis-control any of your equipment.  
