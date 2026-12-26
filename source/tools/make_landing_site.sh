#!/bin/sh
# the landing page's site (GitHub Pages: the builds branch) into $1, from build/ (run in source/ after make_installer.py)
set -e
mkdir -p "$1/landing"
cp build/index.html "$1/index.html"
cp build/felucca-UNTESTED.fwsc "$1/drummatic.fwsc"
cp web/landing/* "$1/landing/"
for f in edit env-adsr fx; do cp "docs/img/$f.png" "$1/landing/"; done
cp ../Drummatic-Tutorial.pdf "$1/landing/"
