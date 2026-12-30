# WHARP 0.9.0 (pre-release)

The first public release. One setup in Home Assistant, used from a handheld remote, a phone dashboard, a wall panel, a music display or your voice. It is a pre-release so that it can be tried on more equipment before 1.0, so expect some changes.

## Highlights

- **Software remotes.** The new **WHARP - Send Key** script blueprint presses any WHARP key from software. Give the Router a *Software remote name* and a key press from a dashboard, an automation, a Tessera wall panel or a MASS display is handled exactly like one from the handheld remote. The Router no longer needs a physical remote at all.
- **WHARP Dashboard Cards.** Seven cards that join into one on-screen remote: head, D-pad, transport, volume and channel, number pad, spare keys and activities. They install from the Home Assistant Marketplace, from their [own repository](https://github.com/MrEcosse/WHARP-Dashboard-Cards).
- **Tessera and MASS.** The [Tessera AV wall panel controls](https://github.com/MrEcosse/Tessera-Plugin-AV-Wall-Panel-Controls) and the [MASS](https://github.com/MrEcosse/MASS) Sources page both work as WHARP remotes through Send Key.
- **Voice.** The new **WHARP - Voice Assist** script blueprint asks a question on an Assist satellite and selects the activity you name. Point the remote's microphone key at it with the Router's *Keys that run a script* slots.
- **Four new Device Mappers**, making seventeen: **Sony Bravia** (`braviatv`), **LG** and **Samsung infrared** TVs (`lg_infrared`, `samsung_infrared`), whose buttons are found automatically, and **Music Assistant**, so transport keys go through Music Assistant's queue rather than the speaker underneath.
- **IR.** IR learn and receive, 12 IR key slots that turn learned-IR remote buttons into normal WHARP key presses, and an optional [stand-alone IR transceiver](wharp_ir_transceiver.md) board for equipment the WHARP board can't reach.
- **RF.** An optional CC1101 433 MHz radio: learn and send fixed-code RF for blinds, drapes and projector screens, with Dooya blind support and two learnable covers. See [Using RF](using-rf.md).

## Other changes

- **Router:** key translations for any key, for example the G23 Pro's F1 to F4 as the colour keys; *Keys that run a script*, handled in Home Assistant and not passed to the device; a software `0` key is no longer dropped.
- **Start Activity:** an opt-in *Already-on check* that uses each device's real power state where it is known, and *When leaving this activity* actions, such as pausing the source.
- **Generic TV and Disc player mappers:** separate Power On and Power Off commands, with optional power-state tracking so a toggle-only power code isn't sent twice.
- **Documentation:** a step-by-step [installation guide](installation.md) that starts with testing before you buy hardware, a [key names](key-names.md) reference, the G20S Pro and G23 Pro in [Remotes known to work](remotes-known-to-work.md), and new guides for software remotes, dashboard cards, voice, IR and RF.
- New WHARP logo and images.

## Good to know

- **Fallback hotspot.** `wharp-core.yaml` no longer sets up a fallback hotspot with a shared password. Your own device YAML now supplies `wifi: ap:` and `captive_portal:`. A device created with ESPHome Builder's wizard already has both, with its own password, so there's nothing to do. If you started from `examples/my-device.yaml`, add the `ap:` and `captive_portal:` lines from the current example and put a `wharp_ap_password` in your `secrets.yaml`. A `wharp_ap_password` substitution is no longer used.
- Home Assistant **2024.10 or newer** is required for the blueprints. Voice Assist needs **2025.7**, Music Assistant **2025.1**, and the dashboard cards from the Marketplace **2026.11**.
- Device Mappers marked with an asterisk in the [Device Mappers](device-mappers.md) list haven't been tested on real equipment yet. Please report how they work for you.
- Home Assistant still needs a working integration for each device. WHARP does not control equipment on its own.

## Upgrading from 0.1.0

1. In Home Assistant, re-import each WHARP blueprint (**Settings > Automations & scenes > Blueprints**, three-dot menu, **Re-import blueprint**), and import the new ones you want.
2. Check your device YAML against the fallback hotspot note above, then install it so the device picks up the new packages.
3. ESPHome users can keep `ref: main`, or pin to `ref: v0.9.0`.
