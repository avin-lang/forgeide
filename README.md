# forgeide

A small macOS project browser and programmer's editor in Avin. Open a directory or a single file from any working directory.

```sh
~/stuff/codex/forgeide/bin/forgeide
```

With no argument the launcher opens a welcome window. Click Open or press Cmd O for the native macOS file and folder chooser. Pass a path to open it directly, or pass a dot to open the current directory. Cmd T opens Terminal.app at the project root or your home directory when no folder is open. It builds a missing binary. After source changes run `avin build -O0` from this repository to update it.

![forgeide with an Avin source file open](preview.png)

## Working with projects

Click a folder to expand or collapse it. Drag the sidebar divider to resize. Scroll over either pane independently. Click a file to open it in a tab. Opening a different folder keeps existing tabs. Cmd Shift O and New accept typed paths, including absolute paths, paths starting with `~/`, and paths relative to the project or your home directory when no project is open. Enter confirms and Escape cancels. New creates an empty file immediately in an existing directory and refuses to overwrite an existing name. It uses a hard link from a temporary file, so creation requires the same filesystem.

| Shortcut | Action |
| --- | --- |
| Cmd O / Cmd Shift O | Choose a file or folder / type a path |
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

Cancel a discard prompt with Escape, then save the changed tabs individually. Cmd D at that prompt discards the affected changes, including **all dirty tabs** when quitting.

The project browser skips links and special files. Open accepts UTF-8 files up to 4 MiB with uniform LF or CRLF. Save checks the previous disk contents before atomic replacement. Changes arriving between that check and replacement can still race. Save does not preserve hard links and refuses multiply linked files. Syntax highlighting uses Sysl highlighter through the sibling Avin binding. The editor embeds Avin and Literate Avin TextMate grammars and uses bundled grammars for Sysl, Python, JavaScript, Rust, JSON and other recognized file extensions. Unknown extensions display as plain text. The local LSP library converts UTF-16 column positions for Go to Line. Live server requests, completions and diagnostics are pending.

## Build and test

The workspace uses sibling ui, editor and highlighter checkouts, plus ../../../dev/avin-lang/lsp from this repository. Tested with Avin 0.0.60, Sysl 0.20.1 with SDL3 and Oniguruma on macOS. The font is Andale Mono with SFNSMono as a fallback.

```sh
avin build -O0
avin test -O0
(cd ../editor && avin test -O0)
SDL_VIDEO_DRIVER=dummy SDL_RENDER_DRIVER=software bin/forgeide main.avin --screenshot /tmp/forgeide.png
```

The screenshot command renders one frame and exits. See ../sysl-findings.md for binding and desktop testing limitations.

## Tool windows

Use the bottom strip or Cmd 1 for Project, Cmd 2 for Structure and Cmd 3 for Open Files. Cmd B also toggles Project. Click a declaration to jump to its line or a file to switch tabs. Structure scans declarations heuristically while visible. It can miss symbols and include false positives.

Drag a divider to resize. In a tool's header, `>` cycles between left, right and bottom, `[]` maximizes or restores, and `-` hides. Escape restores the editor. Moving to an occupied edge hides the previous tool. Select its strip button to bring it back.

Changed sizes, positions and visibility are saved on normal exit in `~/Library/Application Support/forgeide/docks-v1` and shared across projects. Screenshots ignore preferences. Terminal still opens externally.
