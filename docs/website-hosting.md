# Website hosting

**Author:** Ivan Yasenovskyi · **Sprint 4** (16 – 22 Nov 2026)

Sprint 4 website tasks:

1. Prepare the hosting configuration.
2. Review the planned GitHub Pages and DuckDNS flow.
3. Prepare future guide and download integration.

## 1. Hosting configuration

| Setting | Value |
|---|---|
| Hosting | GitHub Pages of `arturoaragon/RewindChess` |
| Source | **Deploy from a branch** → branch `gh-pages`, folder `/ (root)` |
| What is in `gh-pages` | Only the files of `website/` (made from `main`, see the commands below) |
| Address | `https://arturoaragon.github.io/RewindChess/` |
| `website/.nojekyll` | Empty file. GitHub Pages then serves our files as they are, without running Jekyll on them. |

Why a separate `gh-pages` branch: GitHub Pages can only publish the root of a branch or a `/docs` folder. Our website is in `website/` and `docs/` is used for documentation, so the website files are copied to the root of their own branch. This only needs Git and GitHub Pages, no extra tools.

All links and files in the website are relative (`css/style.css`, `how-to-play.html`), so the site also works under `/RewindChess/` and not only at the root of a domain.

### Who does what

| Step | Who | How often |
|---|---|---|
| Choose `gh-pages` as the Pages source | Arturo (only repository admins can change Pages settings) | Once |
| Publish or update the website | Ivan | After each website change that should go online |

### Publishing or updating (PowerShell, in the `RewindChess` folder)

```powershell
git checkout main
git pull
git subtree split --prefix website -b gh-pages-tmp
git push origin gh-pages-tmp:gh-pages --force
git branch -D gh-pages-tmp
```

- `git subtree split --prefix website` makes a temporary branch whose root is the `website/` folder.
- `git push ... gh-pages --force` replaces the `gh-pages` branch on GitHub with it. `--force` is only used for `gh-pages`, which nobody edits by hand. `main` is never force-pushed.
- GitHub Pages updates the site about a minute later.

### One-time settings (Arturo)

1. Repository → **Settings** → **Pages**.
2. **Build and deployment** → Source: **Deploy from a branch**.
3. Branch: **gh-pages**, folder: **/ (root)** → **Save**.

The `gh-pages` branch has to exist first, so Ivan publishes once before Arturo does this.

## 2. Review of the GitHub Pages + DuckDNS flow

| Planned step | What I found | Decision |
|---|---|---|
| Publish the `website/` folder with GitHub Pages | Pages can publish any branch, but only its root or its `/docs` folder. | Publish from the `gh-pages` branch (section 1). |
| Turn Pages on | Only people with admin permissions can configure Pages and a custom domain. | Arturo does the settings once. |
| Give the site a DuckDNS name | DuckDNS only stores an IPv4/IPv6 address (and one TXT record) for a name; it has no CNAME records, which GitHub suggests for subdomains. A single A record pointing to one of the GitHub Pages IP addresses can also work. | In DuckDNS set the IP of `<name>.duckdns.org` to `185.199.108.153` (GitHub Pages), then type `<name>.duckdns.org` as the custom domain in Settings → Pages. |
| Keep the custom domain after updates | With branch publishing, saving a custom domain adds a `CNAME` file to the root of the source branch. Our update replaces `gh-pages`, so that file would be lost. | When the name is chosen, also add `website/CNAME` (one line: the domain) in `main`, so it is always published. |
| HTTPS | GitHub can create the HTTPS certificate only after the domain points correctly to GitHub Pages. This has to be checked when it is set up. | If DuckDNS does not get HTTPS or does not work, we keep the `github.io` address, which always has HTTPS. |

**Result:** the staging preview (Sprint 5) uses the `github.io` address. The DuckDNS name is added when the final website is published (Sprint 8), with the `github.io` address as a fallback.

## 3. Guide and download integration

| Content | Comes from | Goes to | Sprint |
|---|---|---|---|
| Windows game (`.exe`) | App team: `RewindChess.exe` in the repository (version 8, see section 5) | Download page, "Windows download": a button that downloads the file | 7 – 8 |
| Installation steps | Filip: user guide | Download page, "Installation" | 6 |
| Controls | Filip: user guide | How to play, "4. Controls": short list + link to the full guide | 6 – 7 |

- The `.exe` is **not** stored in the website. The button links to the file in the repository, so a new version from the app team needs no website change.
- The full user guide stays in `docs/` (Filip). The website shows only the short version and links to the guide, so the text is written once.
- The sections are already prepared on the pages (`download.html#windows`, `download.html#install`, `how-to-play.html` section 4), so the content can be dropped in later.

