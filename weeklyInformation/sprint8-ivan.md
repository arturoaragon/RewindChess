# Sprint 8 report – Ivan Yasenovskyi (website)

**Role:** website and publishing · **Sprint:** 8 (14 – 20 Dec) – Final delivery

## Backlog tasks

| Backlog task | What I did | Where |
|---|---|---|
| Publish the final website and download area | Download area changed to the final version 8: the app team now ships `RewindChess.exe` in the repository with the pictures and font inside, so the "Download for Windows" button downloads that file directly, and "Source code" opens the repository. Installation is now three steps (download, double-click, what to do with the Windows warning); the FAQ answer was changed to match. Added `website/CNAME` for the final address **rewind-chess.duckdns.org** and wrote the publishing order (DuckDNS → `gh-pages` → custom domain) with a way back to the `github.io` address. | `website/download.html`, `website/how-to-play.html`, `website/CNAME`, `docs/website-hosting.md` §5 |
| Verify delivery links and instructions | All internal links, anchors and images work. The repository, `RewindChess.exe` in `main` and the user guide exist. `RewindChess.exe` is a 64-bit Windows program that only needs Windows system libraries. Built version 8 and started it alone in an empty folder: it opens with pieces and font, so "nothing else is needed" is true. Build steps on the site match the README. Accessibility check (axe-core) still 0 problems; no sideways scrolling from 320 to 1920 px. | `docs/website-hosting.md` §5 |
| Check website access and downloads from another computer | Has to be done on a different computer after publishing – see the checklist below. | this report |

## Problems found for the team

- **Filip:** the user guide (`docs/user-guide.md`, linked from How to play) still says **Knight Step**, but the game has **Knight Swap**.
- **Arturo:** the main `README.md` still links to `../planning/Sprint_Backlogs_8_Weeks.md`, which is not in the repository (Filip's copy is `docs/sprint-backlogs.md`).

## What went wrong

The first name, `rewindchess`, was already registered by another DuckDNS user – `nslookup` showed that it points to `212.191.80.165`, not to GitHub. I had published `website/CNAME` with that name before registering it, so our site could have sent visitors to a stranger's server. I removed `CNAME` and updated `gh-pages` within a few minutes, then registered `rewind-chess` and checked with `nslookup` that it points to GitHub Pages before adding `CNAME` again.

**Lesson:** first check that the name is ours and points to GitHub, only then add `CNAME`.

## Publishing steps

1. DuckDNS: name `rewind-chess`, IPv4 `185.199.108.153` (Ivan).
2. Push `main` and update `gh-pages` (Ivan).
3. Settings → Pages → Custom domain `rewind-chess.duckdns.org`, then **Enforce HTTPS** when it is available (Arturo).

## Check from another computer

To fill in after publishing, on a computer that is not mine (or a phone for the website part):

| Check | Result |
|---|---|
| https://rewind-chess.duckdns.org/ opens the Home page (or the `github.io` fallback) | ☐ |
| HTTPS works (padlock in the browser) | ☐ |
| Menu works on all 4 pages | ☐ |
| "Download for Windows" downloads `RewindChess.exe` | ☐ |
| The downloaded `RewindChess.exe` starts and a game can be played | ☐ |
| Phone: menu under the logo, vertical branch picture | ☐ |

Computer / date: ______________________
