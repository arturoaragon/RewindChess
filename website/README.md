# RewindChess website

Author: **Ivan Yasenovskyi**

Static website for RewindChess (plain HTML, CSS and JavaScript). The game itself is a Windows program; the website explains it and will have the download.

The plan for the website is in [`docs/website-plan.md`](../docs/website-plan.md).

## Pages

| File | Page |
|---|---|
| `index.html` | Home: introduction, history picture, game modes, how a rewind works, screenshots |
| `how-to-play.html` | Game modes table, rewind rules with the branch picture and rewind flow, special abilities, controls, FAQ |
| `about.html` | About: project, team and credits |
| `download.html` | Download button (`RewindChess.exe` from the repository), installation steps, build from source |

## Structure

```text
website/
├── index.html, how-to-play.html, about.html, download.html
├── css/style.css     styles from the mockup + phone layout
├── js/site.js        shared header (menu) and footer
├── img/              screenshots from the game (WebP)
└── CNAME             DuckDNS name for GitHub Pages
```

Every page has an empty `<header id="site-header">` and `<footer id="site-footer">`. `js/site.js` fills them from one list (`PAGES`), so the menu is changed in one place. To add a page: copy a page, change the title and `data-page`, add it to `PAGES` and to the `<noscript>` menu.

## Styles

- Colours are taken from the mockup and kept as variables at the top of `css/style.css`.
- For amber text on the light background use `--amber-text` (the button amber is too light for text).
- Phone layout is in the `@media (max-width: 720px)` block at the end: menu under the logo, cards in one column, the modes table becomes one card per mode, and the branch picture on How to play switches to the vertical version.

## Publishing

Final address: **https://rewind-chess.duckdns.org/** (fallback: https://arturoaragon.github.io/RewindChess/)

The site is published with GitHub Pages from the `gh-pages` branch. `CNAME` holds the DuckDNS name, so it must stay in this folder. How it works and the commands are in [`docs/website-hosting.md`](../docs/website-hosting.md).

## Screenshots

The pictures in `img/` are real screenshots of the game (version 7), made smaller and saved as WebP. Every picture has `width`, `height` and `alt` set in the HTML.

## Accessibility

- Every page starts with a "Skip to content" link (visible when you press Tab).
- Pictures have `alt` texts; the small boards and the SVG diagrams have `role="img"` with a text description.
- The FAQ uses `<details>`, so it opens with the keyboard without any JavaScript.
- Checked with axe-core (WCAG 2.1 A/AA): no problems on any page at desktop and phone width.

## Open it

Double-click `website/index.html`. It works without a server.
