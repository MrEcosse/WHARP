# WHARP Key Names

Every key press WHARP receives is turned into a **key name**, such as `up`, `ok` or `volume_up`. The key name is what Home Assistant sees on the remote's *Key Pressed* event, and it is what you type wherever a WHARP Blueprint asks for a key name: the [Router](av-remote-router.md)'s Power, Volume and Activity keys, and the custom key map in each [Device Mapper](device-mappers.md).

This page lists every key name WHARP can send. Which ones *your* remote sends depends on its buttons.

---

## Contents

1. [Finding out what a key sends](#finding-out-what-a-key-sends)
2. [Navigation](#navigation)
3. [Playback, volume and channels](#playback-volume-and-channels)
4. [Power, colour and shortcut keys](#power-colour-and-shortcut-keys)
5. [Activity keys](#activity-keys)
6. [Numbers](#numbers)
7. [Letters](#letters)
8. [Symbols and punctuation](#symbols-and-punctuation)
9. [Other keyboard keys](#other-keyboard-keys)
10. [Unknown keys](#unknown-keys)

---

## Finding out what a key sends

Press the key, then look at either:

- the WHARP device's **Last Key Pressed** sensor, or
- the remote's *Key Pressed* event entity in **Developer tools > States**. The key name is its `event_type` attribute.

Key names are **case-sensitive**. Almost all are lower case. The only upper-case names are the capital letters `A` to `Z`.

---

## Navigation

| Key name | Button |
|---|---|
| `up` `down` `left` `right` | D-pad arrows |
| `ok` | Centre / OK / Select. The keyboard Enter key also reports as `ok`, and so does a left click in gyro (air mouse) mode. |
| `back` | Back. A right click in gyro mode also reports as `back`. |
| `home` | Home |
| `menu` | Menu, or the keyboard's context-menu key |
| `escape` | Exit / Menu Escape on remotes that have it |

## Playback, volume and channels

| Key name | Button |
|---|---|
| `play` `pause` `play_pause` `stop` | Playback |
| `fast_forward` `rewind` | Skip forward and back within a programme |
| `next` `previous` | Next and previous track or chapter |
| `record` `eject` | Record, Eject |
| `volume_up` `volume_down` `mute` | Volume. Holding volume up or down repeats, speeding up the longer it is held. |
| `channel_up` `channel_down` | Channel / Page up and down |
| `trk_plus` `trk_minus` | The scroll wheel or scroll buttons on some air-mouse remotes |
| `mouse_middle` | The middle mouse button on remotes that have one, in gyro (air mouse) mode. Left and right clicks report as `ok` and `back`. |

## Power, colour and shortcut keys

| Key name | Button |
|---|---|
| `power` | Power |
| `red` `green` `yellow` `blue` | Coloured buttons |
| `guide` `captions` `search` `voice` | Guide, Subtitles, Search, and the microphone button |
| `browser` `mail` `calculator` `files` `player` `forward` | Shortcut buttons. Some remotes label these with an Internet, Mail or Media icon. |
| `zoom_in` `zoom_out` | Magnify plus and minus |

These shortcut keys are good candidates for the Router's [Activity keys](av-remote-router.md#activity-keys-optional).

## Activity keys

| Key name | Button |
|---|---|
| `activity_1` to `activity_8` | No remote sends these by itself. They are for buttons that can only learn IR codes: assign one to an [IR key slot](using-ir.md#ir-key-slots-learned-ir-buttons), then pair it with an activity in the Router's [Activity keys](av-remote-router.md#activity-keys-optional). |

## Numbers

| Key name | Button |
|---|---|
| `0` to `9` | Number keys, on a number pad or a keyboard's top row |
| `keypad_0` to `keypad_9` | A separate numeric keypad, if the remote has one |
| `keypad_enter` `keypad_dot` | Keypad Enter and decimal point |
| `keypad_add` `keypad_subtract` `keypad_multiply` `keypad_divide` | Keypad + − × ÷ |

The Router's *Select an activity while off* treats `keypad_0` to `keypad_9` the same as `0` to `9`.

## Letters

| Key name | Button |
|---|---|
| `a` to `z` | Letter keys on a remote with a keyboard |
| `A` to `Z` | The same keys with Shift held, or with Caps Lock on. Shift while Caps Lock is on gives lower case again, as on a normal keyboard. |
| `caps_lock` | Caps Lock. WHARP keeps track of it, so the letters that follow come through in the right case. |

The correct case matters when typing a password into a TV's on-screen keyboard through a Device Mapper.

## Symbols and punctuation

The keyboard remotes tested so far are US layout, so these follow the symbols printed on a US keyboard. A UK keyboard has some symbols in different places.

| Key name | Symbol | | Key name | Symbol |
|---|---|---|---|---|
| `minus` | - | | `underscore` | _ |
| `equals` | = | | `plus` | + |
| `left_bracket` | [ | | `left_brace` | { |
| `right_bracket` | ] | | `right_brace` | } |
| `backslash` | \ | | `pipe` | \| |
| `semicolon` | ; | | `colon` | : |
| `apostrophe` | ' | | `quote` | " |
| `grave` | ` | | `tilde` | ~ |
| `comma` | , | | `left_angle` | < |
| `period` | . | | `right_angle` | > |
| `slash` | / | | `question` | ? |
| `exclamation` | ! | | `at` | @ |
| `hash` | # | | `dollar` | $ |
| `percent` | % | | `caret` | ^ |
| `ampersand` | & | | `asterisk` | * |
| `left_paren` | ( | | `right_paren` | ) |

The right-hand column is the same key with Shift held. Many remotes reach these symbols with an ALT or Fn key. If a key on your remote isn't recognised, please open an issue, as described in [remotes known to work](remotes-known-to-work.md).

`non_us_hash` and `non_us_tilde` come from the extra key beside Enter on European (ISO) keyboards.

## Other keyboard keys

| Key name | Button |
|---|---|
| `space` `backspace` `tab` `esc` | Space, Backspace, Tab, Escape on a keyboard |
| `delete` `insert` | Delete, Insert |
| `page_up` `page_down` | Page Up, Page Down |
| `page_home` `page_end` | The keyboard's Home and End keys. These are separate from the remote's `home` button. |
| `f1` to `f12` | Function keys |
| `enter` | Reserved. The Enter key reports as `ok`, so remotes behave the same in every mode. |

## Unknown keys

A key WHARP doesn't recognise fires `unknown`. The **Last Key Hex** sensor shows its raw code. If one of your remote's buttons comes through as `unknown`, please raise an issue with that code and a description of the button so it can be added.