## 4. Staging preview (Sprint 5)

Staging address: **https://arturoaragon.github.io/RewindChess/**

1. Ivan publishes `website/` to the `gh-pages` branch with the commands in section 1.
2. Arturo chooses `gh-pages` / root in Settings → Pages (once).
3. The team opens the address and checks the site before it is final. Every later website change is published with the same commands.

### Navigation and link check

Before publishing, the site was served locally under the same path as GitHub Pages (`/RewindChess/`) and every page was opened at desktop (1280 px) and phone (390 px) width.

| Check | Result |
|---|---|
| `/RewindChess/` opens the Home page | OK |
| All 4 pages load, with styles and the shared header and footer | OK |
| Current page is marked in the menu on every page | OK |
| All links between the pages and the anchors (`#modes`, `#rewind`) work | OK, 6 link targets checked |
| Errors in the browser console | One 404: the browser asked for `/favicon.ico`. Fixed with `<link rel="icon" href="data:,">` in every page; checked again, no errors. |

After the site is online, the same check is done once on the real address:

- [ ] `https://arturoaragon.github.io/RewindChess/` opens Home
- [ ] Menu works on all 4 pages
- [ ] "Compare the modes" and "All rewind rules" open the right part of How to play
- [ ] Phone view checked on a real phone

## 5. Final website (Sprint 8)

**Final address:** https://rewind-chess.duckdns.org/ · **fallback:** https://arturoaragon.github.io/RewindChess/

### What changed for the download

In version 8 the app team put `RewindChess.exe` in the repository and the pictures and the font are inside the program. There is no GitHub Release, so the Download button now links straight to the file in `main`:

`https://github.com/arturoaragon/RewindChess/raw/main/RewindChess.exe`

The installation steps were shortened to "download, double-click". This replaces the GitHub Release plan from section 3.

### The first name was taken

The plan was `rewindchess.duckdns.org`. On 10 Dec it turned out that this name is already registered by another DuckDNS user: `nslookup rewindchess.duckdns.org` returned `212.191.80.165`, a server that is not GitHub. I had already published `website/CNAME` with this name, so I removed it right away and updated `gh-pages` again (the site stayed on the `github.io` address). Then I registered **`rewind-chess`** instead.

**Lesson:** check that the name is really ours and points to GitHub (`nslookup <name>.duckdns.org` → `185.199.108.153`) **before** adding `CNAME`.

### Publishing with DuckDNS – the order matters

If the custom domain is set before DuckDNS points to GitHub, the old address redirects to a name that does not work yet, and the site is down. So:

1. **Ivan – DuckDNS:** log in on duckdns.org, add the name `rewind-chess`, set its IPv4 to `185.199.108.153` (GitHub Pages) and click *update ip*. Check with `nslookup rewind-chess.duckdns.org`.
2. **Ivan – publish:** push `main` and update `gh-pages` with the commands from section 1. `website/CNAME` (one line: `rewind-chess.duckdns.org`) is now part of the site, so every update keeps the domain.
3. **Arturo – custom domain:** Settings → Pages → *Custom domain* → `rewind-chess.duckdns.org` → Save. When GitHub shows that the certificate is ready, tick **Enforce HTTPS**.

**If it does not work** (DNS check fails or no HTTPS after a day): Arturo removes the custom domain, Ivan deletes `website/CNAME`, commits and updates `gh-pages`. The site is back on the `github.io` address.

### Delivery check (done before publishing)

| Check | Result |
|---|---|
| All internal links, anchors and images on the 4 pages | OK |
| External links: repository, `RewindChess.exe` in `main`, `docs/user-guide.md` | The files exist in `main` |
| `RewindChess.exe` in the repository | 64-bit Windows GUI program; only needs Windows system libraries (GDI32, KERNEL32, SHELL32, USER32, WINMM, msvcrt) |
| "Nothing else is needed" in the instructions | Built version 8 and started it alone in an empty folder: the start screen opens with pieces and font, so the assets are really inside the program |
| Build steps on the website vs. README | Same commands |
| User guide linked from How to play | Link works, but the guide still says "Knight Step"; the game has **Knight Swap** – Filip has to fix the guide |

## Sources

- GitHub Docs – [Configuring a publishing source for your GitHub Pages site](https://docs.github.com/en/pages/getting-started-with-github-pages/configuring-a-publishing-source-for-your-github-pages-site)
- GitHub Docs – [Managing a custom domain for your GitHub Pages site](https://docs.github.com/en/pages/configuring-a-custom-domain-for-your-github-pages-site/managing-a-custom-domain-for-your-github-pages-site)
- Duck DNS – [spec](https://www.duckdns.org/spec.jsp)
