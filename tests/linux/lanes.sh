#!/usr/bin/env bash
# Runs topics at the same time, for a computer with many processors: bash tests/linux/lanes.sh [TOPIC...]
# `unit` is for Blood's own tests, and `website` for those of the website.
# Each one has a container of its own, with the image `oxy-ci` from the Dockerfile here, so they share no screen, no
# ports and no installed apps. Blood keeps what it has built in the shared `oxy-cache`, by the path of the folder, so each one
# sees its folder at a path of its own. The volumes `oxy-lane-*` stay, and the next run builds only what has changed.
set -u
cd "$(dirname "$0")/../.."
logs=$(mktemp -d)

lane() { # what to do in the container of a topic
    [ "$1" = fetch ] && echo 'blood cache prune --max-gb 20 && blood pkg fetch' && return # Blood never removes what it has built for the apps in /tmp
    if [ "$1" = website ]; then
        echo 'cd site && npm ci --no-audit --no-fund && npm test && npm run check && npm run build && npx playwright install --only-shell chromium && npm run test:browser'
        return
    fi
    echo 'blood pkg fetch && bash tests/linux/own_ui.sh > /dev/null'
    if [ "$1" = unit ]; then echo 'xvfb-run -a -s "-screen 0 1200x900x24" bash -c "openbox & blood test"'; else echo "python3 tests/linux.py $1"; fi
}

start() {
    sudo docker rm -f "oxy-lane-$1" > /dev/null 2>&1
    sudo docker run --rm --init --name "oxy-lane-$1" --privileged --shm-size 1g -e CI=1 -v "$PWD":/source:ro -v "oxy-lane-$1":/repo \
        -v oxy-cache:/home/tester/.cache -v oxy-npm:/home/tester/.npm -w /repo oxy-ci \
        bash -ec "rsync -a --delete --exclude node_modules /source/ /repo/; sudo mkdir -p /lanes/$1; sudo mount --bind /repo /lanes/$1; cd /lanes/$1; $(lane "$1")"
}

# The first one downloads the packages, so that the others find them.
start fetch || exit 1
for topic in ${*:-unit counter window several native webview bridge leaks desktop files system menu titlebar dev cli create updates react website}; do
    (SECONDS=0; start "$topic" > "$logs/$topic" 2>&1; code=$?
    { echo "::group::$topic: exit code $code, $SECONDS s"; cat "$logs/$topic"; echo "::endgroup::"; } > "$logs/$topic.all"
    cat "$logs/$topic.all"; exit $code) &
done
failed=0
for job in $(jobs -p); do wait "$job" || failed=$((failed + 1)); done
rm -rf "$logs"
[ $failed = 0 ] && echo "all lanes passed" || { echo "$failed lanes failed"; exit 1; }
