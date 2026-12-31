# WHARP Device Mappers

*Step 3 of the [installation guide](installation.md) · Next: [Router](av-remote-router.md)*

A **Device Mapper** takes the name of a key pressed on your WHARP remote (`up`, `ok`, `volume_up`, `play_pause`...) and turns it into the command your device's Home Assistant integration understands. WHARP doesn't control equipment on its own. The integration is what talks to the device, and the Device Mapper is the translator in front of it.

You create **one Device Mapper per device** (for example one for your Fire TV, one for your LG TV, one for your Sonos). Each becomes a script in Home Assistant. The [WHARP AV Remote Router](../blueprints/wharp_av_remote_router.yaml) then sends every key to the Device Mapper that belongs to the activity currently selected.

```
Remote  ->  Router  ->  Device Mapper (script)  ->  Home Assistant integration  ->  Device
```

> Device Mappers handle **key presses only**. Powering devices on and off and selecting inputs is done by the *WHARP - Start Activity* and *WHARP - Off Activity* blueprints, which control your devices directly.

---

## Contents

1. [Before you start](#before-you-start)
2. [Available Device Mappers](#available-device-mappers)
3. [Install a Device Mapper](#install-a-device-mapper)
4. [Create a script from the blueprint](#create-a-script-from-the-blueprint)
5. [Connect it to the Router](#connect-it-to-the-router)
6. [Configuration reference](#configuration-reference)
7. [Testing a Device Mapper](#testing-a-device-mapper)
8. [Updating](#updating)
9. [Troubleshooting](#troubleshooting)
10. [Creating a new Device Mapper](#creating-a-new-device-mapper)
11. [Submitting a Device Mapper](#submitting-a-device-mapper)

---

## Before you start

- **Home Assistant 2024.10 or later.**
- **The device's integration is already set up and working in Home Assistant.** You should be able to send a command from the device's page (a navigation key, a volume change) before you try WHARP.
- **The activity selector exists**. See the [Activity Selector](activity-input-select.md) page.

---

## Available Device Mappers

Pick the Device Mapper that matches your device's integration. If your device has no integration but is controlled by an IR blaster, use the generic **TV (remote entity)** or **Disc player** mappers. LG and Samsung TVs controlled by Home Assistant's own infrared integrations (`lg_infrared`, `samsung_infrared`) have dedicated mappers.

| Device | Integration | Entity to pick | Import |
|---|---|---|---|
| Android TV (Android TV Remote)* | `androidtv_remote` | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_androidtv.yaml) |
| Apple TV* | `apple_tv` | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_appletv.yaml) |
| Disc player (remote entity) | any | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_discplayer_remote.yaml) |
| Fire TV / Android TV (ADB) | `androidtv` | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_firetv.yaml) |
| Hisense VIDAA TV (HACS)* | `hisense_vidaa` | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_hisense_vidaa.yaml) |
| LG TV (infrared)* | `lg_infrared` | `media_player` + `button` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_lg_infrared.yaml) |
| LG webOS TV | `webostv` | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_lg_webos.yaml) |
| Music Assistant player | `music_assistant` | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_music_assistant.yaml) |
| Roku | `roku` | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_roku.yaml) |
| Samsung TV (infrared)* | `samsung_infrared` | `media_player` + `button` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_samsung_infrared.yaml) |
| Samsung Smart TV | `samsungtv` | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_samsungtv.yaml) |
| Sky* | `sky_remote` | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_sky.yaml) |
| Sonos | `sonos` | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_sonos.yaml) |
| Sony Bravia TV* | `braviatv` | `remote` + `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_bravia.yaml) |
| TV (remote entity, e.g. IR blaster) | any | `remote` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_tv_remote.yaml) |
| WiiM (HACS) | `wiim` (HACS) | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_wiim_hacs.yaml) |
| WiiM (official) | `wiim` (official) | `media_player` | [Import](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_device_wiim_official.yaml) |

\* Not yet tested on real equipment. If you use one, please [report how it went](https://github.com/MrEcosse/WHARP/issues/new?template=device_mapper.yml).

> **Entity to pick** is the type of entity the Device Mapper asks for. Many integrations create both a `media_player` and a `remote` entity for the same device. Choose the type shown here, not just the first one you see. The Fire TV mapper, for example, only works with the `media_player` entity.

> **Music Assistant.** If Music Assistant plays to a speaker (Sonos, WiiM, Sendspin and so on), use the **Music Assistant** mapper for that activity, not the speaker's own one, and pick the Music Assistant player rather than the speaker's own media player. Music Assistant owns the queue, so Next, Previous, Play and Pause sent to it keep Music Assistant, and any screen showing it, in step. Sent to the speaker directly, they act on the speaker's own queue or do nothing. Where an amplifier handles volume, let the router send volume there as usual.

> **Infrared TV mappers.** The `lg_infrared` and `samsung_infrared` integrations (choose the **TV** type, not Air conditioner, when you set them up) create one `button` entity per remote key plus a single `media_player`. These mappers only ask for the media player (used for volume, mute, channel up/down, play/pause/stop and power). The buttons on the same device (Up, Down, OK, number keys and so on) are found and mapped automatically from their entity ids, which Home Assistant builds from the English button names; if you have renamed a button, or a key isn't found, point that key at the right button with Key overrides. They are one-way, so Home Assistant assumes the TV's state rather than knowing it. Mute is always the TV's toggle.

<i>Devices marked with a * have not been tested on physical hardware as I do not own it. Please report any issues or confirm that it works!</i>

---

## Install a Device Mapper

Use the **Import** link in the table above for your device. It opens `my.home-assistant.io`, which sends you to *your* Home Assistant instance (the first time it asks for your instance address). Confirm with **Preview** then **Import blueprint**.

To install by hand:

1. Go to **Settings > Automations & scenes > Blueprints**.
2. Select **Import blueprint**.
3. Paste the URL of the Device Mapper file from this repository, for example `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_device_firetv.yaml`.
4. Select **Preview**, then **Import blueprint**.

The blueprint appears in **My blueprints** as **WHARP Device Mapper - <device>**.

---

## Create a script from the blueprint

Repeat this for every device you want to control with the remote.

1. Go to **Settings > Automations & scenes > Blueprints**.
2. On the Device Mapper, open the menu and select **Create script**.
3. In the **Device** section, choose the device's entity.
4. Open the other sections only if you need them (see [Configuration reference](#configuration-reference)).
5. Give the script a clear name, for example **WHARP Fire TV (Lounge)**, then select **Save**.

You do not need to fill in a `key` field anywhere. The Router supplies it every time a key is pressed.

---

## Connect it to the Router
<i>You will create the Router in the next step - so skip this section if you are following step-by-step.</i>

1. Open your **WHARP AV Remote Router** automation.
2. In the **Device Mappers** section, find the first free slot (there are 10).
3. In **Source**, type the name of the activity exactly as it appears in your activity selector, for example `Watch Fire TV`.
4. In **Device Mapper**, choose the script you just created.
5. Save the automation.

From then on, whenever the selector is on that activity, every key you press (apart from power, number-key activity selection and volume punch-through, which the Router handles itself) is passed to that script.

Two activities can share one Device Mapper. If *Watch Fire TV* and *Watch Netflix* both use the same Fire TV, point both slots at the same script.

---

## Configuration reference

Every Device Mapper has the same shape, so once you've set one up the others will look familiar. The exact fields differ because each integration offers different commands.

| Section | What it does |
|---|---|
| **Device** | The entity the commands are sent to. This is the only required section. |
| **Keys** (some mappers) | Lets you name the command for each key. Used by the generic mappers, where there is no fixed command list. Leave a key blank to ignore it. |
| **Keyboard passthrough** (some mappers) | Sends the a-z / 0-9 keys of a remote with a keyboard straight to the device as typed text. |
| **Power** (generic mappers) | Optional. Discrete Power On / Power Off commands, a Power toggle, and a *Power state entity*. See [Power on and off](#power-on-and-off). |
| **Key overrides** | Optional. Add keys the mapper doesn't know, or change what a key does. See below. |

### Key overrides

Key overrides is a YAML mapping of **WHARP key name** to **what to do**. It always wins over the mapper's built-in behaviour. Anything not listed falls back to the built-in mapping, and a key with no mapping at all is ignored (a debug line is written to the Home Assistant log).

What a value can be depends on the mapper, and each mapper explains its own format in the field's description. Typically it is either a plain command string:

```yaml
info: input keyevent KEYCODE_INFO
```

or a mapping that calls a different action, and optionally a different entity:

```yaml
page_up:
  action: media_player.media_next_track
  entity_id: media_player.lounge_fire_tv
