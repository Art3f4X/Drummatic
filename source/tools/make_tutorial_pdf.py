#!/usr/bin/env python3
"""TUTORIAL.md -> Drummatic-Tutorial.pdf: Markdown to a styled HTML page, printed by Chrome / Edge / Brave headless.
    python source/tools/make_tutorial_pdf.py        (run in the repo's root)"""
import os, re, shutil, subprocess, sys
from pathlib import Path
import markdown

root = Path(__file__).resolve().parents[2]
md = (root / "TUTORIAL.md").read_text(encoding="utf-8")
body = markdown.markdown(md, extensions=["tables", "toc", "sane_lists"])
body = re.sub(r'<h2 id="(\d+)-', r'<h2 class="ch" id="\1-', body)            # chapters: a new page each
CSS = """
@page { size: A4; margin: 16mm 15mm 18mm 15mm; }
body { font-family: "Segoe UI", Helvetica, Arial, sans-serif; font-size: 10.5pt; line-height: 1.45; color: #202020; }
h1 { font-size: 30pt; margin: 0 0 4mm; border-bottom: 3mm solid; border-image: linear-gradient(90deg,#2EB1E3 25%,#E8332A 25% 50%,#F28C28 50% 75%,#ddd 75%) 1; }
h2 { font-size: 18pt; margin-top: 0; padding: 2mm 3mm; background: #202020; color: #FFEFC4; border-radius: 2mm; }
h2.ch { break-before: page; }
h3 { font-size: 13pt; margin: 6mm 0 2mm; color: #E8332A; }
table { border-collapse: collapse; width: 100%; margin: 2mm 0 4mm; font-size: 9.5pt; break-inside: avoid; }
th { background: #FFEFC4; text-align: left; }
th, td { border: 0.3mm solid #999; padding: 1.2mm 2mm; vertical-align: top; }
img { max-width: 100%; image-rendering: pixelated; }
p > img { margin-right: 3mm; }
p:has(img) { break-inside: avoid; }
blockquote { margin: 3mm 0; padding: 2mm 4mm; background: #FFEFC4; border-left: 2mm solid #F28C28; }
code { background: #eee; padding: 0 1mm; }
hr { display: none; }
a { color: #202020; }
"""
html = f'<!DOCTYPE html><html><head><meta charset="utf-8"><title>Drummatic tutorial</title><style>{CSS}</style></head><body>{body}</body></html>'
page = root / "Drummatic-Tutorial.html"
page.write_text(html, encoding="utf-8")
browsers = [shutil.which(b) for b in ("msedge", "chrome", "google-chrome", "brave")] + [
    r"C:\Program Files\Google\Chrome\Application\chrome.exe", r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
    r"C:\Program Files\BraveSoftware\Brave-Browser\Application\brave.exe"]
exe = next(b for b in browsers if b and os.path.exists(b))
pdf = root / "Drummatic-Tutorial.pdf"
subprocess.run([exe, "--headless=new", "--disable-gpu", "--no-pdf-header-footer", "--allow-file-access-from-files",
                f"--print-to-pdf={pdf}", page.as_uri()], check=True, capture_output=True, timeout=120)
page.unlink()
print(pdf, pdf.stat().st_size, "B")
