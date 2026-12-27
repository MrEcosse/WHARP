# WHARP - Send Key (software remote)

*Step 5 of the [installation guide](installation.md) · Next: [Dashboard cards](dashboard-cards.md)*

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_send_key.yaml)

Press WHARP keys from software, as if they came from the remote: a dashboard button, an automation, a voice command, or a touch screen in the room.

```
Dashboard / automation / touch screen  ->  WHARP - Send Key  ->  wharp_key event
                                                                 ->  Router (with a matching Software remote name)
                                                                 ->  same handling as a real key press
```

The Router treats the key exactly like a press on its own remote. Key translations, Power, activity keys, volume and the Device Mappers all apply, so nothing else needs to know where the key came from.

---

## Contents

1. [Before you start](#before-you-start)
2. [Set it up](#set-it-up)
3. [Pressing a key](#pressing-a-key)
4. [Ready-made software remotes](#ready-made-software-remotes)
5. [Examples](#examples)
6. [Tessera wall panels](#tessera-wall-panels)
7. [MASS displays](#mass-displays)
8. [Things worth knowing](#things-worth-knowing)
9. [Troubleshooting](#troubleshooting)

---

## Before you start

- **A Router for the room.** See the [Router](av-remote-router.md) page. It does not need a physical remote.
- **Home Assistant 2024.10 or later**, the same as the Router.

You do not need a physical remote for the room. Leave the Router's **Remote** field empty and fill in its **Software remote name**. When a remote arrives, choose it in the Router and both work side by side.

---

## Set it up

1. **Import the blueprint** with the button at the top of this page, or from **Settings > Automations & scenes > Blueprints > Import blueprint** using `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_send_key.yaml`.
2. **Create a script for each room.** On the blueprint, open the menu and select **Create script**. Set **Default remote name** to the name you will give the room's Router in step 3, for example `Lounge display`, and save the script with a short name, for example **WHARP Lounge** (`script.wharp_lounge`). Do the same for each room with a WHARP Router. Every key sent through that script then goes to that room's Router, whether it comes from a touch panel, a dashboard or an automation.
3. **Name the Router's software remote.** Open the Router automation for the room. In the **Remote** section, set **Software remote name**, for example `Lounge display`. Save.
4. **Try it.** In **Developer tools > Actions**, run:

   ```yaml
   action: script.wharp_lounge
   data:
     key: volume_up
   ```

   The script sends the key to its default remote, `Lounge display`, and the volume should go up exactly as if you had pressed the key on the remote. The Router's trace shows the run, with the trigger `software`.

---

## Pressing a key

Call the room's script with the key to press:

| Field | What it is |
|---|---|
| `key` | The [WHARP key name](key-names.md) to press, for example `ok`, `up`, `volume_up` or `play_pause`. Required. |
| `remote` | Normally left out, because the room's script already knows its Router. Only needed for a script with no **Default remote name**. |

The remote name is matched without regard to upper and lower case, and spaces at either end are ignored. If either field ends up empty, nothing is sent and a warning is written to the Home Assistant log.

Each Router only accepts software keys sent with its own name, so a key from the cinema's script never reaches the lounge's Router. Two Routers can share a name if you want one button to reach both.

The script fires a Home Assistant event called `wharp_key` with `remote` and `key` in its data. Anything that can fire an event can press a key the same way, but the script is the easier route: running a script does not need an administrator account, while firing events from outside Home Assistant does.

---

## Ready-made software remotes

You do not have to build your own. These all press keys through the room's Send Key script and use its Activity Selector, so you can have any mix of them in a room, and they stay in step.

| Software remote | Runs on | How to set it up |
|---|---|---|
| [WHARP dashboard cards](dashboard-cards.md) | Any Home Assistant dashboard | [Dashboard cards](dashboard-cards.md#set-it-up) |
| [AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) | Touch screens running Tessera | [Tessera wall panels](#tessera-wall-panels) |
| [MASS Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md) | A MASS display | [MASS displays](#mass-displays) |

---

## Examples

### A dashboard button

```yaml
type: button
name: Pause
icon: mdi:play-pause
tap_action:
  action: perform-action
  perform_action: script.wharp_lounge
  data:
    key: play_pause
```

### From an automation

For a key in another room, use that room's script. This mutes the cinema:

```yaml
actions:
  - action: script.wharp_cinema
    data:
      key: mute
```

### Choosing an activity

The Router's **Activity keys** work for software keys too. If `activity_1` starts *Watch Fire TV* on the remote, sending `activity_1` does the same. You can also set the Activity Source Selector directly. Both end in the same place.

---

## Tessera wall panels

[Tessera](https://tessera-maxgramser.on-forge.com/) screens with the [AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) plugin make a good WHARP panel for the wall. Every key sends a WHARP key, so the panel never needs to know which devices are in the room: change a TV and only its Device Mapper changes.

![A Tessera panel with the AV controls alongside heating, curtains and lighting scenes](../assets/tessera-av-panel.jpg)

### Set up

1. Create a Send Key script for the room with its **Default remote name** filled in, for example `Lounge display`. A panel needs this default (see [why](#why-the-panel-needs-a-default-remote)). With more than one panel room, make one script per room and give each a short name, such as `script.wharp_lounge`. A key's text is limited to 64 characters, so short names leave room.
2. Make sure the screen may perform Home Assistant actions. Tessera turns this on for a screen it added; for one added by hand, tick **Allow the device to perform Home Assistant actions** in the ESPHome integration's options for that device.
3. Place the tiles and type the keys below. Each key's text is the room's script, then `key=` and a [WHARP key name](key-names.md).

The examples use `script.wharp_lounge`, the lounge's Send Key script. Use your room's script instead.

### Why the panel needs a default remote

A Tessera key can send only **one** field with its action, and that field is the `key`. There is no room in the same key for the `remote` too, so a panel relies on the script's **Default remote name** to say which Router the keys are for.

That is why you make one Send Key script per room, each with its own default. For example, for a cinema whose Router's **Software remote name** is `Cinema Remote`:

1. Create a script from the Send Key blueprint, set **Default remote name** to `Cinema Remote`, and save it as `script.wharp_cinema`.
2. Give the cinema panel's keys that script: `script.wharp_cinema key=play_pause`, `script.wharp_cinema key=up` and so on.

A panel in the lounge uses its own script (say `script.wharp_lounge`, with **Default remote name** `Lounge display`), so the two rooms never get each other's keys. Each script is just a few settings, so a script per room costs nothing.

Dashboards and automations use the same room scripts, so every way of pressing a key in the cinema goes through `script.wharp_cinema`.

### Transport controls

| Key | Key text |
|---|---|
| Skip back | `script.wharp_lounge key=previous` |
| Stop | `script.wharp_lounge key=stop` |
| Play | `script.wharp_lounge key=play` |
| Pause | `script.wharp_lounge key=pause` |
| Play/pause | `script.wharp_lounge key=play_pause` |
| Skip forward | `script.wharp_lounge key=next` |
| Eject | `script.wharp_lounge key=eject` |

### D-pad

| Key | Key text |
|---|---|
| Up / Down / Left / Right | `script.wharp_lounge key=up` (and `down`, `left`, `right`) |
| OK | `script.wharp_lounge key=ok` |
| Back | `script.wharp_lounge key=back` |
| Home | `script.wharp_lounge key=home` |
| Menu | `script.wharp_lounge key=menu` |
| Guide | `script.wharp_lounge key=guide` |

### Volume and channel controls

| Key | Key text |
|---|---|
| Quieter | `script.wharp_lounge key=volume_down` |
| Mute | `script.wharp_lounge key=mute` |
| Louder | `script.wharp_lounge key=volume_up` |
| Channel down (Channel style) | `script.wharp_lounge key=channel_down` |
| Channel up (Channel style) | `script.wharp_lounge key=channel_up` |

Volume keys follow the Router's volume setting, so with punch through they always reach the amplifier, whatever is playing.

### Number pad

WHARP's number keys are called `0` to `9`, so one action covers them all:

| Field | Text |
|---|---|
| Action | `script.wharp_lounge key={digit}` |
| Send | Each digit |
| Enter's action (if you add an Enter key) | `script.wharp_lounge key=enter` |

### Selector grid: choosing an activity

Point a **Selector grid** tile at your [Activity Selector](activity-input-select.md). It shows every activity as a key, lights the one that is on and sets the selector when tapped, so your Start and Off Activity automations take over exactly as they do for the remote. No Send Key is needed. Use the grid's **Hide** option to leave out the Off option if you would rather switch off with a Power key (`script.wharp_lounge key=power`).

### Which entity for each tile

Each tile also has an entity. For the transport and volume tiles, the room's main media player is a good choice: the tile then lights play or pause and mute as that player reports them. If a key reports an error with a media player as the tile's entity, choose the Send Key script itself as the entity instead; the keys work the same, without the lit state.

Check the key names against your Device Mappers: a mapper only acts on the keys it knows. The [WHARP Key Names](key-names.md) page lists them all.

---

## MASS displays

[MASS](https://github.com/MrEcosse/MASS) is a display for Music Assistant. With a WHARP remote set up, it gains a [Sources page](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md): a button for each activity, volume and mute, and the controls that suit the running activity, such as channel keys for a TV or stop and eject for a disc player.

![The MASS Sources page](../assets/mass-sources-page.jpg)

### Set up

1. Create the room's Send Key script with its **Default remote name** filled in, as in [Set it up](#set-it-up). MASS sends only the key, so it needs this default, as a Tessera panel does.
2. On the MASS phone setup page, open **Home Assistant set up**, connect Home Assistant, and tap **Set up** beside **WHARP remote**.
3. Choose the room's **Activity Selector** and **Send Key script**. MASS suggests ones with WHARP in their names.
4. Check the layout MASS has guessed for each activity, then select **Save WHARP remote**.

### Extra buttons

You can add buttons to an activity, such as *Netflix* or *HDMI 2*. MASS gives each one a spare WHARP key, starting with `f12`. Map that key in the activity's [Device Mapper](device-mappers.md) to say what it does.

The [MASS guide](https://github.com/MrEcosse/MASS/blob/dev/docs/guide/sources.md) covers the layouts and the rest of the options.

---

## Things worth knowing

- **The Activity Selector is the single source of truth.** A software remote should show what the selector says is on, and change the selector (directly, or with Power or an activity key) rather than switching equipment itself. The Start and Off Activity automations then do the work, and every remote, screen and dashboard stays in step.
- **Activity names are identifiers.** The Router and Device Mappers match activity names exactly, so a software remote that reads or sets the selector should use the option text as it is. Renaming an option means updating anything that refers to it.
- **Keys still follow the Router's rules.** While the system is off and *Ignore keys while off* is on, only Power, script keys and activity keys do anything, exactly as with the remote.
- **Presses are queued.** As with the remote, the Router handles up to 10 presses at a time and drops any beyond that.

---

## Troubleshooting

| Problem | Likely cause and fix |
|---|---|
| Nothing happens and the Router has no new trace. | The Router's **Software remote name** is empty or different from the `remote` you sent. Check the spelling. |
| A warning "needs both a key and a remote" in the log. | The call had no `key`, or no `remote` and no **Default remote name**. |
| The trace shows a run but the key does nothing. | The key is handled as if the remote sent it. Check the same key works from the remote, and see the [Router troubleshooting](av-remote-router.md#troubleshooting). |
| Every number key works except `0`. | The room uses older blueprints. Re-import both the Send Key and Router blueprints (builds of 2026-12-24 or later). |
| Two rooms react to one button. | Their Routers share a Software remote name. Give each its own. |
