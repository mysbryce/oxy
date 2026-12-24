#!/bin/sh
# Puts the docs website on GitHub Pages. Run it on `main`, after a merge. The branch `gh-pages` has only what `npm run build` makes,
# so each time one new commit takes the place of the old one.
set -e
cd "$(dirname "$0")"
from=$(git rev-parse --short HEAD) to=$(git remote get-url origin) name=$(git config user.name) email=$(git config user.email)
rm -rf out
npm ci --no-audit --no-fund
npm run build
cd out/client
# A browser keeps a page for up to ten minutes, and an old page needs its own style and script. So the files of the last
# publication stay for one more, and `assets.txt` says which ones are from this one.
ls assets > assets.txt
git clone -q --depth 1 -b gh-pages "$to" ../before
(cd ../before && cat assets.txt 2>/dev/null || ls assets) | while read -r file; do cp -rn "../before/assets/$file" assets/ || true; done
git init -q -b gh-pages
git add -A
git -c user.name="$name" -c user.email="$email" commit -q -m "docs: publish the website from $from"
git push -f "$to" gh-pages
rm -rf .git