```

### Power on and off

A remote's normal Power button is a **toggle**: pressed twice, or when the device is already in the state you want, it switches the device the wrong way. The WHARP receiver only sends `power`, but the mappers below also understand two extra keys, `power_on` and `power_off`, for when you call a Device Mapper script yourself (from your own automation or script, with `key: power_on`). They are not sent by the remote. For those, the safest approach is a **discrete** On or Off command.

- **LG and Samsung infrared mappers:** `power_on` and `power_off` use the media player's turn on / turn off, which in current Home Assistant send the TV's own discrete On and Off IR codes. Older Home Assistant releases may have sent a single toggle for both, so update Home Assistant if turning on twice switches the TV off. The plain `power` key is not mapped by default, because a toggle can't be trusted with an assumed state; map it to the Power button under Key overrides if you want it.
- **Generic TV and Disc player mappers:** the **Power** section takes learned commands for Power On, Power Off and Power (toggle). Many devices have discrete On and Off codes that the normal remote never shows, so check the manufacturer's code list or a database such as the IRDB before settling for the toggle.
- **Power state entity (generic mappers, optional):** pick anything that shows whether the device is on - a power monitoring plug, a ping or `device_tracker` entity, another integration's media player, or an `input_boolean` helper. `power_on` and `power_off` then only send a command when the device is not already in that state, so a toggle code behaves like discrete codes. An `input_boolean` is treated as assumed state: the mapper flips it whenever it sends a power command, and you can flip it by hand to resync if someone used the real remote. If the entity is unavailable or unknown, the command is sent anyway. Without a state entity and with only a toggle code, `power_on` and `power_off` are best-effort.

### Key names

Key names are the names the WHARP receiver publishes. The main ones are:

| Group | Keys |
|---|---|
| Navigation | `up`, `down`, `left`, `right`, `ok`, `back`, `home`, `menu`, `escape` |
| Playback | `play`, `pause`, `play_pause`, `stop`, `record`, `eject`, `fast_forward`, `rewind`, `next`, `previous` |
| Volume and channels | `volume_up`, `volume_down`, `mute`, `channel_up`, `channel_down` |
| Numbers | `0` to `9` |
| Other | `power`, `voice`, `captions`, `guide`, `search`, `red`, `green`, `blue`, `yellow`, `page_up`, `page_down` |
| Keyboard | `a` to `z`, `f1` to `f12`, `space`, `enter`, `tab`, `backspace`... |

The full list, with what each key is, is on the [WHARP Key Names](key-names.md) page. Which keys your remote actually sends depends on the remote. The *last key* sensor on the WHARP device shows the name of whatever you just pressed.

---

## Testing a Device Mapper

Test each script on its own before relying on it through the Router.

1. Go to **Settings > Automations & scenes > Scripts** and open your script.
2. The script needs a `key`, so run it from **Developer tools > Actions** (switch to YAML mode) instead of the Run button:

```yaml
action: script.turn_on
target:
  entity_id: script.wharp_fire_tv_lounge
