# Sprint 6 report – Ivan Yasenovskyi (website)

**Role:** website and publishing · **Sprint:** 6 (30 Nov – 6 Dec) – Modes and abilities

## Backlog tasks

| Backlog task | What I did | Where |
|---|---|---|
| Update the website with modes and abilities | Filled the "Special abilities" section on How to play: three cards (Knight Swap, Bishop Step, Pawn Strike), each with a small board that shows the move, and the rules (only in Competitive + Abilities, one special move per player shared by all three powers, spent only on a legal move, king must stay safe, never refunded by a rewind) and how to use it in the game. The texts follow the game code: the knight power is **Knight Swap**, as in the game. | `website/how-to-play.html`, `website/css/style.css` |
| Add representative game screenshots | Built our game (version 7) and took four screenshots: mode selection, a live game with legal moves marked, the timeline browser after a rewind, and Knight Swap in Competitive + Abilities. Added them to Home ("See it in the game") and the Knight Swap one also to the abilities section. Saved as WebP (about 36 KB each) with `alt` texts. | `website/index.html`, `website/img/` |
| Prepare installation and download instructions | Download page: installation in four steps (download the `.zip` from the GitHub release page, extract, start `RewindChess.exe` with the `assets` folder next to it, what to do with the Windows warning) and a "Build it yourself" part with the same steps as the README. | `website/download.html` |

## Decisions

- The small boards are made with HTML and CSS (a 5×5 grid), not images, so they stay sharp and the pieces can be read by screen readers through `aria-label`.
- Filip's user guide calls the knight power "Knight Step", but the game (and the app team's Sprint 6 report) has **Knight Swap**. The website follows the game; the guide should be changed to match.

## Testing

- All pages opened in Chrome at 1280 px and 390 px: no console errors and no sideways scrolling.
- The installation steps have to be checked again when the first release `.zip` is published, in case its contents differ.

## Next sprint (Sprint 7, 7 – 13 Dec)

1. Finalize responsive styling, FAQs and website credits.
2. Prepare the download area and candidate links.
3. Review navigation and accessibility.
