#!/usr/bin/env python3
"""TUTORIAL.md into README.md (between the tutorial:start / tutorial:end markers), then the PDF again.
Edit TUTORIAL.md, then:   python source/tools/sync_readme.py          (--no-pdf: the README only)"""
import re, subprocess, sys
from pathlib import Path

root = Path(__file__).resolve().parents[2]
tut = (root / "TUTORIAL.md").read_text(encoding="utf-8")
readme = (root / "README.md").read_text(encoding="utf-8")
m = re.search(r"(<!-- tutorial:start[^\n]*-->\n)(.*?)(<!-- tutorial:end -->)", readme, re.S)
if not m:
    sys.exit("sync_readme: README.md has no <!-- tutorial:start --> ... <!-- tutorial:end --> markers")
body = tut[tut.index("## Contents"):].rstrip() + "\n"       # (the tutorial's own intro: the README has its own)
body = body.replace("## Contents\n\n", "## Contents\n\n- [Install](#install-2-minutes)\n", 1)
body = re.sub(r"(\n\d+\. \[Quick reference card\]\([^)]*\)\n)",
              r"\1- [Build it yourself](#build-it-yourself) · [Credits](#credits) · [The synth engine](#the-synth-engine)\n",
              body, count=1)
new = readme[:m.start(2)] + body + readme[m.end(2):]
if new != readme:
    (root / "README.md").write_text(new, encoding="utf-8")
    print("README.md: the tutorial updated")
else:
    print("README.md: already up to date")
if "--no-pdf" not in sys.argv:
    subprocess.run([sys.executable, str(root / "source/tools/make_tutorial_pdf.py")], check=True)
