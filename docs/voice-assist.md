# WHARP - Voice Assist

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_voice_assist.yaml)

Press the **voice** (microphone) key on your WHARP remote and choose an activity by speaking to a Home Assistant voice device.

```
voice key  ->  Router  ->  Voice Assist script  ->  Assist satellite asks a question
                                                   you answer: "Fire TV"
                                                   ->  Activity Source Selector changes
                                                   ->  WHARP - Start Activity does the rest
```

The remote's own microphone is not used. WHARP only receives the key press. The voice device (for example a Home Assistant Voice Preview Edition) does the listening.

---

## Contents

1. [Before you start](#before-you-start)
2. [Set it up](#set-it-up)
3. [How the answer is matched](#how-the-answer-is-matched)
4. [Configuration reference](#configuration-reference)
5. [Voice here, or voice on the device?](#voice-here-or-voice-on-the-device)
6. [Custom wake action](#custom-wake-action)
7. [Things worth knowing](#things-worth-knowing)
8. [Troubleshooting](#troubleshooting)

---

## Before you start

- **Home Assistant 2025.7 or later.** The blueprint uses the satellite *Ask question* action, added in 2025.7.
- **An Assist satellite**, such as a Home Assistant Voice Preview Edition, already set up with an Assist pipeline. Check you can talk to it normally first.
- **The activity selector, Start Activity automations and the Router** already working. See the [Activity Selector](activity-input-select.md), [Start Activity](start-activity-blueprint.md) and [Router](av-remote-router.md) pages.
- **A remote with a voice key.** Many remotes with a microphone button send a key called `voice`. Press it and read the remote's event entity in **Developer tools > States** to confirm. See [WHARP Key Names](key-names.md).

---

## Set it up

1. **Import the blueprint** with the button at the top of this page, or from **Settings > Automations & scenes > Blueprints > Import blueprint** using `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_voice_assist.yaml`.
2. **Create a script from it.** On the blueprint, open the menu and select **Create script**. Choose your **Assist satellite** and your **Activity Source Selector**. Check the **Off option** matches the selector's off option. Change the **Question** if you like. Save the script, for example as **WHARP Voice Assist**.
3. **Connect it to the Router.** Open your Router automation and find **Keys that run a script**. In slot 1, set the **Key name** to `voice` and the **Script** to the script you just created. Save.
4. **Try it.** Press the voice key. The satellite plays a chime, asks your question, and listens. Say the name of an activity.

You can also run the script from a dashboard button or an automation, which is a handy way to test it without the remote.

---

## How the answer is matched

The blueprint reads the options from your Activity Source Selector each time it runs, so there is nothing to update when you add an activity. For each option it accepts:

- the option's name, for example "Watch Fire TV";
- the name without a lead-in word, for example "Fire TV";
- any **Spoken names** you have added, for example "firestick";
- any of these with a lead-in such as "watch", "play" or "put on", and with or without "the".

The **Off phrases** (for example "turn off" and "shut down") select the Off option.

Punctuation is ignored. A hyphen is also tried as a space, so "Blu-ray" is accepted as "blu ray". Brackets and similar characters in an option's name are treated as spaces.

If the answer matches, the selector is set and your Start Activity automation takes over. Choosing the activity that is already selected changes nothing.

---

## Configuration reference

### Satellite and activities

| Field | What it does |
|---|---|
| **Assist satellite** | The voice device that asks the question and listens. |
| **Activity Source Selector** | The selector your Router and Start Activity automations use. Its options are what can be chosen by voice. |
| **Off option** | The selector option that means off. It is matched by the Off phrases rather than offered as an activity. |

### Question and replies

| Field | What it does |
|---|---|
| **Question** | What the satellite says before it listens. Use wording that suits your activities: "What would you like to watch?", "What shall we listen to?" and so on. |
| **Play a chime before the question** | On by default. |
| **Spoken confirmation** | Said after an activity is chosen. `{activity}` is replaced by the option's name. Leave empty for none. |
| **Spoken reply when nothing matched** | Said when the answer matches nothing. Leave empty for none. |

### Spoken names

| Field | What it does |
|---|---|
| **Lead-in words** | Words people say before an activity name. Also used to build the shorter name, so *Watch Fire TV* accepts "Fire TV". |
| **Spoken names** | Extra names for an activity. The selector option, then what people might say. |
| **Off phrases** | What people say to select Off. Leave empty to turn voice switch-off off. |

Example of **Spoken names**:

```yaml
Watch Fire TV:
  - firestick
  - fire stick
Listen to Sonos: sonos
```

Spell the names the way Assist writes down what it hears. If an activity is never recognised, say it and check the satellite's last transcript in your Assist pipeline debug view, then add that spelling.

### Advanced

| Field | What it does |
|---|---|
| **Custom wake action** | Replaces the question and matching with your own actions. See [Custom wake action](#custom-wake-action). |

---

## Voice here, or voice on the device?

Some TVs, such as Android TV, can open their own voice assistant when they receive a voice key. WHARP lets you choose one or the other for the `voice` key:

- **Voice Assist here (this page).** Put `voice` in a Router **Keys that run a script** slot. The key is handled by Home Assistant and is **not** passed to the active device. This is the right choice for most people, because with the WHARP dongle in use the remote is no longer talking to the TV, so the TV's assistant usually has no microphone to listen to.
- **Voice on the device.** Leave `voice` out of the script slots. The key then goes to the active Device Mapper like any other key. The Android TV mapper sends it as `ASSIST`. This only helps if the device has its own far-field microphone.

---

## Custom wake action

If you would rather wake the satellite yourself, put the actions in **Custom wake action**. For example, an ESPHome satellite can offer its own action that starts it listening (see the [ESPHome Voice Assistant documentation](https://www.esphome.io/components/voice_assistant.html)).

When you use it, the question and the answer matching are skipped. Whatever is said then goes through your normal Assist pipeline, so you need your own sentences or intents to act on it, for example a custom sentence automation that sets the selector.

As shipped, the Voice Preview Edition's firmware has no action that Home Assistant can call to start it listening, so using this option with one means adding such an action to your own copy of its ESPHome configuration.

---

## Things worth knowing

- **One question at a time.** Pressing the voice key again while a question is still open is ignored.
- **If you say nothing.** What happens when nobody answers depends on your satellite. Test it on yours, and set the **Spoken reply when nothing matched** to suit.
- **Voice switch-off.** Saying an Off phrase sets the selector to your Off option, which runs your Off Activity automation.
- **It works when the system is off.** The Router checks script keys before it ignores keys while off, so you can pick an activity from standby.
- **Other keys.** The Router's script slots work for any key, not just `voice`. The script is started with the variables `key`, `active_source` and `system_off`.

---

## Troubleshooting

| Problem | Likely cause and fix |
|---|---|
| Pressing the voice key does nothing. | Check the Router slot has both the key name `voice` and the script. Press the key and read the `event_type` on the remote's event entity to confirm its name. |
| The TV's own assistant opens as well. | `voice` is not in a Router script slot, or the slot's key name is mistyped. A key in a script slot is never passed to the device. |
| The satellite asks the question but never matches. | Look at what the satellite heard in the Assist pipeline debug view and add that spelling to **Spoken names**. Also check the selector option text. |
| "Sorry, I didn't catch that" every time. | Check the satellite is the one you chose and that its pipeline's speech recognition works for normal commands. |
| The script reports an error about the satellite action. | The satellite may not support asking questions, or Home Assistant is older than 2025.7. |
| The activity does not start after being chosen. | Voice Assist only changes the selector. Check your Start Activity automation triggers when the selector changes to that option. |
