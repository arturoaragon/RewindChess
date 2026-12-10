# RewindChess - Final Project Report (Group F)

**Author:** Filip Sekulovski (Documentation Lead) · **Version:** Final Delivery (Sprint 8, 14 - 20 Dec 2026)  
**Team (Group F):** Arturo Aragón Bermúdez, Pedro Navarro Fernández, Samuel Vidal Mariño, Ivan Yasenovskyi, Filip Sekulovski, Mladen Stamatoski

---

## 1. Introduction

RewindChess is a local two-player desktop chess application developed in C++17 with raylib 5.5 for Windows. While preserving full standard chess rules, RewindChess introduces non-destructive timeline branching: players can inspect any previous board position for free, spend a limited rewind resource on their active turn to fork history into a new timeline branch without deleting the original game, and use tactical special abilities in a dedicated game mode.

Our six-person team divided responsibilities across two sub-teams over eight one-week sprints:
- **Application Team:** Arturo Aragón Bermúdez (chess rules, state validation, special powers), Pedro Navarro Fernández (game coordination, `vector<vector<State>>` history, branching, resource limits), and Samuel Vidal Mariño (raylib interface, menus, timeline browser, Windows build packaging).
- **Support Team:** Ivan Yasenovskyi (four-page static project website and visual assets), Filip Sekulovski (requirements, architecture specs, user guide, weekly reports, final report), and Mladen Stamatoski (QA process, automated engine checks, manual test plans, issue tracking).

---

## 2. Requirements

Project scope and requirements are specified in `docs/requirements.md`:
- **In Scope:** Complete standard two-player local chess (`FR-01`–`FR-10`), full `State` snapshots after every legal ply (`FR-11`–`FR-13`), free read-only history previews and paid timeline branching (`FR-14`–`FR-16`), three game modes and three single-use abilities (`FR-17`–`FR-18`), full raylib UI (`FR-19`), standalone Windows executable (`FR-20`), four-page informational website (`WR-01`–`WR-07`), documentation (`DR-01`–`DR-05`), and automated/manual QA (`QR-01`–`QR-03`).
- **Out of Scope:** Online multiplayer, AI opponents, in-browser gameplay, game save files, and chess clocks.
- **Non-Functional Requirements (`NFR-01`–`NFR-08`):** Strict separation between the C++17 engine (`src/core/`) and raylib UI (`src/ui/`), out-of-source CMake/Ninja builds, properly licensed redistributed assets, resizable window scaling (minimum `720 x 540`), safe rejection of illegal actions, and accessible static HTML/CSS/JS web pages.

---

## 3. Planning and Organisation

Work was structured into eight weekly sprints from 29 October to 20 December 2026 (`docs/sprint-backlogs.md` and `qa/coordination.md`):
- **Sprint 1 (29 Oct – 1 Nov):** Architecture contracts, folder structure, conventions, scope, and QA workflow.
- **Sprint 2 (2 – 8 Nov):** Playable board prototype with basic piece movement and captures (`docs/prototype-sprint2.md`).
- **Sprint 3 (9 – 15 Nov):** Check, checkmate, stalemate, castling, en passant, promotions, and draw clocks.
- **Sprint 4 (16 – 22 Nov):** Complete `State` snapshots, repetition keys, and `vector<vector<State>>` history storage.
- **Sprint 5 (23 – 29 Nov):** Read-only history previews, confirmation dialogs, and non-destructive timeline branching.
- **Sprint 6 (30 Nov – 6 Dec):** Practice, Competitive, and Competitive + Abilities modes (`5 / 1 / 1` rewinds) and `Knight Swap`, `Bishop Step`, and `Pawn Strike`.
- **Sprint 7 (7 – 13 Dec):** Complete interface polish, shortcuts, embedded assets (`cmake/EmbedAssets.cmake`), user guide FAQ/licenses, and Windows release candidate.
- **Sprint 8 (14 – 20 Dec):** Code freeze, regression verification, final report, and delivery package.

---

## 4. Game Design

Full gameplay rules are documented in `docs/user-guide.md`:
- **Modes:** **Practice** (5 rewinds, 0 abilities), **Competitive** (1 rewind, 0 abilities), and **Competitive + Abilities** (1 rewind, 1 shared ability per player).
- **Special Abilities:**
  - **Knight Swap:** Jumps a Knight onto a non-King friendly piece to swap squares.
  - **Bishop Step:** Steps a Bishop 1 square orthogonally (up, down, left, or right) to change square color or capture.
  - **Pawn Strike:** Captures an enemy piece 1 square straight ahead in front of the Pawn.
- **Resource Integrity:** Rewinds can only be requested by the player whose turn is active on the live board (`live().turn`). Confirmation (`Use 1 rewind?`) is required before branching. Spent rewinds and abilities are never refunded by rewinding.

---

## 5. Architecture

