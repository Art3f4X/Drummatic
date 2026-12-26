#!/bin/sh
# the approved site into $3 (run in source/): $1 = the builds commit that was tested, $2 = the version's name (v1.0).
# The firmware and the .exe are the very files that were tested, not a new build.
set -e
mkdir -p build "$3"
git show "$1:build.log" | grep -q "ok    image" || { echo "approve: that build has no image"; exit 1; }
if git show "$1:build.log" | grep -q "FAIL"; then echo "approve: that build failed"; exit 1; fi
git show "$1:felucca-UNTESTED.fwsc" > build/felucca-UNTESTED.fwsc
python tools/make_installer.py build/felucca-UNTESTED.fwsc build/installer.html "$2" build/index.html
sh tools/make_landing_site.sh "$3"
cp build/installer.html "$3/"
git show "$1:dev/Drummatic-installer.exe" > "$3/Drummatic-installer.exe"
touch "$3/.nojekyll"
