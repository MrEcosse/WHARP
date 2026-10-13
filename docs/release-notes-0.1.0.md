# WHARP 0.1.0

The first feature release after 0.0.1. WHARP now has a complete, blueprint-driven way to set up a Harmony-style activity system in Home Assistant without writing scripts.

## Highlights

- **Activities are driven by one selector.** A single Activity Selector (a Dropdown helper) says what is running. Changing it starts the activity, and anything can change it: the remote, a touch panel, a dashboard or a voice assistant.
- **WHARP - Start Activity blueprint.** One automation per activity. Powers on a master switch, then the display, source and two intermediate devices in parallel, each with its own ready check. Includes *Other devices* actions and *Lights and drapes* actions that can depend on whether the sun is up or down.
- **WHARP - Off Activity blueprint.** Turns the system off when the selector changes to Off. Guided sections for the display, source, AV equipment, other devices, lights and drapes, then a final *System power* step that waits for a delay you choose before cutting power.
- **WHARP AV Remote Router.** One automation per remote. Power and optional activity keys change the selector, volume and mute can punch through to your amplifier, and every other key goes to the Device Mapper for the running activity. Number keys can select an activity from standby.
- **Device Mappers.** Thirteen ready-made mappers that turn WHARP key names into commands for your device's Home Assistant integration:
  Android TV (Remote), Apple TV, Disc player (remote entity), Fire TV / Android TV (ADB, with optional fast D-pad), Hisense VIDAA, LG webOS, Roku, Samsung Smart TV, Sky, Sonos, TV (remote entity, for IR), WiiM (HACS) and WiiM (official).
- **New documentation.** Guides for the Start Activity blueprint, the Router and the Device Mappers, including how to create and submit a new Device Mapper.

## Good to know

- Home Assistant **2024.10 or newer** is required for the blueprints.
- If you used an earlier version of the router, replace it with the new `wharp_av_remote_router.yaml`. The old router, which ran start and off scripts directly, has been removed.
- Activity scripts written by hand are no longer the recommended approach. Use the Start and Off Activity blueprints instead.
- Home Assistant must have a working integration for each device. WHARP does not control equipment on its own.

## Upgrading

1. In Home Assistant, re-import each WHARP blueprint (**Settings > Automations & scenes > Blueprints**, three-dot menu, **Re-import blueprint**).
2. Create the Activity Selector helper if you don't have one.
3. Create Start and Off Activity automations, one Device Mapper script per device, and a Router automation.
4. ESPHome users can keep `ref: main`, or pin to `ref: v0.1.0` for a stable version.
