# Sprint 7 - Version update

**Planned period:** 7 - 13 Dec 2026. Adapted to eight sprints and translated into English on 6 November 2026.

## Objective

Complete the interface, integrate the game and prepare a Windows release candidate with all resources.

## Added functionality or documentation

- Complete interface: menus, help, lists, branches, highlights, resources and alerts.
- Sharp text, window polish, controls and a complete Windows release candidate.

## Changes from the previous milestone

Merges the former version7 and version8, using the former version8 complete implementation.
The complete interface and scaling are added to version6. This merge reuses the existing polish; it neither removes functionality nor introduces a replacement engine.


## Proposed acceptance criteria

- Menus, lists, branches, highlights and alerts work together.
- The Windows candidate builds and loads its resources; text and window sizing adapt to the display.
- The website, guides and presentation are ready for final review; remaining issues are recorded.

## Pending work

This is a complete release candidate; sprint 8 freezes and verifies the same implementation. Website publishing and second-PC checks remain backlog tasks rather than verified repository deliverables.

## Validation

Verified on this Windows computer on 6 November 2026: CMake Release/Ninja configuration, MinGW-w64 compilation, 107 engine checks, 36 interface checks, all resource copies, and executable startup/clean close with exit code 0. The cached raylib 5.5 source was used. Logs are outside the project, in `../../RewindChess-weekly-build/eight-sprints/version7`. This checks the reconstructed snapshot, not historical team activity or execution of the website backlog.

The English translation preserves the source, configuration and resource bytes; these software results still apply. Document contents, links and generated planning files are checked separately.
