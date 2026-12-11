# WHARP - Send Key (software remote)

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
4. [Examples](#examples)
5. [Things worth knowing](#things-worth-knowing)
6. [Troubleshooting](#troubleshooting)

---

## Before you start

- **The Router is already working** with your physical remote. See the [Router](av-remote-router.md) page.
- **Home Assistant 2024.10 or later**, the same as the Router.

You do not need a physical remote for the room. A Router still needs a **Remote** event entity chosen, so if a room has only a touch screen, pick any WHARP event entity there: its keys will also be handled by this Router.

---

## Set it up

1. **Import the blueprint** with the button at the top of this page, or from **Settings > Automations & scenes > Blueprints > Import blueprint** using `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_send_key.yaml`.
2. **Create a script from it.** On the blueprint, open the menu and select **Create script**. One script is enough for the whole house. If all your buttons are for one room, fill in **Default remote name** so callers can leave it out. Save it, for example as **WHARP Send Key** (`script.wharp_send_key`).
3. **Name the Router's software remote.** Open the Router automation for the room. In the **Remote** section, set **Software remote name**, for example `Lounge display`. Save.
4. **Try it.** In **Developer tools > Actions**, run:

   ```yaml
   action: script.wharp_send_key
   data:
     remote: Lounge display
     key: volume_up
   ```

   The volume should go up exactly as if you had pressed the key on the remote. The Router's trace shows the run, with the trigger `software`.

---

## Pressing a key

The script takes two fields:

| Field | What it is |
|---|---|
| `key` | The [WHARP key name](key-names.md) to press, for example `ok`, `up`, `volume_up` or `play_pause`. Required. |
| `remote` | The **Software remote name** set in the Router. Optional if the script has a **Default remote name**. |

The remote name is matched without regard to upper and lower case, and spaces at either end are ignored. If either field ends up empty, nothing is sent and a warning is written to the Home Assistant log.

Each Router only accepts software keys sent with its own name, so a key for `Cinema` never reaches the `Lounge display` Router. Two Routers can share a name if you want one button to reach both.

The script fires a Home Assistant event called `wharp_key` with `remote` and `key` in its data. Anything that can fire an event can press a key the same way, but the script is the easier route: running a script does not need an administrator account, while firing events from outside Home Assistant does.

---

## Examples

### A dashboard button

```yaml
type: button
name: Pause
icon: mdi:play-pause
tap_action:
  action: perform-action
  perform_action: script.wharp_send_key
  data:
    remote: Lounge display
    key: play_pause
```

### From an automation

```yaml
actions:
  - action: script.wharp_send_key
    data:
      remote: Lounge display
      key: mute
```

### Choosing an activity

The Router's **Activity keys** work for software keys too. If `activity_1` starts *Watch Fire TV* on the remote, sending `activity_1` does the same. You can also set the Activity Source Selector directly. Both end in the same place.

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
| Two rooms react to one button. | Their Routers share a Software remote name. Give each its own. |
