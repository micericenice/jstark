# jstark

a TUI workspace and modal text editor written in C++ w/ FTXUI and embedded lua 5.4.

<img width="844" height="566" alt="image" src="https://github.com/user-attachments/assets/a2a6a33a-9f53-40a0-8cae-559d3d703b35" />

## Features

- **Modal Text Editor (`src/editor/`):** Vim-inspired `NORMAL`, `INSERT`, `COMMAND`, and `REPL` modes with line numbers, block cursor rendering, and file I/O (`:w`, `:e`, `:q`).
- **Embedded Lua 5.4 & Plugin API (`src/lua/`, `src/api/`):** Loads `init.lua` on startup and exposes a `jstark` global table (`jstark.insert()`, `jstark.notify()`, `jstark.os()`, `jstark.lines()`).
- **StarkScript REPL (`src/lang/`):** Built-in recursive-descent evaluator (`Ctrl+R`) supporting variables (`let x = 5 * 4`), math expressions, editor macros (`insert("...")`), shell commands (`sh ...`), and inline Lua (`lua ...`).
- **Polyglot `:run` Runner (`src/runner/`):** Saves and executes `.py`, `.c`, `.cpp`, `.lua`, `.sh`, and `.vim` files directly into the bottom output drawer.
- **Syntax Highlighting (`src/syntax/`):** Real-time token highlighting for C/C++, Python, Lua, Shell, and Vimscript.
- **Git Visualizer (`Ctrl+G`):** Split-pane view showing `git log --graph --oneline` and `git status --short`.

## Quick Start

Download `jstark.exe` and `init.lua` from the [`bin/`](bin/) folder or the [Releases](https://github.com) page, keep them in the same directory, and run:

```powershell
.\bin\jstark.exe
```

You can also open a file directly from the command line:

```powershell
.\bin\jstark.exe path\to\file.cpp
```

## Keybindings & Commands

| Key / Command | Action |
| :--- | :--- |
| `i` | Enter `INSERT` mode |
| `Esc` | Return to `NORMAL` mode |
| `h` `j` `k` `l` / Arrow keys | Move cursor |
| `:w <file>` | Save file |
| `:e <file>` | Open file |
| `:run` | Save and execute the current file |
| `Ctrl + R` | Toggle the StarkScript & Lua REPL drawer |
| `Ctrl + G` | Toggle the Git commit graph & status panel |
| `:q` or `q` (Normal mode) | Quit `jstark` |

## Project Structure

```text
jstark/
├── bin/               # Prebuilt standalone Windows binary & init.lua
├── src/
│   ├── api/           # C++ bridge exposed to Lua and scripting commands
│   ├── editor/        # Text buffer, cursor state, and file I/O
│   ├── lang/          # StarkScript recursive-descent parser & evaluator
│   ├── lua/           # Lua 5.4 VM setup and bindings
│   ├── os/            # Cross-platform process execution & file checks
│   ├── runner/        # Multi-language file execution (:run)
│   └── syntax/        # Multi-language keyword, string, and comment highlighter
├── init.lua           # Startup Lua configuration
├── main.cpp           # FTXUI layout and modal input loop
└── CMakeLists.txt     # CMake build configuration
```

## Building from Source

Requires CMake 3.20+ and a C++20 compiler (MinGW-w64 GCC or Clang). FTXUI and Lua 5.4 are fetched automatically via CMake `FetchContent`.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## License

MIT
