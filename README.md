# RewindChess - version 8

**Sprint 8: Final delivery** · 14 - 20 Dec 2026.

RewindChess is a local two-player chess game in C++17. This folder reconstructs a planned milestone; it is not a historical record of work completed on those dates.

## Current version status

- Sprint 1: Class responsibilities and dependencies are designed. Folders, working practices and scope are planned.
- Sprint 2: Initial board, turns, basic movement, captures and blocking. Graphical prototype with mouse selection.
- Sprint 3: Check, checkmate, stalemate and king safety. Castling, en passant, all four promotions and notation.
- Sprint 4: Complete snapshots after valid moves and vector-based history. Independent copy restoration, position keys and history-dependent draws.
- Sprint 5: Read-only browsing and confirmation before branching. Original timelines are retained; each player has five rewinds.
- Sprint 6: Practice / Competitive / Abilities with limits of 5 / 1 / 1. Knight Swap, Bishop Step and Pawn Strike; one shared power per player without refunds.
- Sprint 7: Complete interface: menus, help, lists, branches, highlights, resources and alerts. Sharp text, window polish, controls and a complete Windows release candidate.
- Sprint 8: Final version: code freeze, review and delivery. The complete implementation is the same as the former versiondef.

## Structure

- `src/core/Types.cpp`: available classes and constants.
- `src/core/Rules.cpp`: implemented movement and chess rules.
- `src/core/Game.cpp`: game coordination and, when available, history/resources.
- `src/ui/App.cpp`: graphics and input, separated from the engine.
- `src/main.cpp`: entry point; the only directly compiled source file.
- `assets/`: pieces, fonts and licenses.
- `CMakeLists.txt`: C++17 and raylib configuration.

## Run the included game

Double-click `RewindChess.exe`, or run this command in PowerShell from this folder:

```powershell
.\RewindChess.exe
```

The included executable is for 64-bit Windows and needs no compiler or additional files. Images, fonts and their licenses are embedded in `RewindChess.exe`; you can copy just that file to another folder and run it.

## Build and run

Requirements: a C++17 compiler, CMake, Ninja and raylib 5.5. CMake downloads the library if needed. Open PowerShell in this folder, beside `CMakeLists.txt`:

```powershell
$buildFolder = Join-Path "..\..\RewindChess-weekly-build" (Split-Path -Leaf $PWD)
cmake -S . -B "$buildFolder" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$buildFolder" --parallel
& "$buildFolder\RewindChess.exe"
```

The path is relative and uses the current folder name automatically. Generated files stay outside the source project, under `RewindChess-weekly-build`. CMake embeds the files in `assets/` during the build and links the Windows runtime statically, producing a standalone executable without a terminal window.

## Controls

Click a piece, then its destination. New game resets the match. Esc cancels the selection.
When a pawn promotes, choose Queen, Rook, Bishop or Knight.
A draw can be claimed when repetition or the 50-move rule permits it.
Choose a mode in the starting menu. Move and timeline lists show read-only previews. Continue from here confirms a branch. F11 toggles fullscreen; F flips the board; End returns to live; arrows/Home browse history. The mouse wheel scrolls lists, and How to play explains powers.

## Limitations and next steps

Local two-player game with memory-only history. No AI, networking or game saves. Website publishing and external delivery checks are not claimed verified.

## Planning and version mapping

Merges the former version9 and versiondef: version8 is the former versiondef with adapted documentation.

The backlogs also include the group's planned website, documentation and QA work. This game snapshot does not certify website completion or historical activity by its owners. See [the eight sprint backlogs](../planning/Sprint_Backlogs_8_Weeks.md).
