# Plan

Work from top to bottom. Finish one task before starting the next.

**Now: nothing.** Done: tasks 1 to 7, 10 to 33 and 35 to 47. Task 8 waits until we have a Mac. Task 9 is done for the webview, and its native half waits for a fix in Blood ([blood#229](https://github.com/anomalyco/blood/issues/229)). Task 34 also waits for Blood ([blood#2249](https://github.com/anomalyco/blood/issues/2249)).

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
   Our own computer checks, lints and tests every change, Avrea those from other people, and GitHub shows the result.
   Done when a broken change is marked as failed.

7. **Build the native components.**
   Write them as a tree, like Flutter and GPUI, with HTML tag names, React's prop names and style files.
   Start with text, button, text field, checkbox, switch and list, in Oxy's colors.
   Done when an example app shows them all.

8. **Support macOS.**
   Done when the example apps run there with both front ends.

9. **Support Linux.**
   Done when the example apps run there with both front ends.

10. **Add file dialogs and notifications.**
    Both front ends call the same functions.
    Done when an example shows them on Windows and Linux.

11. **Make the `oxy` command.**
    `oxy new` creates an app, `oxy dev` runs it, and `oxy build` makes the release version.
    `oxy dev` and `oxy build` also link a native app's style files, and point to the line when one has a mistake.
    Webview apps can use any web tools. `oxy dev` opens their dev server, and `oxy build` packs their built files.
    Done when a new user can go from nothing to a running app with it.

12. **Let apps draw their own title bar, and make windows transparent.**
    An app can hide the system's title bar and mark which part of its own header moves the window.
    A window can also show what is behind it.
    Done when an example does both in both front ends, and the window still moves, resizes, snaps and closes.

13. **Let apps test themselves.**
    `oxy test` runs an app's unit tests, and its end-to-end tests: these open the real window, click, type and check what it shows.
    Both kinds are written in Blood, and need no other test library.
    Done when an example app has both kinds of test, in both front ends.

14. **Add safety rules.**
    A webview app lists what its page may do, as Tauri does: which functions, which files and folders, which websites.
    Everything that is not listed is refused.
    Done when tests show that a page cannot go past its rules.

15. **Support plugins.**
    A plugin is a Blood package that adds functions to an app. The safety rules also apply to it.
    Done when an example app uses a plugin from another repository.

16. **Give every app good defaults.**
    These work without any setup: opening the app again shows the window that is already open, the window comes back where it was, and the developer tools open only under `oxy dev`.
    `oxy new` also writes an `AGENTS.md` into the app, so that an AI agent knows the commands and functions.
    Done when tests show each one in both front ends, on Windows and Linux.

17. **Add the small features that most apps need.**
    Settings that stay after the app closes, opening a link or file in its own program, the clipboard, starting with the computer, a shortcut that works in every program, and a log file.
    Each one is a function call that needs no setup, and both front ends use the same one.
    Done when an example uses all of them on Windows and Linux.

18. **Let an app open several windows.**
    Such as a settings window next to the main one. All of them show the same state.
    Done when an example opens and closes a second window in both front ends.

19. **Keep passwords and tokens safe.**
    An app saves them encrypted, with what the system has for this, and a page cannot read them unless the app lets it.
    Done when an example saves and reads one on Windows and Linux.

20. **Add menus and a tray icon.**
    Done when an example shows them on Windows and Linux.

21. **Make installers.**
    `oxy build` makes several kinds: `.msi` for Windows, `.deb` for Linux, and a portable version for both that runs without installing.
    Done when tests install, update, run and remove an app on Windows and Linux.

22. **Let developers design the installer's window.**
    `oxy build` makes one `setup.exe` with a window of its own. It looks good without any work, and a developer can change its style or draw it themselves, the same way as the app.
    Done when an example installs itself from a window with its own look.

23. **Let apps update themselves, and open from a link.**
    `oxy build` signs each version, and an app installs only versions with the right signature. A link such as `my-app://open` starts the app.
    Done when an installed example updates itself and opens from a link.

24. **Make a logo and a banner.**
    Code draws both, in the approved colors. They are at the top of the README, on the website and on new apps.

25. **Add many native components.**
    Think of shadcn/ui and Radix: dialogs, menus, tabs, selects, sliders, tables, dates, toasts and more. Each one works with the keyboard and a screen reader, and looks good without any work. A developer can restyle it, or make other components from the same elements.
    Webview apps get none of this, because their developers choose their own components.
    Done when an example shows every one, and tests use them on Windows and Linux.

26. **Show a page made with Vite, React and TypeScript.**
    `oxy` writes the TypeScript types of the app's state and messages, so that the page and the Blood code cannot disagree.
    The Blood code and the page have a folder each, `src-oxy/` and `src-webview/`, in this example and in every new webview app.
    Done when `examples/react` runs with `oxy dev` and `oxy build`, and a mistake in a message stops its build.

27. **Build the docs website.**
    Use the approved design. It is easy to read, and it is there in several languages.
    Done when it is on GitHub Pages at `oxy.bloodpkgs.org`, a free name from [bloodpkgs.org](https://bloodpkgs.org/), and covers installing Oxy, a first app, both front ends and every component.

28. **Ask questions in `oxy create`.**
    It fills the terminal, asks one thing at a time, and makes a native app, a plain page, or a page with any framework of Vite.
    Done when the tests of a new app pass with every one of Vite's templates.

29. **Publish the first version.**
    Done when the changelog is written and people can download Oxy.

30. **Keep an app in the tray when its window closes.**
    Done when the example in `examples/desktop` stays open without a window and comes back, in both front ends on Windows and in the webview on Linux.

31. **Show pictures and hover cards in native apps.**
    Done when an installed app finds its pictures, and the components example shows a card with one.

32. **Search the docs on the website.**
    Done when a reader finds a page in every language, with the mouse or only the keyboard.

33. **Complete the native components.**
    Done when the example shows drawers, groups of fields and buttons, menu bars, tables that sort and the rest, and a style file can change every one of them.

34. **Add a text field with several lines to native apps.**
    Waits for Blood: its `ui` draws such a field, but does not send it the keyboard yet.
    Done when somebody can write a note of several lines in the components example, on Windows and Linux.

35. **Add charts, a navigation menu and windows from right to left.**
    Also groups of avatars, a fixed shape for an element, and the right mouse button on Linux.
    Done when the components example shows each one on Windows and Linux.

36. **Give every component its own page.**
    The website shows each component of a native app with pictures, examples, what it takes, its keys and its look. The `oxy` command also says when there is a newer Oxy.
    Done when every page is there in all five languages, and the pictures come from the examples on it.

37. **Show a whole app that somebody can learn from.**
    A chat with a native window, a WebSocket server and SQLite, in a repository of its own. What it needs and Oxy does not have yet, Oxy gets first.
    Done when the app works with its server, and the website shows it on a page with such apps.

38. **Give every app the same folders.**
    One folder for each job, in new apps, in the chat and on a page of the website.
    Done when somebody who knows one app finds everything in the next one.

39. **Show changes while the app runs.**
    `oxy dev` puts a new style or page into the open window, and opens the app again for new Blood code. `oxy init` puts Oxy into a web project that exists already.
    Done when a developer sees each change without a command, in both front ends.

40. **Follow the system's light and dark.**
    Oxy's theme has colors for both, and an app can name its own colors in one place.
    Done when every component can be read in both, and the website shows both.

41. **Give windows what people know from other apps.**
    Progress and a number in the taskbar, a smallest size, a fixed size and a window that stays in front.
    Done when both front ends have them, as far as each system allows it.

42. **Open files with the app.**
    A file dropped on the window, and a double click on a file of the app's own kind.
    Done when both work in both front ends, and the installers tell the system about the app's files.

43. **Say what is missing on a computer.**
    `oxy doctor` looks for everything that Oxy and Blood need, and says how to get it.
    Done when a new developer never has to guess why a build fails.

44. **What the first apps asked for** ([#15](https://github.com/mysbryce/oxy/issues/15)).
    Zoom, `is_maximized`, `reveal`, and pages that run only their own scripts.
    Done when each works on both systems and has a test there.

45. **Another website in the window.**
    `oxy.webview.View` shows one of the listed websites in a part of the window.
    Done when the website can reach neither the app nor its page, and the attack tests check that.

46. **Long lists in a native app.**
    Oxy draws only the rows near what the window shows.
    Done when a list of 1000 rows takes less than half the time.

47. **Quicker tests on Windows.**
    The longest topic becomes two that run at the same time.
    Done when a whole run ends sooner.
