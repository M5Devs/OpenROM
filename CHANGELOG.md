# Changelog

All notable changes to OpenROM are documented in this file.

## v4.1.1 — 2026-12-02

### Fixed
- **CSO/ZSO on PSP/PS Vita Adrenaline**: force `--block=2048` when producing CSO/ZSO images so they load correctly on Adrenaline hardware. (#201)
- **BIN/CUE merging**: preserve each track's `INDEX` offsets when merging multi-BIN CUE sheets, keeping the merged cue sheets valid. Thanks @jayhemnani9910. (#202)

### Chores / CI
- Dependency updates: `file_picker` 13.4.1, `window_manager` 0.7.1, and GitHub Actions bumps (`actions/checkout` v7, `actions/upload-pages-artifact` v5).
- CI: Quality Gate now runs on Flutter 3.50.1 (Dart 3.14) with the GTK/X11 headers required by `window_manager`'s native asset build.
