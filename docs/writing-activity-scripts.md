# Writing your own Activity Scripts

Each Activity ("Watch TV", "Watch Blu-ray", "Watch Fire TV"...) is a Home
Assistant script you write yourself. There's no WHARP blueprint for this
part, deliberately: unlike the key-routing table, every home's equipment
graph is genuinely different (a TV vs. a projector, a receiver vs. a
soundbar, drapes, lighting, wake-on-LAN vs. smart plugs...), so a
one-size-fits-all set of blueprint inputs would end up either too rigid
to be useful or so open-ended it's just YAML again with extra steps.

What *does* generalise is the shape of the script - a four-stage pattern
that most whole-room "turn everything on and get it ready" scripts end up
following, whatever the actual gear is:

1. **Master power gate** - if everything depends on one switch/socket
   being on, check it, turn it on if needed, and wait until the system
   has actually settled before doing anything else.
2. **Power up equipment, in parallel** - everything that doesn't depend
   on anything else (displays, subwoofers, drapes, the amp) can happen
   at the same time rather than one after another.
3. **Select sources, in parallel, each gated on that device being ready**
   - a freshly-powered-on display/amp often can't accept a source-select
     command instantly; wait for it to report "on" first, per device.
4. **Finalise the activity** - update the Current Activity helper (see
   the main README) so the WHARP routing blueprint knows where to send
   key presses, plus anything else specific to the activity (navigating
   a wall panel to the right dashboard, etc).

## Template

This is a genericised version of that pattern - copy it, rename the
fields/entities, and delete whatever stages you don't need (a simpler
setup might not need stage 1 at all, or might only have one device to
wait for in stage 3).

```yaml
alias: Watch <Activity Name>
description: >-
  Powers up <describe the equipment involved> and selects <source>.
mode: single
fields:
  source:
    name: Source
    description: Which input/device to select, if this activity covers more than one
    required: false
    selector:
      select:
        options:
          - Option A
          - Option B

sequence:
  # ---------------------------------------------------------------------
  # Stage 1: master power gate (delete if you don't have one)
  # ---------------------------------------------------------------------
  - if:
      - condition: state
        entity_id: switch.master_power_switch
        state: "off"
    then:
      - action: switch.turn_on
        target:
          entity_id: switch.master_power_switch
      # Wait for something that reliably indicates the system has
      # actually come up, not just that the switch flipped - e.g. an amp
      # leaving "unavailable". continue_on_timeout: false means the
      # script stops here (rather than ploughing on into stage 2) if it
      # never settles, which is usually what you want.
      - wait_template: "{{ not is_state('media_player.main_amp', 'unavailable') }}"
        timeout:
          minutes: 3
        continue_on_timeout: false

  # ---------------------------------------------------------------------
  # Stage 2: power up equipment - everything independent happens together
  # ---------------------------------------------------------------------
  - parallel:
      - sequence:
          - condition: state
            entity_id: media_player.tv
            state: ["off", "unavailable"]
          - action: button.press
            target:
              entity_id: button.tv_wake_on_lan
      - sequence:
          - if:
              - condition: sun
                after: sunset
            then:
              - action: cover.close_cover
                target:
                  entity_id: cover.drapes
            else:
              - action: cover.open_cover
                target:
                  entity_id: cover.drapes
      - sequence:
          - action: switch.turn_on
            target:
              entity_id: switch.subwoofer
      - sequence:
          - if:
              - condition: state
                entity_id: media_player.main_amp
                state: "on"
            then: []
            else:
              - action: media_player.turn_on
                target:
                  entity_id: media_player.main_amp

  # ---------------------------------------------------------------------
  # Stage 3: select sources - each branch waits for ITS OWN device to be
  # ready before touching it, so a slow-to-boot amp doesn't hold up a
  # fast TV, or vice versa.
  # ---------------------------------------------------------------------
  - parallel:
      - sequence:
          - wait_template: "{{ is_state('media_player.main_amp', 'on') }}"
            timeout:
              seconds: 30
            continue_on_timeout: false
          - action: media_player.select_source
            target:
              entity_id: media_player.main_amp
            data:
              source: "{{ source }}"
      - sequence:
          - wait_template: "{{ is_state('media_player.tv', 'on') }}"
            timeout:
              seconds: 30
            continue_on_timeout: false
          - action: media_player.select_source
            target:
              entity_id: media_player.tv
            data:
              source: "Cinema Input"

  # ---------------------------------------------------------------------
  # Stage 4: finalise - tell WHARP's routing blueprint which activity is
  # now active. This is the one step every activity script needs, no
  # matter how simple or complex the rest of it is.
  # ---------------------------------------------------------------------
  - action: input_select.select_option
    target:
      entity_id: input_select.av_source
    data:
      option: "Watch <Activity Name>"   # must match a key in your routing table
```

## Notes from a real example

- It's fine - good, even - for a single script to cover more than one
  related source (a "Cinema TV" script handling TV Audio, Fire TV and
  Blu-ray, chosen via a `source` field, is a real example this pattern is
  drawn from) rather than a separate script per source, if they share
  most of their power-up sequence. Branch on `source` in stage 3/4 rather
  than duplicating the whole script.
- `continue_on_timeout: false` on a `wait_template` is usually what you
  want for anything later stages depend on - better to stop with a clear
  timeout than silently continue against a device that isn't actually
  ready.
- The WHARP routing blueprint's Power key can pass a **Default source**
  straight into your startup activity script when it starts the system
  from off (an optional blueprint input) - so a single multi-source
  script like the one above can still be your default activity, without
  needing a separate script just for the no-source case.
- Your **power off** script (used by the Blueprint's Power key when the
  system is on) is the mirror image: turn things off, and set the
  Current Activity helper back to your Off state.