As detailed in `docs/architecture-and-conventions.md`, the application is compiled as a single translation unit rooted at `src/main.cpp` with include guards (`REWINDCHESS_<FILE>_CPP`):
1. `src/main.cpp` — Entry point creating and running `App`.
2. `src/ui/App.cpp` (and `src/ui/StartupError.cpp`) — raylib rendering, window scaling, menus, and input handling. Never mutates board state directly.
3. `src/core/Game.cpp` — Manages timelines, active/preview indices, player rewind/ability counters, and move validation dispatch.
4. `src/core/Rules.cpp` — Pure functions implementing standard chess movement, special rules, special abilities, king safety, and game-ending detection.
5. `src/core/Types.cpp` — Core data structures (`Square`, `Piece`, `Move`, `State`, `Player`) and constants.

Because no file in `src/core/` includes `raylib.h`, the chess engine compiles independently for automated headless testing.

---

## 6. Game State and History

- **Complete `State` Snapshots:** Every legal move produces an immutable `State` containing the `8x8` board array, active `turn`, `castlingRights`, `enPassant` target square, `halfmoveClock`, `fullmoveNumber`, `lastMove`, algebraic `moveText`, and `repetitionKey`.
- **Timeline Tree (`vector<vector<State>>`):** Timeline `0` starts with the initial position. When a player confirms a rewind from `(viewedTimeline_, viewedState_)`, `Game::rewind()` copies states `0..viewedState_` into a new `vector<State>` appended to `timelines_`, records `parentTimelineIds_` and `forkStateIndices_`, and switches `activeTimeline_` to the new branch while leaving the parent timeline intact.
- **External Resource Counters:** `Player players_[2]` lives on `Game` outside `State`, ensuring that restoring an earlier snapshot never resets `rewindsUsed` or `abilityUsed`.

---

## 7. User Interface

The final raylib interface (`src/ui/App.cpp`) provides:
- A starting mode selector (**Practice**, **Competitive**, **Competitive + Abilities**) and built-in **How to play** help view.
- Interactive `8x8` board rendering with legal move highlights, last-move highlights, check alerts, pawn promotion picker, and board flipping (`F`).
- Scrollable move list and timeline branch browser supporting free read-only previews (`Left`/`Right`/`Home` or click), **Back to live game** (`End`), and **Continue from here** confirmation dialogs.
- Standalone Windows packaging via `cmake/EmbedAssets.cmake`, embedding all PNG piece sprites and TTF fonts directly inside `RewindChess.exe`.

---

## 8. Website and Publishing

The static four-page companion website in `website/` (`index.html`, `how-to-play.html`, `about.html`, `download.html`, `css/style.css`, and `website/img/*.webp`) presents the game rules, rewind branching diagrams, mode/ability explanations, and download instructions (`website/README.md`, `docs/website-hosting.md`).

---

## 9. Testing and Quality

Quality assurance artifacts and logs are maintained in `qa/`:
- **Automated Engine & UI Checks (`qa/tests/engine_checks.cpp`):** Verified on Windows with CMake Release/Ninja and MinGW-w64 (`weeklyInformation/sprint6-8-arturo-pedro-samuel.md`), passing **107 engine checks** and **36 interface checks** with exit code `0`.
- **Manual Test Plans & Issue Tracking:** Sprint-by-sprint verification records are logged in `qa/test-plan-sprint2.md`, `qa/sprint3.md` through `qa/sprint6.md`, `qa/issues.md`, and screenshot/log evidence in `qa/evidence/sprint2/`.

---

## 10. Results

All planned core features (`FR-01`–`FR-20`) were delivered in the frozen version 8 build (`RewindChess.exe`): full standard chess, non-destructive `vector<vector<State>>` timeline branching, three game modes (`5 / 1 / 1` rewinds), three king-safe special abilities (`Knight Swap`, `Bishop Step`, `Pawn Strike`), standalone embedded-asset Windows execution, four-page companion website, full technical/user documentation, and automated/manual QA suites. Known scope boundaries (local two-player only, in-memory history, no AI or network play) remain as specified in `docs/requirements.md`.

---

## 11. Retrospective

- **What went well:** Enforcing engine/UI separation from Sprint 1 kept `src/core/` clean, enabled headless automated testing (`107` engine checks), and made `State` snapshotting straightforward when timeline branching was introduced in Sprints 4–5.
- **What we would improve:** Earlier alignment on naming between initial backlog drafts and UI mockups (such as `Knight Swap` vs. `Knight Step`, tracked via Open Question Q1 in `docs/requirements.md`) would reduce mid-project documentation revisions.

---

## Appendix A: User Guide, Build Instructions, and Licenses

- **User Guide & Controls:** See `docs/user-guide.md` (§1–§5) and `README.md`.
- **Third-Party Licenses:**
  - *Chessnut Chess Pieces* by Alexis Luengas — Apache License 2.0 (`assets/pieces/LICENSE.txt`, `assets/pieces/NOTICE.txt`).
  - *Atkinson Hyperlegible Font* by Braille Institute — SIL Open Font License 1.1 (`assets/fonts/OFL.txt`).
  - *raylib 5.5* by Ramon Santamaria — zlib/libpng License.
