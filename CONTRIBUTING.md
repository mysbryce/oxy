# Contributing to Oxy

Thank you for helping. By taking part, you agree to follow the [code of conduct](CODE_OF_CONDUCT.md).

## Before you start

- Look at the [plan](PLAN.md). Work on the current task is the most useful.
- For anything bigger than a small fix, open an issue first so we can agree on the idea.
- Use the words in the [glossary](GLOSSARY.md).
- Report security problems privately. See [SECURITY.md](SECURITY.md).

## Set up

Install Blood. On Windows, follow [Blood on Windows](https://github.com/anomalyco/blood/blob/dev/docs/windows-bootstrap.md). On macOS and Linux, follow the [Blood README](https://github.com/anomalyco/blood#readme).

On Linux, also install the system packages that [the Dockerfile of our tests](tests/linux/Dockerfile) lists.

On Windows, work in a Developer PowerShell for Visual Studio, so Blood can find the C++ headers. Get the packages once, then open the example windows to check that everything works:

```sh
blood pkg fetch
blood run native.main
blood run webview.main
blood run counter.native.main
blood run counter.webview.main
```

## Make a change

1. Fork the repository and create a branch.
2. Make your change. The code is in `pkg/oxy`; "Code layout" in [AGENTS.md](AGENTS.md) says what goes where. Add a test when you add or fix behavior. If people who use Oxy will notice the change, add a line under "Unreleased" in [CHANGELOG.md](CHANGELOG.md).
3. Run these and fix what they report:

   ```sh
   blood check
   blood lint pkg examples
   blood test
   ```

   If you changed something people can see or click, also run the window tests. They open and close the example apps:

   ```sh
   powershell -ExecutionPolicy Bypass -File tests/windows.ps1   # Windows
   python3 tests/linux.py                                       # Linux
   ```

   `blood test` includes the attack tests, which use [crip](https://github.com/drj613/crip) to make every call to the disk go wrong, one at a time. If you write code that saves files, add one to `attack_tests.blood`.

4. Open a pull request. Say what changed, why, and which systems you tested on. The tests start after a maintainer has looked at the change.

Keep each pull request to one topic.

## Change the docs or translate them

The website [oxy.bloodpkgs.org](https://oxy.bloodpkgs.org/) comes from the Markdown files in `site/content`, one folder for each language. It is made with React, and needs [Node.js](https://nodejs.org/) 24 or newer. To see your change while you write, run `npm install` and `npm run dev` in `site`.

- The English page is the original. A translation has the same headings in the same order, and a line with `[code]` where the English page has a code block.
- Correct a sentence that sounds wrong in your language, also when it says the same as the English one.
- For a new language, copy `site/content/en/words.json` into a folder with the language's code, translate it, and add the code to `LANGUAGES` in `site/src/languages.ts`. A page that is not there yet shows the English text.

`npm test` in `site` finds a missing word, heading or code block, and a link that leads nowhere.

## Commit messages

Write one line in the [Conventional Commits](https://www.conventionalcommits.org/) format:

```
feat(webview): open a window with a local page
fix(native): keep focus when a window is resized
docs: explain how to install Blood
```

## Versions

Versions are `MAJOR.MINOR.PATCH`, as in [Semantic Versioning](https://semver.org/):

- **MAJOR:** a change that breaks existing apps.
- **MINOR:** a new feature that breaks nothing.
- **PATCH:** a fix that breaks nothing.

Until 1.0.0, the numbers rise more slowly, because Oxy still has few features:

- **MINOR:** a change that breaks existing apps, or a large new part of Oxy, such as installers.
- **PATCH:** everything else, new features too.

There is no hurry to reach 1.0.0: after 0.9.0 comes 0.10.0, and 0.61.0 is fine too. Docs, tests and code that only moves do not change the version. All packages share one version. Pull requests do not change it: a maintainer does that after the merge.

## License

Oxy is licensed under [MIT](LICENSE-MIT) or [Apache 2.0](LICENSE-APACHE-2.0), at the user's choice. Unless you say otherwise, any contribution you submit is licensed the same way, with no extra terms.
