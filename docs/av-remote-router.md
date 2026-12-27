# WHARP AV Remote Router

*Step 4 of the [installation guide](installation.md) · Next: [Send Key script](software-remote.md)*

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_av_remote_router.yaml)

The Router is the part of WHARP that listens to your remote. Every time you press a key it decides what to do with it:

- **Power** and **activity keys** change the [Activity Selector](activity-input-select.md). The *WHARP - Start Activity* and *WHARP - Off Activity* automations do the real work.
- **Volume and mute** go to your amplifier (or any volume script you choose).
- **Every other key** is passed to the [Device Mapper](device-mappers.md) for the activity that is currently running, which sends it to the right device.

```
Remote  ->  Router  ->  Activity Selector  ->  Start / Off Activity automations
                   \->  Volume device or script
                   \->  Device Mapper (script)  ->  Home Assistant integration  ->  Device
```

You create **one Router automation per remote**. Each one is tied to its own remote through the remote's event entity.

---

## Contents

1. [Before you start](#before-you-start)
2. [Install the blueprint](#install-the-blueprint)
3. [Create the Router automation](#create-the-router-automation)
4. [Section reference](#section-reference)
5. [How a key press is handled](#how-a-key-press-is-handled)
6. [Example: a cinema room](#example-a-cinema-room)
7. [Things worth knowing](#things-worth-knowing)
8. [Troubleshooting](#troubleshooting)

---

## Before you start

- **Home Assistant 2024.10 or later.**
- **A working WHARP receiver** that shows a *Key Pressed* event entity in Home Assistant. See the [initial install](initial-install.md). No remote yet? Leave **Remote** empty, fill in **Software remote name**, and use the [dashboard cards](dashboard-cards.md) in the meantime.
- **The Activity Selector** (a *Dropdown* helper with an **Off** option plus one option per activity). See [Activity Selector](activity-input-select.md).
- **Your activities** set up with *WHARP - Start Activity* (and *WHARP - Off Activity*), so that changing the selector does something.
- **A Device Mapper script for each device** you want to control with the remote. See [Device Mappers](device-mappers.md). This is optional, but without one the Router has nothing to pass most keys to.

---

## Install the blueprint

Press the button at the top of this page and confirm the import in your Home Assistant. To do it by hand:

1. Go to **Settings > Automations & scenes > Blueprints**.
2. Select **Import blueprint** and paste `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_av_remote_router.yaml`.
3. Select **Preview**, then **Import blueprint**.

It appears in **My blueprints** as **WHARP AV Remote Router**.

> The button opens `my.home-assistant.io`, which sends you to *your* Home Assistant instance. The first time, it asks for your instance address.

**Updating:** use **Re-import blueprint** from the three-dot menu in the Blueprints list. Existing automations pick up the new version. Removed inputs are ignored and new inputs use their defaults.

---

## Create the Router automation

1. Go to **Settings > Automations & scenes > Blueprints**.
2. On **WHARP AV Remote Router**, open the menu and select **Create automation**.
3. Fill in the **Remote** and **System and source state** sections first. Then **Power key** and **Volume and mute**. Then add a Device Mapper for each activity.
4. Give the automation a name such as **WHARP Router - Cinema remote**, then select **Save**.

A second remote needs its own copy of the automation, pointing at its own event entity.

---

## Section reference

Everything is optional except the remote and the Activity Selector.

### Remote

| Field | What to enter |
|---|---|
| **Remote** | The remote's *Key Pressed* event entity. Optional if a **Software remote name** is set. Choosing it also tells this automation which physical remote to listen to. |
| **Software remote name** | Optional. Also accept key presses sent by the [WHARP - Send Key](software-remote.md) script with this name, for example `Lounge display`, as if this remote sent them. Use it for dashboard buttons, automations or a touch screen in the room. Leave blank for the physical remote only. |
| **Power / Volume up / Volume down / Mute key name** | The key names the Router treats as those functions. The defaults (`power`, `volume_up`, `volume_down`, `mute`) match WHARP, so you normally leave them alone. |

### Key translations (optional)

Changes one key the remote sends into a different key, before anything else in the Router looks at it. You can set up to eight. Each needs both **Key the remote sends** and **Key to pass on**.

Use it to make a remote's keys match the names your Device Mappers already expect. For example, the G23 Pro's coloured buttons send `f1` to `f4`. Translate them like this and every Device Mapper treats them as the coloured keys:

| Translation | Key the remote sends | Key to pass on |
|---|---|---|
| 1 | `f1` | `red` |
| 2 | `f2` | `green` |
| 3 | `f3` | `yellow` |
| 4 | `f4` | `blue` |

- The translated key is what **everything else** sees: Power, volume, number keys, Activity keys, script keys and the Device Mappers. You can even translate a key into `power`.
- Translations apply to **this remote only**. Another remote's Router has its own set, so each remote can differ.
- A key is translated once. `f1` to `f2` and `f2` to `red` does not turn `f1` into `red`.
- Single letters are case-sensitive, so `a` and `A` are different keys. Other names ignore capitals.
- A slot with only one field filled in does nothing.
- See [WHARP Key Names](key-names.md) for the names you can use.

### System and source state

| Field | What to enter |
|---|---|
| **Activity Source Selector** | Your selector helper (`input_select`, or a `select`). Its state is the name of the activity that is running. |
| **Off state** | The option that means the system is off. Default `Off`. Matched without regard to upper or lower case. |
| **Ignore keys while off** | On by default. While the system is off, every key except Power is ignored, including volume and mute. Number keys and activity keys that you have set up still work. |

### Power key

| Field | What to enter |
|---|---|
| **Activity to start when the system is off** | The selector option that Power starts when the system is off, for example `Watch TV`. Type it exactly as it appears in the selector. |

When the system is **on**, Power sets the selector to the Off state. When it is **off**, Power sets the selector to the activity above. Either way, the Start or Off Activity automation does the actual work. The Router never powers anything itself.

### Volume and mute

| Field | What to enter |
|---|---|
| **Volume routing** | *Punch through* sends volume up, down and mute to one device whatever is running. *Per source* treats them like any other key, so each Device Mapper handles them (or ignores them). |
| **Volume control device** | The `media_player` to use for punch through, usually your amplifier. Mute is toggled. |
| **Volume up / Volume down / Mute script** | Optional. A script to run instead of the volume device, useful if your amplifier needs something other than `media_player.volume_up`. |

If you use punch through and set neither a script nor a device for a key, that key does nothing.

### Select an activity while off (optional)

Lets the number keys choose an activity from standby. For each of **Key 1** to **Key 0**, enter the activity to select. Leave a key blank to leave it unused.

- This only applies while the system is **off**. When it is on, number keys go to the active Device Mapper as normal (channel numbers, for example).
- The keypad's number keys work the same way as the main number keys.
- Type the activity exactly as it appears in the selector, including capital letters.

### Activity keys (optional)

Turns spare keys into one-touch activity buttons that work **at any time**, on or off. You can set up to six. Each needs both the **Key name** and the **Activity**.

- Key names are lower case, as WHARP reports them, for example `browser`, `player` or `f5`. See [WHARP Key Names](key-names.md) for the full list.
- Letter keys, `tab` and the other keys of a remote's keyboard work here too, so a remote whose spare buttons send `a`, `b`, `c` or `tab` can use them as activity buttons. Remember that key names are case-sensitive.
- Not sure what a key is called? Press it, then open the remote's event entity in **Developer tools > States** and read its `event_type` attribute.
- A key listed here is no longer passed to the active Device Mapper.
- Selecting the activity that is already running does nothing.

**Buttons that can only learn IR.** Some remotes have activity-style buttons that send no code of their own until they learn an IR code. With WHARP's [IR key slots](using-ir.md#ir-key-slots-learned-ir-buttons) set up, set a slot's key to `activity_1` (up to `activity_8`), teach that slot to the button, then enter `activity_1` here as the **Key name** with the activity it should start. These key names exist only for this purpose, so they never clash with a real key.

### Keys that run a script (optional)

Hands a key to a script instead of the active device, **at any time**, on or off. You can set up to four. Each needs both the **Key name** and the **Script**.

- The usual use is the `voice` key with the [WHARP Voice Assist](voice-assist.md) script, so you can choose an activity by speaking to a voice device.
- The script is started with the variables `key`, `active_source` and `system_off`.
- A key listed here is **not** passed to the active Device Mapper, so (for example) a TV's own voice assistant doesn't open as well. Leave a key out if you want the device to receive it.
- These keys are checked straight after Power, so they work while the system is off.

### Device Mappers

This is the main section. There are **10 slots**, each a pair:

| Field | What to enter |
|---|---|
| **Source** | The activity name, exactly as it appears in the selector, for example `Watch Fire TV`. |
| **Device Mapper** | The script created from a [Device Mapper blueprint](device-mappers.md) for the device used in that activity. |

While that activity is selected, every key the Router doesn't handle itself is sent to that script as `key`. Two activities can share a script.

### Source routing (optional)

A fallback for activities that have no Device Mapper. It is a YAML table that maps each key to a single action, so it suits a simple device or one that isn't covered by a Device Mapper. An activity listed in the Device Mappers section never reaches this table.

| Field | What it does |
|---|---|
| **Notify on missing route** | On by default. If a key has no Device Mapper and no table entry, a notification names the key and the activity. The same notification is updated each time, so they don't pile up. Turn it off once everything is working. |
| **Routing table** | One entry per activity, named exactly as in the selector. |

Each entry can contain:

| Item | Meaning |
|---|---|
| `action` | The action to call, for example `remote.send_command`. |
| `entity_id` | The device to send to. |
| `command_field` | The name of the data field that carries the command. Default `command`. |
| `data` | Extra data added to every call. |
| `commands` | WHARP key name to command. A plain value is sent in `command_field`. A mapping can override `action`, `entity_id` and `data` for that key only. |
| `passthrough_keys` | Set to `true` to send every letter and digit key straight through, without listing all 36. Entries in `commands` still win. |
| `passthrough_case` | `upper` or `lower`. Only affects passthrough keys. |

```yaml
Watch Apple TV:
  action: remote.send_command
  entity_id: remote.apple_tv
  commands:
    up: up
    down: down
    ok: select
    back: menu
    home: home
    play_pause: play_pause
Listen to Kodi:
  entity_id: media_player.kodi
  commands:
    play_pause:
      action: media_player.media_play_pause
    next:
      action: media_player.media_next_track
```

---

## How a key press is handled

For each press, the Router goes through these steps and stops at the first one that applies.

1. **Which remote.** A key sent by the [Send Key](software-remote.md) script is only taken if it names this Router's **Software remote name**. From here on it is handled exactly like a key from the remote.
2. **Reconnect check.** If the remote has only just come back online (after a reboot or Wi-Fi drop), Home Assistant replays its last key. That is ignored.
3. **Key translations.** If the key matches a translation, it is replaced by the key you chose. Every step below sees the translated key.
4. **Power.** Changes the Activity Source Selector: to the Off state if the system is on, to your chosen activity if it is off.
5. **Keys that run a script.** Starts the chosen script, for example Voice Assist.
6. **Activity keys, and number keys while off.** Changes the selector to the chosen activity.
7. **Ignore while off.** If the system is off and *Ignore keys while off* is on, the key is dropped.
8. **Volume and mute** (punch through only). Sent to the volume script or volume device.
9. **Everything else.** Sent to the active activity's Device Mapper. If there isn't one, the Routing table is tried. If that has no entry either, the miss is logged and (if enabled) a notification is raised.

The automation runs in **queued** mode, up to 10 presses at a time. Any beyond that are silently dropped.

---

## Example: a cinema room

| Section | Setting |
|---|---|
| Remote | The WHARP *Key Pressed* event entity |
| System and source state | Selector: *Cinema Source Selected*. Off state: `Off`. Ignore keys while off: on |
| Power key | Activity to start: `Watch TV` |
| Volume and mute | Punch through, volume control device: the AV receiver |
| Key translations | `f1`: `red`, `f2`: `green`, `f3`: `yellow`, `f4`: `blue` (for a remote whose coloured buttons send F1 to F4) |
| Select an activity while off | Key 1: `Watch TV`. Key 2: `Watch Fire TV`. Key 3: `Watch Bluray` |
| Activity keys | `browser`: `Watch Fire TV`. `player`: `Watch Bluray` |
| Device Mappers | Source 1: `Watch TV`, mapper: the LG TV script. Source 2: `Watch Fire TV`, mapper: the Fire TV script. Source 3: `Watch Bluray`, mapper: the disc player script |

Press Power from standby and *Watch TV* starts. Press 2 and *Watch Fire TV* starts instead. Once it is running, the arrow keys, OK, Back and Home go to the Fire TV and the volume keys go to the receiver. Press Power again and the system turns off.

---

## Things worth knowing

- **Names must match.** Activity names in the Router are compared exactly with the selector's options. The Off state is the one exception and ignores case.
- **The Router never turns anything on.** If pressing Power changes the selector but nothing happens, the problem is in the *WHARP - Start Activity* automation for that option.
- **Keys reach the new device early.** The selector changes as soon as an activity is chosen, so keys are routed to the new activity's Device Mapper while its equipment is still starting up.
- **One Router per remote.** Each copy is tied to its own event entity, and optionally to a software remote name for [key presses from software](software-remote.md).
- **Key names come from the receiver.** The full list is on the [WHARP Key Names](key-names.md) page. Which ones your remote sends depends on the remote.

---

## Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| Nothing happens on any key. | Check the **Remote** field points at the right event entity. Press a key and confirm the entity's state changes in **Developer tools > States**. Then check the automation's trace. |
| Power changes the selector but the system doesn't start. | The *Start Activity* automation for that option is missing, or its trigger isn't set to that option. |
| Power does nothing. | The selector may be `unavailable` or `unknown`, or *Activity to start when the system is off* is empty. |
| Power says the option isn't valid. | The activity name doesn't match an option in the selector exactly. Check capital letters and spaces. |
| Volume keys do nothing. | With punch through, set a volume device or script. If the system is off and *Ignore keys while off* is on, volume is ignored too. |
| Keys do nothing, and a "no route for key" notification appears. | The active activity has no Device Mapper and no table entry. Add a Device Mapper for it, matching the name exactly. |
| A key works for one activity but not another. | Each activity needs its own Device Mapper slot. Check the **Source** name for the one that doesn't work. |
| A key that should go to the device does something else. | It is probably listed under *Activity keys* or *Select an activity while off*. Remove it there. |
| A learned-IR activity button does nothing. | Check the WHARP log shows `IR ... slot N` when you press it. If it says no key is assigned, set the slot's key on the WHARP device page. If the key is `activity_N`, check it is entered under *Activity keys* with an activity. |
| A translated key does nothing, or does the original thing. | Check both fields of the slot are filled in and the names match what WHARP reports. A key is translated once only, so chains such as `f1` to `f2` to `red` don't work. Single letters are case-sensitive. |
| Keys arrive late or are skipped. | Presses are queued, up to 10. A slow device integration will lag behind quick presses. |
| A key sent with the Send Key script does nothing. | The Router's **Software remote name** is empty or spelt differently. See [Send Key](software-remote.md#troubleshooting). |
| A key fires once when Home Assistant restarts. | Expected. The Router ignores it. |
