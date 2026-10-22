# README.md - add to the packages table
| `packages/wharp-rf.yaml` | Optional. A CC1101 433 MHz radio: learn and send fixed-code RF signals for blinds, drapes and screens. |
| `packages/wharp-rf-dooya.yaml` | Optional (needs wharp-rf.yaml). Dooya blind support for the community Dooya RF Covers integration. |
# README.md - docs table
| `docs/using-rf.md` | Adding a CC1101 for 433 MHz blinds, drapes and screens. |
# examples/my-device.yaml - after the wharp_ir_keys block
  # RF (433 MHz) for blinds, drapes and screens. Needs a CC1101 module - see
  # docs/using-rf.md. wharp_rf_dooya also needs wharp_rf above it.
  # wharp_rf:
  #   url: https://github.com/MrEcosse/WHARP
  #   ref: main
  #   files: [packages/wharp-rf.yaml]
  #   refresh: 1d
  # wharp_rf_dooya:
  #   url: https://github.com/MrEcosse/WHARP
  #   ref: main
  #   files: [packages/wharp-rf-dooya.yaml]
  #   refresh: 1d
