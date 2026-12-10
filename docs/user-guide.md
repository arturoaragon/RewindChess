# RewindChess User Guide

## 1. Standard Chess Rules (Sprint 3)

### Board Coordinates and Turns
- The board uses an `8x8` grid (`row 0..7` from Rank 8 down to Rank 1; `col 0..7` from File `a` to File `h`).
- White moves first (`WHITE_PLAYER = 0`), followed by Black (`BLACK_PLAYER = 1`).
- Moves that leave or expose the active player's King in check are rejected (`"Illegal move. Your king must stay safe."`).

### Special Moves
- **Castling:** Available kingside (`O-O`) or queenside (`O-O-O`) when neither the King nor the chosen Rook has previously moved, the squares between them are empty, the King is not currently in check, and none of the squares the King passes through or lands on are attacked. Moving the King forfeits both castling rights for that side; moving or capturing a Rook forfeits castling on that flank.
- **En Passant:** When a Pawn advances two squares from its starting rank and lands horizontally adjacent to an enemy Pawn, the opponent may capture it diagonally onto the skipped square **only on the immediately following turn**. The `enPassant` target square expires automatically after one ply if unused.
- **Pawn Promotion:** When a Pawn reaches the furthest rank (Rank 8 for White, Rank 1 for Black), the player promotes it to a **Queen**, **Rook**, **Bishop**, or **Knight** (`promotion` field in `Move`).

### Game Endings and Draw Rules
- **Checkmate (`CHECKMATE`):** The active player is in check and has zero legal moves; the opposing side wins.
- **Stalemate (`STALEMATE`):** The active player is not in check and has zero legal moves; the game ends in a draw.
- **Insufficient Material (`INSUFFICIENT_MATERIAL`):** Automatic draw when neither side has enough material to force checkmate (e.g., K vs. K, K+B vs. K, K+N vs. K).
- **Claimed Draw (`CLAIMED_DRAW`):** Either player on their live turn may claim a draw when `halfmoveClock >= 100` (50 full moves without a pawn push or capture) or when the current position has occurred at least 3 times (`repetitions() >= 3`) on the active timeline.
- **Automatic Draw Limits:** The game ends automatically at 75 full moves without a pawn push or capture (`halfmoveClock >= 150`, `SEVENTY_FIVE_MOVES`) or upon fivefold repetition (`repetitions() >= 5`, `FIVEFOLD_REPETITION`).

### Glossary
- **Ply (Halfmove):** A single turn taken by one player.
- **Live Position (`live()`):** The latest state at the end of the currently active timeline (`timelines_[activeTimeline_].back()`).
- **Preview Mode (`previewing()`):** Inspecting any saved state earlier than the live head of the active timeline, or inspecting any state on an inactive branch.
- **Timeline / Branch:** An independent sequence of saved `State` snapshots (`vector<State>`) starting from the initial board position.

---

## 2. Branching Rewind Mechanics (Sprint 5)

### Free Read-Only Previews vs. Paid Continuation
1. **Browsing is Free (`preview(timeline, state)`):**
   - Players may click any move in the move list or any node in the timeline browser (or use Arrow keys / `Home`) to inspect earlier positions across any timeline at zero resource cost.
   - While in view mode (`previewing() == true`), the board is strictly **read-only**: legal move generation returns empty (`availableMoves()`), piece movement is locked (`"History is read-only. Return to live or spend a rewind."`), and draw claims are disabled.
   - Clicking **Back to live game** (`backToLive()`) or pressing `End` exits view mode and returns immediately to the active live position without spending any rewinds.
2. **Continuing from a Past State Costs 1 Rewind (`rewind(requester)`):**
   - To alter history and resume play from a previewed position, the player clicks **Continue from here**, reviews the confirmation dialog (**Use 1 rewind?**), and confirms (or clicks **Cancel** to remain in read-only view mode).

### Preservation of the Original Timeline
- Rewinding never deletes or overwrites played history.
- When a rewind is confirmed at index `viewedState_` on `viewedTimeline_`, the engine copies the exact prefix of states from index `0` up to and including `viewedState_` into a **new branch** (`timelines_.push_back(branch)`), records `parentTimelineIds_` and `forkStateIndices_`, and switches `activeTimeline_` to the new branch.
- The original timeline remains completely intact and can still be inspected at any time in view mode.

