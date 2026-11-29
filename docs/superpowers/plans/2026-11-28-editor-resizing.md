# macOS editor resizing implementation plan

> Execute inline using superpowers:executing-plans; verify before release.

**Goal:** Resize Essential Sampler in Logic Pro AU and macOS VST3; publish a patch release and install both formats locally.
**Architecture:** Keep the editor's 1280 × 860 logical coordinate system while scaling its Cocoa frame. Advertise AU autoresizing and VST3 resize support. A bottom-right drag grip requests resizing through each host adapter. Keep plugin IDs and DSP unchanged.
**Tech stack:** Objective-C++, AppKit, AUv2, VST3, shell/Python packaging.
**Spec:** User request in this chat, 2026-11-28.

## Constraints and review focus
- Preserve AU/VST3 identity and state compatibility; macOS arm64 27+.
- Native fields and custom hit testing must agree after scaling.
- AU child must follow host resizing and publish plugin-initiated frame changes.
- VST3 requests must go through IPlugFrame and tolerate refusal/detachment.
- Invalid/zero dimensions must not corrupt editor geometry.
- Windows remains fixed-size; this is a macOS patch.

## Task 1 — resize and regressions
- [x] Add failing AU host, VST3 host and Cocoa scale/hit tests; run against 0.7.0.
- [x] Add fixed logical bounds, resize grip/callback and limits (768 × 516 through 2560 × 1720).
- [x] Wire AU autoresizing, VST3 host negotiation and standalone resizable window.
- [x] Build and run scripts/test.sh; inspect rendered minimum/default/large UI.
- [x] Independently review the diff and fix material findings.

## Task 2 — release and installation
- [x] Bump version to 0.7.1, build number 12; update release documentation.
- [x] Package signed AU/VST3/app archives and checksums.
- [x] Commit, push and publish v0.7.1 on GitHub when authentication is available.
- [x] Back up/update ~/Dev/HasioLoop; install AU and VST3 using existing installer.
- [x] Run AU validation and verify installed versions/signatures; test Logic if available.

Verification: full macOS suite green; independent reviewer found no Critical/Important issues. Targeted installed AU validation passed (0.7.1). Logic opened 0.7.1; automated drag unavailable, so live Logic resize remains unverified.

Release v0.7.1 published. Follow-up: Windows build and seven CTest suites passed, but installed-package smoke still referenced the old 0.7.0 directory; corrected its release version and reran CI. No plugin binary changes.
