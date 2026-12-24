# For CI only, because it changes the manifests. Run it after `blood pkg fetch`.
# Blood 0.0.21 cannot build its own `ui` package for Linux when it is downloaded (blood#229), but it can when the package
# is part of the workspace. This copies the downloaded packages into the workspace, without their tests.
for d in .blood/pkgs/*/; do
    n=$(sed -nE 's/^ *name: "([a-z_.]+)".*/\1/p' "$d/package.blood" | head -1)
    case "$n" in abi | color | ui | ui.*) mkdir -p "pkg/${n//.//}"; cp -r "$d". "pkg/${n//.//}/" ;; esac
done
sed -i -E 's/, source: \.Blood//; s/, allow_callbacks: \[[^]]*\]//' $(git ls-files '*package.blood')
sed -i -E 's/^ *test_deps: \[.*\]$//' pkg/abi/package.blood pkg/color/package.blood pkg/ui/package.blood pkg/ui/*/package.blood
sed -i 's#members: \[#members: ["pkg/abi", "pkg/color", "pkg/ui", "pkg/ui/app", "pkg/ui/authority", "pkg/ui/doc", "pkg/ui/handoff", "pkg/ui/render_plan", "pkg/ui/tokens", #' workspace.blood
find pkg/abi pkg/color pkg/ui -name '*_tests.blood' -delete
sed -i -E '/^ *Batch \{.*include: \["[^"]*_tests\.blood"/d' pkg/abi/package.blood pkg/color/package.blood pkg/ui/package.blood pkg/ui/*/package.blood
# The lock file still names the downloaded packages, so make a new one, for the plugin in `examples/plugin`.
rm -f package.lock
blood pkg lock
