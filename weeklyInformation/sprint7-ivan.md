# Sprint 7 report – Ivan Yasenovskyi (website)

**Role:** website and publishing · **Sprint:** 7 (7 – 13 Dec) – Final UI and release candidate

## Backlog tasks

| Backlog task | What I did | Where |
|---|---|---|
| Finalize responsive styling, FAQs and website credits | Checked every page at 320, 360, 390, 768, 1024, 1440 and 1920 px. Fixed the only problem: on 320 px phones the GitHub link on About did not wrap and made the page scroll sideways. Added a FAQ (7 questions, opens with `<details>`), the Controls section (mouse and keyboard, taken from the version 7 game) with a link to Filip's user guide, and Credits on About (Chessnut pieces – Apache 2.0, Atkinson Hyperlegible font – OFL 1.1, raylib – zlib). I also updated the rewind flow texts to the button names of version 7 ("Continue from here – 1 rewind", "Use 1 rewind and continue", "Back to live game"). | `website/how-to-play.html`, `website/about.html`, `website/css/style.css` |
| Prepare the download area and candidate links | Download page: a download box for the version 7 release candidate with "Download for Windows" (links to the latest GitHub release, so new versions need no website change) and "All versions" (the releases page), plus a fallback link to "Build it yourself". | `website/download.html` |
| Review navigation and accessibility | Added a "Skip to content" link on every page. Ran axe-core (WCAG 2.1 A/AA) on all 4 pages at 1280 and 390 px: one problem found (the build commands box could not be scrolled with the keyboard on phones), fixed, then 0 problems. Checked the Tab order (skip link → logo → menu → page), the visible focus outline, one `h1` per page with no skipped heading levels, and that the FAQ opens with Enter. Served the site under `/RewindChess/` like GitHub Pages: all 17 internal links, anchors and images work and there are no console errors. | all pages, `website/README.md` |

## Needed from the team

- **Samuel / Arturo:** publish the Windows `.zip` as a GitHub Release (tag). Until then the release page is empty and the "Download for Windows" button shows no files. The installation steps should be checked once against the real `.zip`.
- **Filip:** the user guide says "Knight Step", but the game has **Knight Swap**. The website follows the game.

## After pushing

Update the online site with the `gh-pages` commands from `docs/website-hosting.md` §1.

## Next sprint (Sprint 8, 14 – 20 Dec)

1. Publish the final website and download area.
2. Verify delivery links and instructions.
3. Check website access and downloads from another computer.
