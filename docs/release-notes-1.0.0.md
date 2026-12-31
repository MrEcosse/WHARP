# WHARP 1.0.0

WHARP 1.0 is the 0.9.0 pre-release, confirmed on real hardware now that the repository is public, plus a few finishing touches. For everything that is new since 0.1.0, see the [0.9.0 release notes](release-notes-0.9.0.md).

## Changes since 0.9.0

- **Getting help.** Issue forms for a problem, a remote, a Device Mapper and an idea, and GitHub Discussions for questions and sharing set-ups. The [remotes](remotes-known-to-work.md) and [Device Mappers](device-mappers.md) pages link straight to the matching form.
- **Updating.** The README explains how receivers get new WHARP versions, why ESPHome can keep a saved copy for up to a day, and how to pin a release with `ref:`.
- **Blueprints.** The Router, Start Activity, Off Activity and Voice Assist blueprints now include `source_url`, so **Re-import blueprint** works for them too.
- **Dashboard cards** 1.0.0, from their [own repository](https://github.com/MrEcosse/WHARP-Dashboard-Cards).
- README badges.

## Upgrading from 0.9.0

- **Receivers:** nothing to do. The ESPHome packages are unchanged, so the **WHARP Build** sensor stays at `2026-12-30-13-40`. If you pinned `ref: v0.9.0`, you can move to `ref: v1.0.0`.
- **Blueprints:** the four above were imported without `source_url`, so **Re-import blueprint** isn't offered for copies imported before this release. Import them once more from their Import links, overwriting the existing ones. Your automations and scripts keep their settings.
- **Dashboard cards:** update from **Settings > Updates**.

## Upgrading from 0.1.0

Follow [Upgrading from 0.1.0](release-notes-0.9.0.md#upgrading-from-010) in the 0.9.0 release notes.
