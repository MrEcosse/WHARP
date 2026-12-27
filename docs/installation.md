# Installing WHARP

**You can set up and test WHARP before you buy any hardware for it.** Steps 1 to 6 need only Home Assistant and the AV equipment you already have. A remote on your dashboard stands in for the handheld one, and its keys take the same route through WHARP. If you like what you see, buy the remote and receiver and add them in Step 7. Nothing you have set up needs to be redone.

| | Steps | What you need |
|---|---|---|
| **Set up and test** | 1 to 6 | Home Assistant and your existing equipment |
| **Add the handheld remote** | 7 | An Air Mouse remote and an ESP32 board, from around $25 in total |
| **Add more** | 8 | Optional: touch panels, IR, RF and voice |

Already have your remote and board? Follow the same order, or do Step 7 first if you prefer.

---

## Before you start

- **Every device you want to control needs a working Home Assistant integration.** Check that you can control each one from Home Assistant before you begin. WHARP sends commands through these integrations and does not control equipment on its own.
- **Equipment that only has an IR remote** needs an IR transmitter that Home Assistant can use. If you don't have one, leave that equipment until you have [added IR](using-ir.md), and set up the rest first.
- **Start small.** Set up one room with one or two activities and get those working. Adding more later is quick.

---

## Set up and test

### Step 1: Create the Activity Selector

Create the [Activity Selector](activity-input-select.md), a Dropdown helper with an option for each activity and one for Off. Everything else in WHARP refers to it.

### Step 2: Create your activities

Use the [Start Activity Blueprint](start-activity-blueprint.md) once for each activity, to turn on the right devices and select their inputs. Then use the [Off Activity Blueprint](off-activity-blueprint.md) once, to set what happens when the system is turned off.

**Check it:** change the Activity Selector in Home Assistant. Your equipment should start, change over and turn off.

### Step 3: Create your Device Mappers

Create a [Device Mapper](device-mappers.md) for each device you want to control with the remote's keys.

### Step 4: Create the Router

Create the [Router](av-remote-router.md), which sends each key press to the right Device Mapper. If you have no handheld remote yet, leave **Remote** empty and fill in **Software remote name**, for example `Cinema Remote`.

### Step 5: Put a remote on your dashboard

Create the room's [Send Key script](software-remote.md#set-it-up), with its **Default remote name** set to the name you gave the Router. Then add the [dashboard cards](dashboard-cards.md#set-it-up).

![A WHARP remote on a Home Assistant dashboard](../assets/dashboard-remote-horizontal.png)

### Step 6: Test everything

Use the dashboard remote as you would a real one:

| Try this | If it doesn't work |
|---|---|
| Press **Power**, or choose an activity. The equipment starts and the activity's name appears on the remote. | [Router](av-remote-router.md#troubleshooting) or [Start Activity](start-activity-blueprint.md) |
| Move around a menu with the D-pad, then press **OK** and **Back**. | The activity's [Device Mapper](device-mappers.md) |
| Play, pause and skip. | The activity's [Device Mapper](device-mappers.md) |
| Change the volume, and hold the key down. | [Router](av-remote-router.md#troubleshooting) |
| Change to another activity and try the keys again. They should now control the new device. | [Router](av-remote-router.md#troubleshooting) |
| Turn everything off. | [Off Activity](off-activity-blueprint.md) |

Once this works, so does everything from the Router onwards. The only parts left to test are the handheld remote and its receiver.

---

## Add the handheld remote

### Step 7: Set up the receiver

1. Choose a remote. See [remotes known to work](remotes-known-to-work.md), and [what you will need](../README.md#what-you-will-need) for the other parts.
2. [Set up the ESP32 board](initial-install.md) in ESPHome, plug in the remote's dongle, and check that key presses appear in Home Assistant.
3. Open your Router and choose the remote's *Key Pressed* entity in **Remote**. Leave the **Software remote name** as it is, and the dashboard remote carries on working alongside the handheld one.
4. If your remote has spare buttons, you can use them to start activities. See [Activity keys](av-remote-router.md#activity-keys-optional).

---

## Add more

### Step 8: Optional extras

- **[Tessera touch panels](software-remote.md#tessera-wall-panels)** and **[MASS displays](software-remote.md#mass-displays)** use the Send Key script you made in Step 5.
- **[Voice Assist](voice-assist.md)** lets you choose an activity by speaking.
- **[IR](using-ir.md)** controls equipment that has no other integration.
- **[RF](using-rf.md)** controls blinds, drapes and projector screens.

For another room, repeat the steps with its own Activity Selector, Router and Send Key script.