data:
  variables:
    key: home
```

3. Check the device responds. Try one navigation key and one playback key at least.

---

## Updating

Blueprints imported from a URL can be refreshed from the three-dot menu in the Blueprints list (**Re-import blueprint**). Scripts created from the blueprint pick up the new version straight away. Inputs removed from a newer version are ignored, and new inputs use their defaults.

---

## Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| Nothing happens when a key is pressed. | Check the activity selector is on an activity that has a slot in the Router, and that the slot's name matches the option exactly. Then run the script by hand (see [Testing](#testing-a-device-mapper)). |
| The script runs but the device does nothing. | The wrong entity type was chosen (for example the `remote` entity where the mapper needs the `media_player`), or the integration itself can't send that command. Try the command from the device's own page. |
| Only some keys work. | The key may not be in the mapper's built-in list. Add it with **Key overrides**. |
| A log line reads `No command for key '2'` (or similar). | The mapper has no mapping for that key. Add one with **Key overrides**, or ignore it. |
| Navigation feels slow. | Some integrations add delay per command. The Fire TV mapper has an optional *Fast D-pad* section using learned `sendevent` commands. |
| Keys are queued up and arrive late. | Scripts run in `queued` mode, up to 10 at a time, and any beyond that are silently dropped. A slow integration will lag behind quick presses. |
| The same key does two things. | Two Router slots may share an activity name, or *volume punch-through* is on. Volume keys go to the dedicated volume device by default. |

---

## Creating a new Device Mapper

Maybe your device isn't listed, or an existing mapper is missing keys you need. Before writing a new blueprint, check the cheaper options:

- **Missing a key, or want a different action?** Use **Key overrides** on the existing mapper.
- **A `remote` entity that accepts named commands?** The generic **TV (remote entity)** mapper already covers it.
- **Controlled by IR?** Use the generic mappers with your IR blaster's `remote` entity, or the LG / Samsung infrared mappers if you use those integrations.

If none of those fit, write a new Device Mapper. The best way to start is to copy the closest existing one. For an integration that uses `remote.send_command`, copy [`wharp_device_roku.yaml`](../blueprints/wharp_device_roku.yaml). For a `media_player` with its own commands, copy [`wharp_device_firetv.yaml`](../blueprints/wharp_device_firetv.yaml).

### The contract

Every Device Mapper must follow the same rules, because the Router treats them all alike.

1. **It is a script blueprint** (`domain: script`).
2. **It has a required `key` field.** The Router calls `script.turn_on` with `variables: {key: "<name>"}`.
3. **It runs in `queued` mode** with `max: 10` and `max_exceeded: silent`, so quick presses are handled in order and never raise errors.
4. **It handles unknown keys quietly.** A key with no mapping writes a debug line with `system_log.write` and does nothing else.
5. **It only maps keys.** No powering devices on or off and no input switching. The Activity blueprints do that.
6. **It supports Key overrides**, and an override always wins over the built-in mapping.
7. **It treats `key` as a string.** A single-digit key can arrive as a number, because Home Assistant re-parses a purely numeric template result. Always look keys up with `key | string`.
8. **It lets the user choose the device through an entity selector** filtered to the right integration and domain.

### File layout and naming

| Item | Convention |
|---|---|
| File | `blueprints/wharp_device_<name>.yaml`, lower case, no spaces. A variant gets a suffix, for example `wiim_hacs`. |
| Blueprint name | `WHARP Device Mapper - <Device> (<integration or method>)` |
| Header | The standard comment block (project, author, AGPL-3.0 licence, build stamp) at the top of the file. |
| `source_url` | The GitHub URL of the file on `main`. |
| `min_version` | `2024.10.0` unless you use something newer. |
| Build stamp | `Build: YYYY-MM-DD HH:MM` (UK local time) in the header comment and at the end of the description. Update it on every change. |
| Icon | A default `icon:` for scripts created from the blueprint. |

### Skeleton

```yaml
# =============================================================================
# WHARP - Wireless Home Assistant Remote Project
# https://github.com/MrEcosse/wharp
#
# Author: Your name
# License: AGPL-3.0 - see LICENSE in the repo root
# Build: 2026-10-13 12:00
# =============================================================================
blueprint:
  name: WHARP Device Mapper - My Device (my_integration)
  author: Your name
  source_url: https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_device_mydevice.yaml
  description: >-
    Turns a WHARP key name into a command for My Device via the
    `my_integration` integration. Create one of these per device, then
    point a slot in the WHARP AV Remote Router blueprint at the script it
    creates.


    Requires Home Assistant 2024.10 or newer and the `my_integration`
    integration already set up.


    Build: 2026-10-13 12:00
  domain: script
  homeassistant:
    min_version: 2024.10.0
  input:
    device_section:
      name: Device
      icon: mdi:remote
      collapsed: false
      input:
        remote_entity:
          name: My Device
          description: The remote entity from the my_integration integration.
          selector:
            entity:
              filter:
                - integration: my_integration
                  domain: remote

    overrides_section:
      name: Extra or overridden keys (optional)
      icon: mdi:tune
      collapsed: true
      input:
        key_overrides:
          name: Key overrides
          description: >-
            Optional. WHARP key name -> command. Used instead of the
            built-in mapping for that key.
          default: {}
          selector:
            object: {}

