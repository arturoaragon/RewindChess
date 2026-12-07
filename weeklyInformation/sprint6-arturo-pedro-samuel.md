# Sprint 6 - Version update

**Planned period:** 30 Nov - 6 Dec 2026. Adapted to eight sprints and translated into English on 6 November 2026.

## Objective

Integrate all three modes and one power per player, without refunding resources on rewind.

## Added functionality or documentation

- Practice / Competitive / Abilities with limits of 5 / 1 / 1.
- Knight Swap, Bishop Step and Pawn Strike; one shared power per player without refunds.

## Changes from the previous milestone

Retains the former version6. Knight Swap is the current final knight power.
The existing milestone implementation is retained. Its documentation is adapted to the ODS calendar and the eight-sprint structure.


## Proposed acceptance criteria

- Practice allows five rewinds; Competitive and Abilities allow one.
- Each player has one shared special move; an illegal attempt does not spend it.
- All three powers preserve king safety, and spent resources remain spent after rewind.

## Pending work

All game mechanics work through prototype controls. The final menus, lists, highlights, scrollable timelines and graphical polish arrive in version7.

## Validation

Verified on this Windows computer on 6 November 2026: CMake Release/Ninja configuration, MinGW-w64 compilation, 107 engine checks, 23 interface checks, all resource copies, and executable startup/clean close with exit code 0. The cached raylib 5.5 source was used. Logs are outside the project, in `../../RewindChess-weekly-build/eight-sprints/version6`. This checks the reconstructed snapshot, not historical team activity or execution of the website backlog.

The English translation preserves the source, configuration and resource bytes; these software results still apply. Document contents, links and generated planning files are checked separately.