### Rewind Limits, Confirmation, and Paying Player Rules
- **Per-Player Limit:** Rewind allowances depend on the selected mode (5 in Practice; 1 in Competitive and Competitive + Abilities, tracked via `players_[side].rewindsUsed`). Once `rewindsLeft(requester) == 0`, further rewind requests are disabled (`"No rewinds left for this player."`).
- **Confirmation Required:** Selecting a historical snapshot enters view mode first; a branch is created and charged **only after explicit confirmation** (`Use 1 rewind?`). Canceling (`Cancel`) leaves both timelines and rewind counters untouched.
- **Who Pays (`requester == live().turn`):** Rewind eligibility and payment are always evaluated against the **live turn** (`live().turn`), never the side whose turn it happens to be inside the previewed snapshot. Only the player whose turn it currently is on the live board can initiate and pay 1 rewind (`"Only the player to move can rewind."`).
- **No Refunds Across Time Travel:** Player resource counters (`Player players_[2]`) are stored outside `State` snapshots. Rewinding to an earlier state or switching timelines never restores or refunds rewinds already spent earlier in the session.

---

## 3. Game Modes and Special Abilities (Sprint 6)

### Game Modes
- **Practice:** 5 rewinds per player, 0 special abilities (learning and testing ideas).
- **Competitive:** 1 rewind per player, 0 special abilities (serious match with one takeback).
- **Competitive + Abilities:** 1 rewind per player, 1 shared special ability per player.

### Special Abilities (Competitive + Abilities Mode)
1. **Knight Swap:** Allows a Knight to jump onto a square occupied by a friendly piece (other than the King) and swap positions with it, provided the swap leaves the active player's King safe.
2. **Bishop Step:** Moves a Bishop one square orthogonally (up, down, left, or right) into an empty square or onto an enemy piece, allowing it to switch square color.
3. **Pawn Strike:** Captures an enemy piece directly one square forward in front of the Pawn instead of capturing diagonally (triggers promotion if landing on the final rank).

### Ability and Resource Rules
- **One Shared Counter per Player:** Using any one ability consumes that player's single ability charge for the entire game.
- **Spent Only on Legal Execution:** Canceling or attempting an illegal/king-exposing move spends nothing.
- **No Refunds:** Rewinding or reaching a draw/ending never refunds spent rewinds or abilities.

---

## 4. Controls, Building and Installation (Sprint 7)

### Mouse and Keyboard Controls
| Action | Control |
|---|---|
| Select / move piece | Click a friendly piece, then click a highlighted destination square |
| Cancel selection | `Esc` |
| Browse move history | Click any entry in the move/timeline lists, or press `Left` / `Right` / `Home` |
| Scroll move / timeline lists | Mouse wheel |
| Return to live board | Click **Back to live game** or press `End` |
| Branch from preview | Click **Continue from here** and confirm **Use 1 rewind?** |
| Activate special ability | Click the ability button in Competitive + Abilities mode, then select piece and target |
| Flip board orientation | `F` |
| Toggle fullscreen | `F11` |
| Reset match | Click **New game** |

### Running and Building on Windows
- **Standalone Executable:** Double-click `RewindChess.exe` (or run `.\RewindChess.exe` in PowerShell). All images, fonts, and licenses are embedded directly inside `RewindChess.exe` at build time (`cmake/EmbedAssets.cmake`), so no external files or compiler are required.
- **Build from Source:** Requires CMake 3.20+, Ninja, a C++17 compiler, and raylib 5.5 (fetched automatically if missing): run `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release` followed by `cmake --build build --parallel`.

---

## 5. Frequently Asked Questions (FAQ)

- **Can I move pieces while viewing an earlier position?**
  No. Historical browsing is strictly read-only. To make a move from a past state, you must be on your live turn, click **Continue from here**, and spend 1 rewind.
- **Does rewinding delete the moves we already played?**
  No. Rewinding copies the selected prefix into a new branch and keeps the original timeline untouched so you can inspect or compare both branches.
- **If I rewind to a turn before I used my ability or rewind, do I get it back?**
  No. Rewind and ability counters belong to the player across the whole session and are never refunded by time travel.
- **Can a Knight swap places with its own King?**
  No. **Knight Swap** only swaps with non-King friendly pieces, and any swap that exposes your King to check is rejected.
- **Does `RewindChess.exe` need the `assets/` folder next to it?**
  No. In the release build, CMake embeds `assets/pieces/` and `assets/fonts/` directly into `RewindChess.exe`.

---

## 6. Credits and Third-Party Licenses

| Asset / Library | Author / Source | License | Location in Repo |
|---|---|---|---|
| **Chessnut Chess Pieces** (`bB.png`–`wR.png`) | Alexis Luengas (`[github.com/LexLuengas/chessnut-pieces](https://github.com/LexLuengas/chessnut-pieces)`, Copyright 2015) | Apache License 2.0 | `assets/pieces/LICENSE.txt`, `assets/pieces/NOTICE.txt` |
| **Atkinson Hyperlegible Font** (`Regular` & `Bold`) | Braille Institute | SIL Open Font License 1.1 | `assets/fonts/OFL.txt` |
| **raylib 5.5** | Ramon Santamaria (`raysan5/raylib`) | zlib/libpng License | Linked via `CMakeLists.txt` |
