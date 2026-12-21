# forgeide

A small macOS project browser and programmer's editor in Avin. Open a directory or a single file from any working directory.

```sh
bin/forgeide
```

With no argument the launcher opens a welcome window. Click Open in the Project tool for the native macOS folder chooser, or press Cmd O for the file chooser. Pass a path to open it directly, or pass a dot to open the current directory. Cmd T opens Terminal.app in the folder of the file being edited, or at the project root with no file open, or your home directory when no folder is open. The launcher builds a missing binary. After source changes run `avin build -O0` from this repository to update it.

![forgeide with an Avin source file open](preview.png)

## Working with projects

Click a folder to expand or collapse it. Drag a tool's divider to resize it. Scroll over any pane independently. Click a file to open it in a tab. Opening a different folder keeps existing tabs. Cmd Shift O and New accept typed paths, including absolute paths, paths starting with `~/`, and paths relative to the project or your home directory when no project is open. A prompt takes the keyboard as it opens; Enter confirms, Escape cancels, and either gives the keyboard back to the editor. New creates an empty file immediately in an existing directory and refuses to overwrite an existing name. It uses a hard link from a temporary file, so creation requires the same filesystem.

| Shortcut | Action |
| --- | --- |
| Cmd O / Cmd Shift O | Choose a file / type a path |
| Cmd N / Cmd T | Create a file / launch Terminal.app |
| Cmd B / Cmd . / Cmd R | Toggle sidebar / show hidden items / refresh tree |
| Cmd S / Cmd W / Cmd Q | Save / close tab / quit |
| Cmd [ / Cmd ] | Previous / next tab |
| Cmd F / Cmd G | Find literal text / find next, wrapping |
| Cmd L | Go to a line or line:column, both starting at one |
| Cmd A / C / X / V | Select all / copy / cut / paste |
| Cmd Z / Cmd Shift Z | Undo / redo |
| Cmd arrows | Line or document boundaries |
| Shift arrows | Extend selection |
| Tab / Return | Insert two spaces / maintain indentation |

Cancel a discard prompt with Escape, then save the changed tabs individually. Cmd D at that prompt discards the affected changes, including **all dirty tabs** when quitting. Closing the window with unsaved edits asks the same way.

The project browser skips links and special files. Open accepts UTF-8 files up to 4 MiB with uniform LF or CRLF. Save checks the previous disk contents before atomic replacement. Changes arriving between that check and replacement can still race. Save does not preserve hard links and refuses multiply linked files. The editor is ui's code editor. Syntax highlighting uses ui-highlight's TextMate grammars, chosen by file extension: Avin, Literate Avin, Sysl, Python, JavaScript, Rust, JSON and the others it carries. Unknown extensions display as plain text. The lsp library converts UTF-16 column positions for Go to Line. Live server requests, completions and diagnostics are pending.

## Build and test

forgeide depends on the released [ui](https://github.com/avin-lang/ui) 0.0.8, [ui-highlight](https://github.com/avin-lang/ui-highlight) 0.0.4 and [lsp](https://github.com/avin-lang/lsp) 0.0.3. It needs Avin 0.0.81 or later, SDL3, and Oniguruma with its `pkg-config` file (`brew install oniguruma`). The font is Andale Mono with SFNSMono as a fallback.

```sh
avin build -O0
avin test -O0
SDL_VIDEO_DRIVER=dummy SDL_RENDER_DRIVER=software .avin/bin/forgeide main.avin --screenshot /tmp/forgeide.png
```

The screenshot command renders one frame and exits. The tests drive the shortcuts, the quit guard and the keyboard focus through a host that opens no window, and draw the window on ui's recording canvas.

## Tool windows

Use the bottom strip or Cmd 1 for Project, Cmd 2 for Structure and Cmd 3 for Open Files. Cmd B also toggles Project. Click a declaration to jump to its line or a file to switch tabs. Structure scans declarations heuristically while visible. It can miss symbols and include false positives.

Drag a divider to resize; a double-click on it puts its size back. In a tool's header, `>` cycles between left, right and bottom, `[]` maximizes or restores, and `-` hides. Escape restores the editor. Moving to an occupied edge hides the previous tool. Select its strip button to bring it back.

Changed sizes, positions and visibility are saved on normal exit in `~/Library/Application Support/forgeide/dock-v2` and shared across projects. Screenshots ignore preferences. Terminal still opens externally.
