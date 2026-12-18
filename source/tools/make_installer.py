#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Drummatic: one self-contained web installer page (Web MIDI, Chrome / Edge).

  python tools/make_installer.py build/felucca-UNTESTED.fwsc build/installer.html

Hortator's installer (web/index_pkg.html, fm1pkg.js, fm1ota.js) with the package inlined as a data: URL, so the
single file works opened from disk (file://) or from any https host. Rebranded; no install counter, no web fonts:
the page fetches nothing.
"""
import base64
import json
import sys
from pathlib import Path

WEB = Path(__file__).resolve().parents[1] / "web"
sys.path.insert(0, str(WEB))
import make_site  # noqa: E402  (checked, strip_module)

COUNTER_OFF = """
function loadPageCounter() { return false; }
function counterOn() { return false; }
function countInstall() {}
"""

REBRAND = [
    ("<title>Install Hortator</title>", "<title>Install Drummatic</title>"),
    ('  <a class="back" href="../../">← Hortator: play it in the browser</a>\n', ""),
    ('<p class="silk">HORTATOR</p>', '<p class="silk">DRUMMATIC</p>'),
    ("<h1>Install Hortator on your FM-1</h1>", "<h1>Install Drummatic on your FM-1</h1>"),
    ("<p>Drum-machine firmware for the M-VAVE FM-1. It installs over USB from this page, in a few minutes.</p>",
     "<p>A synth drum machine for the M-VAVE FM-1: Latin, drums, analog and FM kits, all synthesized. It installs"
     " over USB from this page, in a few minutes.</p>"),
    ("<p>Hortator by DEADACTIVE, built on Felucca by Leo Kuroshita (@kurogedelic),",
     "<p>Drummatic, built on Hortator by DEADACTIVE and Felucca by Leo Kuroshita (@kurogedelic),"),
    ("Samples: Versilian Studios VSCO-2 Community Edition and\n      VCSL (CC0 1.0).",
     "All sounds are synthesized (oscillators, FM, noise, filters): no samples."),
    ('<p><span data-t="license"></span> <a href="../../source.tar.gz">Source code</a></p>',
     '<p><span data-t="license"></span></p>'),
    ('risk: "You install Hortator at your own risk', 'risk: "You install Drummatic at your own risk'),
    ('done: "Done. The FM-1 restarts with Hortator."', 'done: "Done. The FM-1 restarts with Drummatic."'),
    ("say(`Hortator ${meta.version}`);", "say(`Drummatic ${meta.version}: ready`);"),
    # no Web MIDI: say what to do in this browser (Brave turns it off, Firefox only on https, Safari has none)
    ('  if (!navigator.requestMIDIAccess) { sayK("nomidi"); return; }',
     '  if (!navigator.requestMIDIAccess) { say(noMidiHelp()); return; }'),
    ("const load = async () => {", """function noMidiHelp() {
  const ua = navigator.userAgent;
  if (navigator.brave || /Brave/.test(ua))
    return "Brave has Web MIDI switched off for this page. Click the site-settings icon left of the address, set MIDI"
      + " devices to Allow (or go to brave://settings/content/midiDevices and allow sites to ask), lower Shields for"
      + " this page if needed, then reload. Or open this page in Chrome or Edge.";
  if (/Firefox\\//.test(ua))
    return "Firefox allows firmware installs only from a web address (https), not from a saved file. Open this page"
      + " in Chrome, Edge or Brave instead.";
  if (/Safari\\//.test(ua) && !/Chrome|Chromium|Edg\\//.test(ua))
    return "Safari cannot talk to MIDI devices, so it cannot install firmware. Open this page in Chrome, Edge or"
      + " Brave on a computer.";
  return "This browser cannot talk to MIDI devices. Open this page in Chrome, Edge or Brave on a computer.";
}
const load = async () => {"""),
    # Drummatic's colours: the kits' red, orange, yellow, white on cream and a dark plate
    ("</style>", """  :root, :root[data-theme="dark"], :root:not([data-theme="light"]) { --backdrop: #202020; --ink: #EDEDED;
    --ink-soft: #B8B8B8; --card: #2B2B2B; --rule: #444444; --warn-bg: #3A3222; --warn-ink: #EAD9B5;
    --accent: #E8332A; --on-accent: #FFFFFF; }
  .plate { background: #202020; border-top: 10px solid; border-image:
    linear-gradient(90deg, #E8332A 25%, #F28C28 25% 50%, #F2C81E 50% 75%, #FFFFFF 75%) 1; border-radius: 0; }
  ol.steps > li::before { background: #E8332A; color: #FFFFFF; box-shadow: 0 2px 0 #202020; }
</style>"""),
    # one click: a single line and the Install button; the rest folded away
    ("""    <li><h2>Use Chrome or Edge</h2><p data-t="intro"></p></li>
    <li><h2>Connect the FM-1</h2><p data-t="direct"></p></li>
    <li>
      <h2>Install</h2>
      <p data-t="warn"></p>""", """    <li>
      <h2>Plug in the FM-1, click Install</h2>
      <p data-t="warn"></p>"""),
    ('<section class="notes" aria-label="Before you install">',
     '<details><summary>Help, recovery, going back</summary>\n  <p data-t="intro"></p><p data-t="direct"></p>\n'
     '  <section class="notes" aria-label="Before you install">'),
    ("""  </section>

  <details>
    <summary>Technical log</summary>""", """  </section></details>

  <details>
    <summary>Technical log</summary>"""),
    ('warn: "Keep the cable in and this page open until it says Done. The FM-1 restarts by itself."',
     'warn: "USB data cable, then the button. Allow MIDI when the browser asks. Keep this page open until it says'
     ' Done."'),
    ('<button id="go" disabled data-t="install"></button>',
     '<button id="go" disabled data-t="install" style="font-size:1.4em;padding:14px 48px"></button>'),
    ('intro: "Open this page in Chrome or Edge on a computer."',
     'intro: "Open this page in Chrome, Edge or Brave (MIDI allowed) on a computer. Safari cannot install."'),
]


def main(pkg, out):
    pkg, out = Path(pkg), Path(out)
    raw, product = make_site.checked(pkg)
    html = (WEB / "index_pkg.html").read_text(encoding="utf-8")
    for a, b in REBRAND:
        if html.count(a) != 1:
            raise SystemExit(f"index_pkg.html: {a[:50]!r} not found once; update make_installer.py")
        html = html.replace(a, b)
    lines = html.split("\n")                          # no web fonts: nothing fetched
    html = "\n".join(l for l in lines if "fonts.googleapis.com" not in l and "fonts.gstatic.com" not in l)
    lib = "\n".join(make_site.strip_module((WEB / f).read_text(encoding="utf-8"))
                    for f in ("fm1pkg.js", "fm1ota.js")) + COUNTER_OFF
    url = "data:application/octet-stream;base64," + base64.b64encode(pkg.read_bytes()).decode()
    meta = json.dumps({"version": sys.argv[3] if len(sys.argv) > 3 else "", "product": product, "pkg": url})
    html = html.replace("/*LIB*/", lib).replace("/*META*/", meta)
    out.write_text(html, encoding="utf-8")
    print(f"installer {out}  {out.stat().st_size} B, {product}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
