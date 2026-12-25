# For CI only, because it changes the manifests. Run it after `blood pkg fetch`.
# Blood 0.0.23 cannot build its own `ui` package for Linux when it is downloaded (blood#229), but it can when the package
# is part of the workspace. This copies the downloaded packages into the workspace, without their tests. `tui` and what it
# uses come too, because they share packages with `ui`.
for hash in $(sed -n "s/.*blake3:\([0-9a-f]*\).*/\1/p" package.lock); do
    d=${BLOOD_CACHE_DIR:-${XDG_CACHE_HOME:-$HOME/.cache}/blood}/v1/pkgs/$hash/
    n=$(sed -nE 's/^ *name: "([a-z_.]+)".*/\1/p' "$d/package.blood" | head -1)
    case "$n" in abi | ansi | color | fuzzy | terminal | tui | ui | ui.*) mkdir -p "pkg/${n//.//}"; cp -r "$d". "pkg/${n//.//}/" ;; esac
done
sed -i -E 's/, source: \.Blood//; s/, allow_callbacks: \[[^]]*\]//' $(git ls-files '*package.blood')
copied=$(ls pkg/{abi,ansi,color,fuzzy,terminal,tui,ui}/package.blood pkg/ui/*/package.blood)
sed -i -E 's/^ *test_deps: \[.*\]$//' $copied
sed -i 's#members: \[#members: ["pkg/abi", "pkg/ansi", "pkg/color", "pkg/fuzzy", "pkg/terminal", "pkg/tui", "pkg/ui", "pkg/ui/app", "pkg/ui/authority", "pkg/ui/doc", "pkg/ui/handoff", "pkg/ui/render_plan", "pkg/ui/tokens", #' workspace.blood
find pkg/abi pkg/ansi pkg/color pkg/fuzzy pkg/terminal pkg/tui pkg/ui -name '*_tests.blood' -delete
sed -i -E '/^ *Batch \{.*include: \["[^"]*_tests\.blood"/d' $copied
# A grant is only for a downloaded package.
sed -i '/^ *grants: /d' workspace.blood
# The lock file still names the downloaded packages, so make a new one, for the plugin in `examples/plugin`.
rm -f package.lock
blood pkg lock
