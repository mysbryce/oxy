# Plan

Work from top to bottom. Finish one task before starting the next.

**Now: task 10.** Done: tasks 1 to 7, and 11. Task 8 waits until we have a Mac. Task 9 is done for the webview, and its native half waits for a fix in Blood ([blood#229](https://github.com/anomalyco/blood/issues/229)).

1. **Install Blood on Windows.**
   Done when `blood new`, `blood test` and `blood run` work on a small test project.

2. **Open a native window.**
   Use Blood's `pkg/ui` to show a window with one switch.
   Done when the window opens on Windows and the switch works. Blood's Windows support is experimental, so we check this early.

3. **Open a webview window.**
   Choose how we get the WebView2 SDK, then show a local HTML page in a window.
   Done when the page appears and the window can resize and close.

4. **Connect JavaScript and Blood.**
   A button on the page calls a Blood function and shows the answer.
   Done when it works, and the page can call only the functions the app allows.

5. **Make one simple API for both front ends.**
   The app chooses native or webview, and the rest of its code stays the same.
   Done when one small example app runs both ways.

6. **Run tests automatically.**
   Avrea checks, lints and tests every change, and GitHub shows the result.
   Done when a broken change is marked as failed.

7. **Build the native components.**
   Write them as a tree, like Flutter and GPUI, with HTML tag names, React's prop names and style files.
   Start with text, button, text field, checkbox, switch and list, in Oxy's colors.
   Done when an example app shows them all.

8. **Support macOS.**
   Done when the example apps run there with both front ends.

9. **Support Linux.**
   Done when the example apps run there with both front ends.

10. **Add common desktop features.**
    Menus, file dialogs, notifications and a tray icon.
    Done when each one has an example on all three systems.

11. **Make the `oxy` command.**
    `oxy new` creates an app, `oxy dev` runs it, and `oxy build` makes the release version.
    `oxy dev` and `oxy build` also link a native app's style files, and point to the line when one has a mistake.
    Webview apps can use any web tools. `oxy dev` opens their dev server, and `oxy build` packs their built files.
    Done when a new user can go from nothing to a running app with it.

12. **Make installers.**
    Done when `oxy build` creates an installer for each system.

13. **Build the docs website.**
    Use the approved design.
    Done when it covers installing Oxy, a first app, both front ends and every component.

14. **Publish the first version.**
    Done when the changelog is written and the version is published.
