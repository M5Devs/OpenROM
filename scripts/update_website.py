#!/usr/bin/env python3
"""Generate the openrom.sourceforge.io redirect page.

The SourceForge web space is now only a forwarding address: the project site
lives at https://openroms.github.io/ and the marketplace at
https://openrom-store.pages.dev/. SourceForge keeps hosting the release
binaries and plugins, which this script never touches.

The same page is written to the repository root (uploaded by
deploy_website_sf.yml) and to docs/ (published by the GitHub Pages workflow).
"""

from pathlib import Path

REDIRECT_TARGET = "https://openroms.github.io/"
STORE_URL = "https://openrom-store.pages.dev/"
DOWNLOAD_URL = "https://openrom-store.pages.dev/download"
DOCS_URL = "https://openroms.github.io/Docs/"

OUTPUTS = (Path("index.html"), Path("docs/index.html"))

PAGE = """<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>OpenROM has moved to openroms.github.io</title>
<meta name="description" content="The OpenROM website has moved to https://openroms.github.io/">
<meta name="robots" content="noindex, follow">
<meta http-equiv="refresh" content="0; url=https://openroms.github.io/">
<link rel="canonical" href="https://openroms.github.io/">
<link rel="icon" type="image/svg+xml" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'%3E%3Crect width='64' height='64' rx='14' fill='%230a0a0f'/%3E%3Cpath d='M32 10.5 50.5 21v20.5L32 52 13.5 41.5V21Z' fill='none' stroke='%23e94560' stroke-width='3.2'/%3E%3Ccircle cx='32' cy='31.5' r='8' fill='none' stroke='%239b59ff' stroke-width='3.2'/%3E%3C/svg%3E">
<script>location.replace("https://openroms.github.io/");</script>
<style>
  :root {
    color-scheme: dark;
    --bg: #0a0a0f;
    --text: #e7e7f2;
    --muted: #8a8aa4;
    --red: #e94560;
    --purple: #9b59ff;
    --cyan: #00d4ff;
    --border: rgba(255, 255, 255, 0.1);
  }
  * { box-sizing: border-box; }
  body {
    margin: 0;
    min-height: 100vh;
    display: grid;
    place-items: center;
    padding: 2rem 1.25rem;
    background:
      radial-gradient(38rem 26rem at 20% 0%, rgba(233, 69, 96, 0.16), transparent 62%),
      radial-gradient(34rem 24rem at 80% 10%, rgba(0, 212, 255, 0.12), transparent 60%),
      var(--bg);
    color: var(--text);
    font-family: "Inter", ui-sans-serif, system-ui, -apple-system, "Segoe UI", sans-serif;
    line-height: 1.65;
    -webkit-font-smoothing: antialiased;
  }
  main { max-width: 34rem; text-align: center; }
  .mark { width: 68px; height: 68px; margin-bottom: 1.5rem; }
  h1 {
    margin: 0;
    font-size: clamp(1.6rem, 4vw, 2.1rem);
    font-weight: 650;
    letter-spacing: -0.02em;
    line-height: 1.2;
  }
  p { margin: 0.9rem 0 0; color: var(--muted); font-size: 0.95rem; }
  .cta {
    display: inline-flex;
    align-items: center;
    gap: 0.5rem;
    margin-top: 1.75rem;
    padding: 0.75rem 1.3rem;
    border-radius: 0.75rem;
    background: linear-gradient(120deg, var(--red), var(--purple));
    color: #fff;
    font-weight: 600;
    font-size: 0.95rem;
    text-decoration: none;
    box-shadow: 0 14px 36px -18px rgba(233, 69, 96, 0.9);
  }
  .cta:hover { filter: brightness(1.07); }
  .links { margin-top: 1.9rem; font-size: 0.85rem; }
  a { color: var(--cyan); text-decoration: none; }
  a:hover { text-decoration: underline; }
  .note {
    margin-top: 2rem;
    padding-top: 1.25rem;
    border-top: 1px solid var(--border);
    font-size: 0.8rem;
    color: var(--muted);
  }
  .spinner {
    display: inline-block;
    width: 0.6rem;
    height: 0.6rem;
    margin-right: 0.4rem;
    border-radius: 999px;
    background: var(--cyan);
    animation: pulse 1.1s ease-in-out infinite;
    vertical-align: 0.1em;
  }
  @keyframes pulse { 50% { opacity: 0.25; } }
  @media (prefers-reduced-motion: reduce) { .spinner { animation: none; } }
</style>
</head>
<body>
<main>
  <svg class="mark" viewBox="0 0 64 64" aria-hidden="true">
    <defs>
      <linearGradient id="g" x1="10" y1="6" x2="54" y2="58" gradientUnits="userSpaceOnUse">
        <stop offset="0" stop-color="#e94560"/>
        <stop offset="1" stop-color="#9b59ff"/>
      </linearGradient>
    </defs>
    <path d="M32 4.5 55.7 18v27L32 58.5 8.3 45V18Z" fill="none" stroke="url(#g)" stroke-width="3.5" stroke-linejoin="round"/>
    <path d="M32 22a10 10 0 1 0 0 20 10 10 0 0 0 0-20Zm0 4.5a5.5 5.5 0 1 1 0 11 5.5 5.5 0 0 1 0-11Z" fill="url(#g)"/>
  </svg>

  <h1>OpenROM has a new home</h1>
  <p><span class="spinner" aria-hidden="true"></span>Redirecting to <strong>openroms.github.io</strong>&hellip;</p>

  <a class="cta" href="https://openroms.github.io/">Continue to the website</a>

  <p class="links">
    <a href="https://openrom-store.pages.dev/download">Download</a> &middot;
    <a href="https://openrom-store.pages.dev/">Marketplace</a> &middot;
    <a href="https://openroms.github.io/Docs/">Documentation</a> &middot;
    <a href="https://github.com/M5Devs/OpenROM">GitHub</a>
  </p>

  <p class="note">
    If the redirect does not start, follow the link above. SourceForge still hosts the release
    binaries and plugins, and every download is also available from the
    <a href="https://openrom-store.pages.dev/download">marketplace download page</a>.
  </p>

  <noscript>
    <p class="note">JavaScript is disabled, so use the <a href="https://openroms.github.io/">direct link</a>.</p>
  </noscript>
</main>
</body>
</html>
"""


def generate_html() -> str:
    """Return the redirect page; kept importable so tests can assert on it."""
    return PAGE


def main() -> None:
    html = generate_html()
    for path in OUTPUTS:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(html, encoding="utf-8")
        print(f"Generated {path} ({len(html):,} bytes) -> {REDIRECT_TARGET}")


if __name__ == "__main__":
    main()
