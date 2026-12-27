## Creating the Current Activity helper

*Step 1 of the [installation guide](installation.md) · Next: [Start Activity](start-activity-blueprint.md)*

WHARP Activities are triggered by a change in a designated ``Input Select``. This is an ordinary Home Assistant **helper**
you create once yourself - WHARP doesn't create it for you.

1. Go to **Settings → Devices & Services → Helpers → + Create Helper → Dropdown**.
2. Give it a name, e.g. `WHARP Activity Selector` (this creates `input_select.wharp_activity_selector`).
3. Add one option for **Off**, plus one option per activity - using friendly names that you'll also enter in the Router (e.g. `Watch Apple TV`, `Watch Kodi`, `Watch Fire TV`, `Listen to Sonos`). Treat these names as identifiers: the Router and Device Mappers match them exactly, capital letters and spaces included, so renaming an option means updating the blueprints that refer to it. (The Off option is the one exception and ignores case.)

   This selector is the single source of truth for what is on. Remotes, dashboards and screens should change it rather than switching equipment themselves, so they all stay in step.
4. Save it.

You will reference both the Input Select and the Activity names later in the other Blueprints.

![Activity Selector](../assets/activity-selector.png)