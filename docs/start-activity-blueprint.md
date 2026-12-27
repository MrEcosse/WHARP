# WHARP - Start Activity blueprint

*Step 2 of the [installation guide](installation.md) · Next: [Off Activity](off-activity-blueprint.md)*

[![Open your Home Assistant instance and show the blueprint import dialog with this blueprint pre-filled.](https://my.home-assistant.io/badges/blueprint_import.svg)](https://my.home-assistant.io/redirect/blueprint_import/?blueprint_url=https%3A%2F%2Fgithub.com%2FMrEcosse%2Fwharp%2Fblob%2Fmain%2Fblueprints%2Fwharp_activity.yaml)

Starts a home cinema or AV "activity" in the same way a Harmony remote did: power on the system, wake the display, source and amplifier, wait until each is ready, select the right inputs, then set the lights and drapes.

You create **one automation per activity** (for example *Watch TV*, *Watch Fire TV*, *Watch Blu-ray*) from this blueprint. Each activity starts when your **activity selector** is changed to that activity's option. A touch panel button, a dashboard, a voice command or the WHARP remote only has to change the selector. The automation does everything else.

Every field in the blueprint is optional except the trigger, so you only fill in what your system needs.

---

## Contents

1. [Before you start](#before-you-start)
2. [Install the blueprint](#install-the-blueprint)
3. [Create the activity selector](#create-the-activity-selector)
4. [Create your first activity](#create-your-first-activity)
5. [Section reference](#section-reference)
6. [How a run works](#how-a-run-works)
7. [Example: Watch TV](#example-watch-tv)
8. [Creating the other activities](#creating-the-other-activities)
9. [Things worth knowing](#things-worth-knowing)
10. [Troubleshooting](#troubleshooting)

---

## Before you start

- **Home Assistant 2024.10 or later.** The blueprint uses the current `triggers` / `actions` syntax, the trigger selector and collapsible sections.
- **An activity selector.** A *Dropdown* helper whose options are your activities plus an **Off** option. 
- **Your devices working in Home Assistant.** Know how each one is controlled: a media player, a remote, a button, a switch, an IR command. The blueprint doesn't guess. You choose the action that suits each device.

---

## Install the blueprint

Press the button at the top of this page, then confirm the import in your Home Assistant. If you prefer to do it by hand:

1. Go to **Settings > Automations & scenes > Blueprints**.
2. Select **Import blueprint** and paste the URL of `wharp_activity.yaml` in this repository.
3. Select **Preview**, then **Import blueprint**.

The blueprint appears in your **My blueprints** list as **WHARP - Start Activity**.

> The button opens `my.home-assistant.io`, which sends you to *your* Home Assistant instance. The first time, it asks for your instance address.

**Updating:** blueprints imported from a URL can be refreshed from the three-dot menu in the Blueprints list (**Re-import blueprint**). Existing automations pick up the new version straight away. Inputs that have been removed from a newer version are ignored, and new inputs use their defaults.

---

## Create the activity selector

If you haven't done so already, [create the activity selector](/docs/activity-input-select.md)

---

## Create your first activity

1. Go to **Settings > Automations & scenes > Blueprints**.
2. On **WHARP - Start Activity**, open the menu and select **Create automation**.
3. Fill in the sections described below. Start with the **Activity Source Selector** and add the rest a section at a time. Leave anything you don't need empty.
4. Give the automation a name such as **WHARP Activity - Watch TV**, then select **Save**.
5. Test it by changing the selector to that activity's option, then open the automation's **Traces** to see what ran.

**Tip:** get one activity working completely before making the others. See [Creating the other activities](#creating-the-other-activities).

---

## Section reference

### Activity Source Selector

This section sets what starts the activity.

| Field | What to do |
|---|---|
| **Start when** | Select **+ Add trigger > State**. Choose your selector helper as the entity, then set **To** to this activity's option (for example *TV*). Leave **From** empty. |

You don't need to add anything to ignore a Home Assistant restart. The blueprint ignores changes that come from a restart or from the helper being unavailable.

### System power

Use this for a master power switch or smart socket that supplies the whole system. If the switch is already on, this step is skipped.

| Field | What it does |
|---|---|
| **Master power switch** | The switch or socket to turn on, only if it is currently off. |
| **System-ready indicator** | An entity that shows the system has finished powering up, for example your AV receiver. Leave empty to use a fixed wait instead. |
| **Ready when the indicator is** | *Available* means anything other than `unavailable` or `unknown`. This suits equipment that appears on the network once powered. *On* means exactly `on`. You can also type another state. |
| **Wait time (seconds)** | With an indicator, the longest the blueprint waits for it. Without one, a fixed pause after the switch turns on. If the time runs out, the activity carries on anyway. |
| **While powering up** | Optional actions that run only when the master switch had to be turned on, for example an announcement on a smart speaker. |

> Pick an indicator that is **powered by the master switch**. A device that is always on your network is "available" immediately, so the blueprint wouldn't wait at all. Also leave this on *Available* rather than *On* if the indicator is something you power on later in the same activity. It would wait for the full time.

### Already-on check

| Field | What it does |
|---|---|
| **Skip power-on if the device already reports it is on** | Optional, off by default. For the Display, Source and Intermediate devices that have a **Device** but no **Ready indicator**, the device's own entity is checked. If it reads anything other than `off`, `standby`, `unavailable` or `unknown`, the power-on step is skipped. A **Ready indicator**, when set, always takes priority. |

This only looks at entities whose state shows power: media players, switches, remotes, lights, input booleans and binary sensors. Other entity types (a button, for example) are ignored, so their power-on step still runs. Turn it on if two of your activities share a display or other device and you power it with an IR toggle or other command that would switch an already-on device off. Infrared integrations only *assume* their state, so a real sensor set as the **Ready indicator** is more reliable.

### Display, Source, Intermediate device 1 and Intermediate device 2

These four sections have the same fields. They are for your display (TV or projector), your source (Fire TV, Blu-ray and so on) and up to two devices in between (an AV receiver, a switcher). They run **at the same time**, and each follows its own steps.

| Field | What it does |
|---|---|
| **Device** | The device to power on, usually its media player. Used only if there is no custom power-on action. |
| **Custom power-on action** | Optional. Use *+ Add action* to power the device on your own way, for example a Wake-on-LAN button, an IR command or a remote command. Replaces the standard turn-on. |
| **Ready indicator** | Optional, and often the same entity as the device. If it is already ready, the power-on step is skipped. Leave empty to use a fixed wait. |
| **Ready when the indicator is** | *On*, *Available*, or another state you type. |
| **Wait time (seconds)** | The longest to wait for the indicator, or a fixed pause if there is no indicator. Only used if you set an input below. |
| **Input / source name** | Optional. The exact name from the device's source list, for example `HDMI 2`. Works with media players. See below. |
| **Custom input action** | Optional. Use *+ Add action* for anything the source name can't do, such as an IR input command or a remote **Home** button press. Replaces the source name. |

**What each device does, in order:**

1. If a ready indicator is set and it already reads ready, the device is not powered on again. With no indicator, and the [Already-on check](#already-on-check) turned on, the device's own state is used instead.
2. Otherwise it is powered on (custom action if you set one, otherwise the standard turn-on for the device).
3. If you haven't set an input source name or a custom input action, the device is finished here.
4. It waits until the indicator is ready, or for the fixed time.
5. If you have changed the selector in the meantime, it stops here. See [Things worth knowing](#things-worth-knowing).
6. It selects the input (custom action if you set one, otherwise the source name).

**Use a discrete power-on command, not a toggle.** Most remotes have a single Power button that *toggles*: sent when the device is already on, it switches the device off. Many devices also have separate, discrete Power On and Power Off codes that the normal remote never shows. For IR devices, look for them in the manufacturer's code list or a database such as the IRDB, and teach them to your IR blaster. Some Home Assistant integrations already use them: the LG and Samsung infrared integrations' `media_player.turn_on` and `media_player.turn_off` send the TV's own discrete On and Off codes. If a toggle is all you have:

- Always set a **Ready indicator** for that device, so the power-on step is skipped when the device is already on. This matters most when two activities share a display, because moving from one to the other would otherwise send the toggle to a TV that is already on, and switch it off.
- The indicator can be anything that reads *On* when the device is on: a power monitoring plug's sensor, a ping or `device_tracker` entity, the device's own media player, or an `input_boolean` helper that your own power actions set. An infrared integration's media player is only an assumed state, so a real sensor is more reliable.
- With no ready indicator, the custom power-on action is sent every time the activity starts, unless you turn on the [Already-on check](#already-on-check), which uses the device's own entity state instead.

**Finding a source name:** in **Developer tools > States**, find the media player and look at the `source_list` attribute. Copy the name exactly, including capital letters and spaces.

**Giving a device a moment after it reports ready:** some devices say they are ready slightly before they will accept a command. Add a **Delay** action of a few seconds at the start of the *Custom input action*, then the command itself.

### Other devices

Anything else that should happen as the activity starts. Use it to turn on subwoofers that have their own power switches, open or close a projector screen with **Cover > Open** or **Cover > Close**, or turn off a second display that isn't used in this activity (the projector during a TV activity, for example).

| Field | What it does |
|---|---|
| **Other actions** | Use *+ Add action* for as many actions as you need. They run at the same time as the devices above. |

If a device may already be off when the activity starts, wrap its action in an **If-then** with a state condition on that device. A command sent to a device that can't answer, such as a projector in standby, can cause an error that ends the whole run.

### Lights and drapes

Sets the room for this activity.

| Field | What it does |
|---|---|
| **Always run** | Actions that run whatever the sun is doing. |
| **Also run when the sun is up** | Actions that run only when the sun is above the horizon. |
| **Also run when the sun is down** | Actions that run only when the sun is below the horizon. This includes the hours before sunrise. |
| **When to run the lights and drapes actions** | *Straight away* runs them alongside the power-on, so the room changes while the equipment wakes up. *At the end* waits until everything above is ready. |

The *always* actions run first, then the sun-up or sun-down actions. A scene or script can be run with **Scene > Turn on** or **Script > Turn on**.

### When leaving this activity

Tidies up after this activity when the selector moves away from it, to another activity or to Off. Without it, a streamer that was playing a show carries on in the background, perhaps through several episodes, after you have switched to something else.

| Field | What it does |
|---|---|
| **Leaving actions** | Use *+ Add action* for whatever suits each device this activity used. |

Pick the action that suits the device:

- **Media player > Pause** for most streamers and media players.
- **Home**, sent with *Remote > Send command* or the device's own action, where pause is a toggle. On a Roku, for example, pausing something that is already paused would start it playing again.
- **Media player > Stop** for a CD or disc player, if you'd rather it stopped than paused.

Points to know:

- There is nothing else to set up. The blueprint reads the selector and this activity's option from the **Start when** trigger, so that trigger must be a **State** trigger with **To** set.
- The leaving actions run at the same time as the next activity starts.
- If the next activity uses the same device, that device receives the leaving actions too. Moving from Netflix to Prime Video on the same Fire TV, a pause on the way out doesn't matter. Choose actions that are harmless in that case.
- When you leave to Off, these actions run alongside the [Off Activity](off-activity-blueprint.md) automation.
- If you leave this section empty, nothing extra happens. The automation still shows a short run in its traces each time you leave the activity, which you can ignore.

---

## How a run works

1. **System power.** If a master switch is set and off, it is turned on and the blueprint waits for the ready indicator or the fixed time.
2. **Devices, in parallel.** The display, source, both intermediate devices, the *Other devices* actions and (if you chose *Straight away*) the lights and drapes actions all start together. Each device powers on, waits for its own ready state and then selects its input.
3. **Lights and drapes.** If you chose *At the end*, they run once the steps above have finished.
4. **Leaving.** Later, when the selector moves away from this activity, the *When leaving this activity* actions run. Nothing else in the blueprint runs at that point.

The automation uses **restart** mode. If the same activity is selected again while it is still running, the run starts over. Leaving the activity while it is still starting also stops the start run, and the leaving actions run instead.

---

## Example: Watch TV

An example for a cinema room where a TV is shown through an AV receiver. Your entities and actions will differ.

| Section | Setting |
|---|---|
| Activity Source Selector | State trigger on *Cinema Source Selected*, **To** *TV* |
| System power | Master switch: the cinema system socket. Indicator: the AV receiver, ready when *Available*, wait 60 s. While powering up: an announcement on a smart speaker. |
| Display | Custom power-on action: press the TV's Wake-on-LAN button. Ready indicator: the TV media player, ready when *On*. Custom input action: send the **Home** button to the TV. |
| Source | Not used. |
| Intermediate device 1 | Device and ready indicator: the AV receiver, ready when *On*. Custom input action: select the receiver's TV audio source. |
| Other devices | Turn on the subwoofer sockets. Turn off the projector only if its status reads *on* (an **If-then** block). |
| Lights and drapes | Always run: run the *lounge in cinema* script. When the sun is up: open the drapes. |
| When leaving this activity | Not needed: live TV doesn't need pausing. In a *Watch Fire TV* activity you would add *Media player > Pause* on the Fire TV. |

---

## Creating the other activities

Once one activity works:

1. Open its automation and use **three-dot menu > Duplicate**.
2. Change the name and the trigger's **To** option.
3. Change only what differs: the source device or input, for example.
4. Save, and test it.

To switch off the system, use the companion [WHARP - Off Activity](off-activity-blueprint.md) blueprint with the selector's **Off** option.

---

## Things worth knowing

- **Changing activity mid-start.** If you change the selector while an activity is still starting (to Off, or straight to another activity), the older run stops before it sends any more inputs or runs any end-of-run lights. Power-on commands that were already sent are not undone. Turning devices off is the job of the new activity or the Off activity.
- **Timeouts carry on.** If a ready indicator never reaches its ready state, the blueprint waits for the wait time, then carries on and sends the input anyway.
- **An action that fails stops the run.** If one action gives an error, for example a projector that doesn't answer, the automation shows the error in its trace. Wrap actions that may fail in an **If-then**.
- **Empty devices are skipped.** A device with no input source and no custom input action is powered on, then left alone. Blank sections do nothing.
- **Key presses go to the new device straight away.** Because the selector changes first, the WHARP remote router may send keys to the new source while it is still powering up.
- **Tidying up is done by the activity you leave.** Each activity pauses or stops its own devices in *When leaving this activity*, so you don't need to add "pause everything else" to every activity.
- **Several rooms.** Use a separate selector helper for each room, and choose that room's helper in each activity's trigger.

---

## Troubleshooting

Open **Settings > Automations & scenes**, select the activity, then **Traces**. The trace shows each step and what it decided.

| Problem | Likely cause and fix |
|---|---|
| Nothing happens when the selector changes | The trigger's **To** option doesn't match the option you selected. Check the automation is turned on, and that the trigger is a **State** trigger on your selector helper. |
| A TV switches *off* when I change from one activity to another | The custom power-on action is an IR toggle, and the TV was already on. Use a discrete Power On code, set a **Ready indicator** that reads *On* when the TV is on, or turn on the **Already-on check**, so the power-on step is skipped. See [Use a discrete power-on command](#display-source-intermediate-device-1-and-intermediate-device-2). |
| A device powers on but never gets its input | The device reports ready before it accepts commands. Add a **Delay** action at the start of its *Custom input action*. Also check the ready indicator and the **Ready when** state. |
| The trace ends at a condition with a red cross | That device had nothing to do (no input set), or you changed the selector and the run stopped on purpose. |
| The run ends with an error | One of your actions failed. The trace shows which. Wrap it in an **If-then** if the device might not be able to answer. |
| The master step doesn't wait | The ready indicator is always available, even without power. Choose a device that is powered by the master switch. |
| The master step waits for the full time | You chose *On* for a device that isn't turned on until later in the run. Choose *Available*, or a different indicator. |
| Source name doesn't work | The name must match `source_list` exactly and the device must be a media player. For anything else, use a *Custom input action*. |
| The leaving actions don't run | The section only works when the **Start when** trigger is a **State** trigger on the selector with **To** set to this activity's option. Check the trace of this activity's automation after leaving it. |
| A device starts playing again when I leave | Its pause command is a toggle, and it was already paused. Use a **Home** or **Stop** command instead. |
| An old scene stopped running | Scene and script drop-downs were replaced by action lists. Add **Script > Turn on** or **Scene > Turn on** to the lights and drapes section instead. |
