#!/bin/sh
# Puts the docs website on GitHub Pages. Run it on `main`, after a merge. The branch `gh-pages` has only what `site.main` makes,
# so each time one new commit takes the place of the old one.
set -e
cd "$(dirname "$0")/.."
from=$(git rev-parse --short HEAD) to=$(git remote get-url origin) name=$(git config user.name) email=$(git config user.email)
rm -rf site/out
blood run site.main
cd site/out
git init -q -b gh-pages
git add -A
git -c user.name="$name" -c user.email="$email" commit -q -m "docs: publish the website from $from"
git push -f "$to" gh-pages
rm -rf .git