icon: mdi:remote

mode: queued
max: 10
max_exceeded: silent

fields:
  key:
    name: Key
    description: >-
      The WHARP key name to send (e.g. `up`, `ok`, `home`). Supplied
      automatically by the WHARP AV Remote Router blueprint.
    required: true
    selector:
      text:

variables:
  remote_entity: !input remote_entity
  key_overrides: !input key_overrides

  # This mapper's own defaults: WHARP key name -> device command.
  builtin_commands:
    up: UP
    down: DOWN
    left: LEFT
    right: RIGHT
    ok: SELECT
    back: BACK
    home: HOME

  # Overrides win, then the built-in default, otherwise none.
  # key | string: a digit key can arrive as a number.
  command: >-
    {{ key_overrides.get(key | string)
       if key_overrides.get(key | string) is not none
       else builtin_commands.get(key | string) }}

sequence:
  - if:
      - condition: template
        value_template: "{{ command is not none }}"
    then:
      - action: remote.send_command
        target:
          entity_id: "{{ remote_entity }}"
        data:
          command: "{{ command }}"
    else:
      - action: system_log.write
        data:
          logger: wharp_device_mydevice
          level: debug
          message: "No command for key '{{ key }}' on {{ remote_entity }}"
```

### Tips

- **Use real command names.** Take them from the integration's documentation, and confirm each one by hand from **Developer tools > Actions** before putting it in the blueprint.
- **Prefer native actions where they work better.** Some devices respond far more reliably to `media_player.media_play_pause` than to a raw keypress. The Fire TV mapper does this for playback keys.
- **Only map what the device has.** A Roku has no colour buttons or number pad, so the Roku mapper leaves them out. Users can add them with Key overrides.
- **Explain gaps in the description.** Say which keys are not mapped and how to add them.
- **Describe every field.** The description is all the user sees. Mention the entity type and the integration, and say what blank does.
- **Keep it readable.** Group inputs into collapsed sections, and keep the lookup tables at the top of the `variables` block with a comment saying where the command names came from.

### Test before you submit

1. Import your file into Home Assistant and create a script from it.
2. Run every built-in key from **Developer tools > Actions** and confirm the device reacts.
3. Try a key you haven't mapped and confirm nothing breaks and the debug line appears in the log.
4. Try a digit key (`2`) to confirm the `| string` handling works.
5. Add a Key override that replaces a built-in key and one that adds a new key.
6. Connect it to the Router, select the activity and use the physical remote.

---

## Submitting a Device Mapper

Contributions are very welcome, including a mapper for a device you only have a few working keys for. A partial mapper that works is more useful than none.

1. **Check first.** Look through the existing [blueprints](../blueprints) and the open issues and pull requests so you don't duplicate someone's work.
2. **Fork the repository** on GitHub and create a branch from `dev`, for example `device-mapper-denon`. All new work goes to `dev`. `main` is for releases.
3. **Add your file** as `blueprints/wharp_device_<name>.yaml`, following the [contract](#the-contract) and [naming](#file-layout-and-naming) above.
4. **Add it to the table** in the [Available Device Mappers](#available-device-mappers) section of this page, with its integration, entity type and an Import link.
5. **Test it** using the checklist above.
6. **Open a pull request into `dev`** and fill in:
   - the device and integration (with its version if relevant),
   - which keys you mapped and which you tested on real hardware,
   - anything unusual, such as keys that need learning or an extra entity.
7. **Respond to review.** Expect questions about command names and the key list. Update the build stamp each time you change the file.

### Pull request checklist

- [ ] `domain: script`, with a required `key` field
- [ ] `mode: queued`, `max: 10`, `max_exceeded: silent`
- [ ] Entity selector filtered to the right integration and domain
- [ ] Key overrides supported and always win
- [ ] Unknown keys logged at debug level and ignored
- [ ] Keys looked up with `key | string`
- [ ] Standard header, `source_url`, `min_version` and build stamp (header and description)
- [ ] Every input has a clear description
- [ ] Tested on real hardware, with the tested keys listed in the pull request
- [ ] Added to the table on this page

### Licence

The repository is licensed under the [GNU Affero General Public License v3.0](../LICENSE) (AGPL-3.0). By submitting a pull request you agree your contribution is released under the same licence.

### Not ready to write one?

[Open an issue with the Device Mapper form](https://github.com/MrEcosse/WHARP/issues/new?template=device_mapper.yml), giving the device, its integration and the commands it supports. Even a list of command names makes a mapper quick to build for someone else.
