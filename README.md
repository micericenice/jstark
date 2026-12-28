# jstark

a TUI workspace and modal text editor written in C++20 w/ FTXUI and embedded lua 5.4.

<img width="844" height="566" alt="image" src="https://github.com/user-attachments/assets/a2a6a33a-9f53-40a0-8cae-559d3d703b35" />

## features
- **Modal text editor (`src/editor/`):** `NORMAL`, `INSERT`, `COMMAND`, and `REPL` modes. it shows line numbers and a block cursor. save, open, and quit with `:w`, `:e`, and `:q`.
- **Lua 5.4 and plugins (`src/lua/`, `src/api/`):** loads `init.lua` at startup. gives your Lua code a `jstark` table with `jstark.insert()`, `jstark.notify()`, `jstark.os()` and `jstark.lines()`.
- **StarkScript REPL (`src/lang/`):** press `Ctrl+R` to open it. you can set variables (`let x = 5 * 4`), do math, run editor macros (`insert("...")`), run shell commands (`sh ...`), and run lua inline (`lua ...`).
- **`:run` for several languages (`src/runner/`):** saves the file and runs `.py`, `.c`, `.cpp`, `.lua`, `.sh`, and `.vim` files. the output shows in the bottom drawer.
- **Syntax highlighting (`src/syntax/`):** highlights C/C++, python, lua, shell, and vimscript as you type.
- **Git view (`Ctrl+G`):** opens split view with `git log --graph --oneline` on one side and `git status --short` on the other.

## quick start
get `jstark.exe` and `init.lua` from the [`bin/`](bin/) folder or the [Releases]([https://github.com](https://github.com/micericenice/jstark/releases/tag/v1.0.0)) page. put both files in the same folder, then run:
```powershell
.\bin\jstark.exe
```

you can also open a file right away:
```powershell
.\bin\jstark.exe path\to\file.cpp
```

## keybinds & commands
| Key / Command | Action |
| :--- | :--- |
| `i` | enter `INSERT` mode |
| `Esc` | return to `NORMAL` mode |
| `h` `j` `k` `l` / arrow keys | move cursor |
| `:w <file>` | save file |
| `:e <file>` | open file |
| `:run` | save and run file |
| `Ctrl + R` | toggle StarkScript & Lua REPL drawer |
| `Ctrl + G` | Toggle Git commit graph & status panel |
| `:q` or `q` (Normal mode) | quit `jstark` |

## Project layout
```text
jstark/
├── bin/               # ready-to-run Windows build + init.lua
├── src/
│   ├── api/           # C++ bridge that Lua and script commands can call
│   ├── editor/        # the text buffer, cursor, and file reading/writing
│   ├── lang/          # StarkScript parser and evaluator
│   ├── lua/           # Lua 5.4 setup and bindings
│   ├── os/            # runs processes and checks files, cross-platform
│   ├── runner/        # runs a file in any language (:run)
│   └── syntax/        # highlighting for keywords, strings, and comments
├── init.lua           # Lua config loaded at startup
├── main.cpp           # FTXUI layout and the modal input loop
└── CMakeLists.txt     # CMake build file
```

## Building from Source
you need CMake 3.20 or newer and a C++20 compiler, like MinGW-w64 GCC or clang. you do not need to install FTXUI or Lua 5.4 yourself. CMake downloads them for you.

run these two commands from the project folder:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```


## additional notes
if you saved your test file or a file you saved on the program, the saved file might be inside your downloads folder (i mean, thats what i saw from my pov)
