#!/bin/sh
# what the builds branch (GitHub Pages) holds, into $1 (run in source/): the approved site at the root, untouched, and
# this build in dev/. A failed build only leaves dev/ without a page: the public one stays as it is.
set -e
mkdir -p "$1"
git fetch -q origin site                                 # no site branch: stop here, the published one stays
git -C .. archive FETCH_HEAD | tar -x -C "$1"
rm -rf "$1/dev" && mkdir "$1/dev"
cp build/*.fwsc build/build*.log "$1/" 2>/dev/null || true
cp build/installer*.html "$1/dev/" 2>/dev/null || true
if sh tools/make_landing_site.sh "$1/dev"; then
  sed -i 's|<meta charset="utf-8">|&\n<meta name="robots" content="noindex">|; s|<title>|<title>TEST VERSION: |' "$1/dev/index.html"
fi
touch "$1/.nojekyll"
