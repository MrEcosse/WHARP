# Writing your own Activity Scripts

Your "Watch" Activities ("Watch TV", "Watch Blu-ray", "Watch Fire TV"...)
are Home Assistant scripts you write yourself - and, per the
recommendation below, normally just *one* script covering all of them,
selected via a `source` field, rather than a separate script each. There's
no WHARP blueprint for this part, deliberately: unlike the key-routing
table, every home's equipment graph is genuinely different (a TV vs. a
projector, a receiver vs. a soundbar, drapes, lighting, wake-on-LAN vs.
smart plugs...), so a one-size-fits-all set of blueprint inputs would end
up either too rigid to be useful or so open-ended it's just YAML again
with extra steps.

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

**Recommendation: write one script covering every activity**, selected
via a `source` field, rather than a separate script per activity. Most
activities in a given room share the bulk of their power-up sequence
(same master switch, same displays, same drapes/lighting), so one script
branching on `source` is far less to maintain than several near-identical
copies - and it means the WHARP routing blueprint's Power key can start
*any* activity by default (its optional **Default source** input, see
below), not just whichever one has its own dedicated script.

### A naming trap to watch for

Your `source` field's options should be your **Activity Names** - the
same free-text strings you use as keys in the WHARP routing table (e.g.
`Watch Fire TV`, `Watch Blu-ray`). You choose those names; they mean
whatever you want them to mean to you and the routing table.

Your amp/receiver's **own input names are a separate vocabulary you don't
control** - fixed by the manufacturer, or by however you've labelled its
inputs on the device itself (`Media Player`, `Game`, `BD/DVD`...). There
is no reason these two strings should match, and usually they won't -
"Watch Fire TV" is not itself a valid amp input.

So don't pass the Activity Name straight into `media_player.select_source`
on the amp. Translate it first, with an explicit lookup table right at
the top of the script - see the `activity_source_map` in the template
below. Anything with a real mapping gets translated; anything without one
falls back to using the Activity Name as-is (handy for a display whose
own source names happen to already match, or where you've renamed the
amp's own inputs to match your Activity Names for exactly this reason).

## Template

This is a genericised version of that pattern - copy it, rename the
fields/entities, and delete whatever stages you don't need (a simpler
setup might not need stage 1 at all, or might only have one device to
wait for in stage 3).

```yaml
alias: Cinema Activities
description: >-
  Powers up the room and selects one of several sources.
mode: single
fields:
  source:
    name: Source
    description: >-
      Which Activity to start - these are YOUR names, and must match the
      keys in your WHARP routing table exactly (case-insensitive).
    required: true
    selector:
      select:
        options:
          - Watch Fire TV
          - Watch Blu-ray
          - Watch TV Audio

sequence:
  # ---------------------------------------------------------------------
  # Stage 0: translate the Activity Name into whatever your amp's OWN
  # input names actually are - these are two different vocabularies (see
  # "A naming trap to watch for" above). Add one line per activity that
  # needs translating; anything not listed here falls back to using the
  # Activity Name unchanged, via the .get(source, source) default.
  # ---------------------------------------------------------------------
  - variables:
      activity_source_map:
        Watch Fire TV: "Media Player"
        Watch Blu-ray: "BD/DVD"
        # "Watch TV Audio" deliberately omitted - the amp's own input for
        # this one is already called "TV Audio", so it needs no mapping.
      amp_input: "{{ activity_source_map.get(source, source) }}"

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
              source: "{{ amp_input }}"   # the amp's OWN input name, not the Activity Name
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
      option: "{{ source }}"   # the Activity Name itself - already matches your routing table
```

## Notes from a real example

- A "Cinema TV" script handling TV Audio, Fire TV and Blu-ray via a
  `source` field, with an `activity_source_map` translating each Activity
  Name to the amp's real input name, is a real example this whole pattern
  (and the recommendation above) is drawn from.
- `continue_on_timeout: false` on a `wait_template` is usually what you
  want for anything later stages depend on - better to stop with a clear
  timeout than silently continue against a device that isn't actually
  ready.
- The WHARP routing blueprint's Power key can pass a **Default source**
  straight into your startup activity script when it starts the system
  from off (an optional blueprint input) - so a single multi-source
  script like the one above can still be your default activity, without
  needing a separate script just for the no-source case.
- You also need to create a separate **power off** script (used by the Blueprint's Power key when the
  system is on) to turn things off, and set the
  Current Activity helper back to your Off state.
