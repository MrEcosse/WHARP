# WHARP - Off Activity blueprint

*Step 2 of the [installation guide](installation.md) · Next: [Device Mappers](device-mappers.md)*

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_off_activity.yaml)

Shuts the system down in the way a Harmony remote's *Off* button did: turn off the display, source and amplifier, set the room for when nobody is watching, then cut the master power once everything has had time to shut down.

You create **one automation** from this blueprint for each room. It runs when your **activity selector** is changed to its **Off** option. Power on the WHARP remote, a touch panel button, a dashboard or a voice command only has to change the selector. The automation does everything else.

It is the counterpart of the [Start Activity blueprint](start-activity-blueprint.md), which starts each activity from the same selector.

Every field in the blueprint is optional except the trigger, so you only fill in what your system needs.

---

## Contents

1. [Before you start](#before-you-start)
2. [Install the blueprint](#install-the-blueprint)
3. [Create the Off automation](#create-the-off-automation)
4. [Section reference](#section-reference)
5. [How a run works](#how-a-run-works)
6. [Example: cinema room](#example-cinema-room)
7. [Things worth knowing](#things-worth-knowing)
8. [Troubleshooting](#troubleshooting)

---

## Before you start

- **Home Assistant 2024.10 or later.** The blueprint uses the current `triggers` / `actions` syntax, the trigger selector and collapsible sections.
- **An activity selector.** A *Dropdown* helper whose options are your activities plus an **Off** option. See [Activity Selector](activity-input-select.md).
- **Your devices working in Home Assistant.** Know how each one is controlled: a media player, a remote, a button, a switch, an IR command. The blueprint doesn't guess. Each section prompts you to add the actions that suit your equipment.

---

## Install the blueprint

Press the button at the top of this page, then confirm the import in your Home Assistant. If you prefer to do it by hand:

1. Go to **Settings > Automations & scenes > Blueprints**.
2. Select **Import blueprint** and paste `https://github.com/MrEcosse/wharp/blob/main/blueprints/wharp_off_activity.yaml`.
3. Select **Preview**, then **Import blueprint**.

The blueprint appears in your **My blueprints** list as **WHARP - Off Activity**.

> The button opens `my.home-assistant.io`, which sends you to *your* Home Assistant instance. The first time, it asks for your instance address.

**Updating:** blueprints imported from a URL can be refreshed from the three-dot menu in the Blueprints list (**Re-import blueprint**). Existing automations pick up the new version straight away. Inputs that have been removed from a newer version are ignored, and new inputs use their defaults.

---

## Create the Off automation

1. Go to **Settings > Automations & scenes > Blueprints**.
2. On **WHARP - Off Activity**, open the menu and select **Create automation**.
3. In **Activity Source Selector**, add a **State** trigger. Choose your selector helper and set **To** to your **Off** option.
4. Fill in the other sections a section at a time, using **+ Add action** in each. Leave anything you don't need empty.
5. Give the automation a name such as **WHARP Off - Cinema**, then select **Save**.

Test it by setting the selector to Off from the helper's page and watching the devices.

---

## Section reference

Every section except the first is a list of actions. Use **+ Add action** and pick whatever suits the device, for example *Media player > Turn off*, *Remote > Turn off*, *Button > Press*, *Switch > Turn off* or an IR command.

**Use a discrete Power Off command, not a toggle.** A remote's ordinary Power button toggles, so if the device is already off, sending it turns the device *on*. Where you can, use a discrete off action: *Media player > Turn off*, *Remote > Turn off*, *Switch > Turn off*, or a learned Power Off IR code. Many IR devices have discrete Power On and Power Off codes that the normal remote never shows, so check the manufacturer's code list or a database such as the IRDB. The LG and Samsung infrared integrations' `media_player.turn_off` already sends the TV's own discrete Off code. If a toggle is all you have, wrap it in an **If-then** with a state condition (a power monitoring sensor, a ping entity, or an `input_boolean` that your own actions keep up to date), so it is only sent when the device is on.

### Activity Source Selector

| Field | What to enter |
|---|---|
| **Start when** | A **State** trigger on your activity selector, with **To** set to your Off option. Choosing the option from the drop-down avoids typing mistakes. |

The blueprint ignores changes that come from a restart or from the helper becoming unavailable, so rebooting Home Assistant won't run it.

### Display (TV or projector)

Actions that turn off your TV or projector. If a device may already be off, for example a projector that is only used in some activities, wrap its action in an **If-then** with a state condition so a command isn't sent to a device that can't answer.

### Source devices (Fire TV, Blu-ray, streamers)

Actions that turn off or put to sleep anything you play from, such as a Fire TV, Apple TV, Blu-ray player or streamer. Many respond to *Media player > Turn off* or *Remote > Turn off*. IR-controlled players need a *Remote > Send command*.

### AV equipment (amplifier, receiver, switcher)

Actions that turn off your amplifier, AV receiver, matrix switcher or other equipment in the signal path. *Media player > Turn off* is the usual choice for networked receivers.

### Other devices

Anything else that should happen when the system goes off. For example, subwoofers on separate power switches, or stowing a projector screen with *Cover > Open* (or *Cover > Close*, depending on how your screen is set up).

Leave master power switches for the **System power** section, which waits until everything else has finished.

### Lights and drapes

Set the room for when the system is off.

| Field | What it does |
|---|---|
| **Always run** | Actions that run whatever the sun is doing. |
| **Also run when the sun is up** | Actions that run only when the sun is above the horizon. |
| **Also run when the sun is down** | Actions that run only when the sun is below the horizon. This includes the hours before sunrise. |

The *always* actions run first, then the sun-up or sun-down actions. A scene or script can be run with **Scene > Turn on** or **Script > Turn on**. For example, leave the drapes open in the day, and close them with the lights on low at night.

### System power

| Field | What to enter |
|---|---|
| **Delay before cutting power (seconds)** | How long to wait after everything else has finished. Default 15 seconds, up to 300. |
| **Final actions** | Actions for master power switches or smart sockets that supply the whole system, for example *Switch > Turn off*. |

Equipment that is switched off at the wall without shutting down first can lose its settings or take longer to start next time, so allow enough time for your amplifier and display to power down. If you leave **Final actions** empty, the delay is skipped.

---

## How a run works

1. **Devices and room, in parallel.** The display, source, AV equipment and *Other devices* actions all start together. The lights and drapes actions run alongside them: the *always* actions first, then the sun-up or sun-down actions.
2. **Wait.** When everything above has finished, the automation waits for the delay.
3. **Final power.** If the selector is still on Off, the **Final actions** run.

The automation uses **restart** mode. If the selector is set to Off again while it is still running, the run starts over.

---

## Example: cinema room

An example for a cinema room with a projector, a TV, a Fire TV and an AV receiver. Your entities and actions will differ.

| Section | Setting |
|---|---|
| Activity Source Selector | State trigger on *Cinema Source Selected*, **To** *Off* |
| Display | **If-then**: if the projector's power sensor is *on*, *Remote > Turn off* the projector. Then *Media player > Turn off* the TV. |
| Source | *Media player > Turn off* the Fire TV. |
| AV equipment | *Media player > Turn off* the AV receiver. |
| Other devices | *Cover > Open* the projector screen. *Switch > Turn off* the subwoofer sockets. |
| Lights and drapes | Always run: turn on the *lounge normal* scene. When the sun is up: open the drapes. When the sun is down: close the drapes. |
| System power | Delay 20 seconds. Final actions: *Switch > Turn off* the cinema system socket. |

---

## Things worth knowing

- **Starting another activity cancels the final power-off.** If the selector changes during the delay, for example you pick another activity, the final actions are skipped so power isn't cut while something is starting. Devices already switched off are not turned back on. That is the job of the new activity's *Start Activity* automation.
- **An action that fails stops the run, including the final power-off.** If one action gives an error, for example a projector that doesn't answer when it is already off, the other actions still finish, but the run then stops with an error and the **Final actions** don't run. Wrap actions that may fail in an **If-then**.
- **Final actions only run if the delay finishes.** With no final actions the automation finishes as soon as the parallel actions do.
- **Blank sections do nothing.** You only fill in what your system needs.
- **One Off automation per selector.** If you have several rooms, use a separate selector helper for each room, and choose that room's helper in each automation's trigger.
- **Power on the remote.** With the WHARP remote router, pressing Power while the system is on sets the selector to Off, which runs this automation.

---

## Troubleshooting

Open **Settings > Automations & scenes**, select the automation, then **Traces**. The trace shows each step and what it decided.

| Problem | Likely cause and fix |
|---|---|
| Nothing happens when the selector changes to Off | The trigger's **To** option doesn't match your Off option. Check the automation is turned on, and that the trigger is a **State** trigger on your selector helper. |
| The devices turn off but the master power stays on | The run ended early with an error in one of the actions, or the selector was changed during the delay. Check the trace. Wrap anything that may fail in an **If-then**. |
| A device switches *on* when the system is turned off | The off action is an IR toggle and the device was already off. Use a discrete Power Off code, or wrap the toggle in an **If-then** that checks the device is on first. See [Use a discrete Power Off command](#section-reference). |
| The master power is cut too soon | Increase **Delay before cutting power**. Allow time for the slowest device to shut down. |
| The run ends with an error | One of your actions failed. The trace shows which. Wrap it in an **If-then** if the device might not be able to answer. |
| Lights or drapes do the wrong thing | Check the sun-up and sun-down lists haven't been swapped, and that the *sun* integration is enabled. |
| It runs when Home Assistant restarts | It shouldn't. The blueprint ignores changes from `unavailable` or `unknown`. Check your trigger is a plain **State** trigger on the selector. |
