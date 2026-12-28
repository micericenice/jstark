#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include "src/editor/Editor.h"
#include "src/lang/Interpreter.h"
#include "src/runner/runner.h"
#include <string>
#include "src/os/Platform.h"
#include "src/api/EditorAPI.h"
#include "src/lua/LuaEngine.h"


#include "src/syntax/SyntaxHighlighter.h"

using namespace ftxui;

enum class Mode { NORMAL, INSERT, COMMAND, REPL };

std::vector<std::string> getGitInfo() {
    std::vector<std::string> out = {" [Recent Commits] "};
    FILE* pipe =_popen("git log --graph --oneline -n 8 2>&1", "r");
    if (!pipe) return {"git not available"};
    char buf[256];
    while (std::fgets(buf, sizeof(buf), pipe)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
        out.push_back(line);
    }
    _pclose(pipe);

    out.push_back("");
    out.push_back(" [Modified Files] ");
    FILE* st = _popen("git status --short 2>&1", "r");
    if (st) {
        while (std::fgets(buf, sizeof(buf), st)) {
            std::string line(buf);
            while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) line.pop_back();
            out.push_back(line);
        }
        _pclose(st);
    }
    return out;
}

int main(int argc, char* argv[]) {
    auto screen = ScreenInteractive::FixedSize(100, 28);
    screen.TrackMouse(false);
    Mode mode = Mode::NORMAL;
    Editor editor;
    if (argc > 1) editor.loadFile(argv[1]);

    std::string cmd_buffer = "";
    std::string status_msg = "";

    EditorAPI api(editor, status_msg);
    LuaEngine lua_engine(api);
    lua_engine.runFile("init.lua");

    Interpreter interpreter;
    runner code_runner;
    SyntaxHighlighter highlighter;
    bool show_repl = false;
    std::string repl_input = "";
    bool show_git = false;
    std::vector<std::string> git_lines;
    std::vector<std::string> repl_history = {"StarkScript REPL ready (try: let x = 5 * 4 or insert(\"hi\"))"};

    auto renderer = Renderer([&] {
        std::string badge = (mode == Mode::NORMAL) ? " NORMAL " :
                            (mode == Mode::INSERT) ? " INSERT " :
                            (mode == Mode::COMMAND) ? " COMMAND " : " REPL ";
        Color badge_color = (mode == Mode::NORMAL) ? Color::Red :
                            (mode == Mode::INSERT) ? Color::Yellow :
                            (mode == Mode::COMMAND) ? Color::Cyan : Color::Green;

        Elements doc_lines;
        const auto& lines = editor.getLines();
        int crow = editor.getCursorRow();
        int ccol = editor.getCursorCol();

        for (int i = 0; i < static_cast<int>(lines.size()); i++) {
            Element line_num = text(std::to_string(i + 1) + " ") | dim | size(WIDTH, EQUAL, 4);

            if (i == crow) {
                std::string before = lines[i].substr(0, ccol);
                std::string cursor_char = (ccol < static_cast<int>(lines[i].size()))
                                        ? std::string(1, lines[i][ccol]) : " ";
                std::string after = (ccol + 1 < static_cast<int>(lines[i].size()))
                                        ? lines[i].substr(ccol + 1) : "";

                doc_lines.push_back(hbox({
                    line_num,
                    text(before),
                    text(cursor_char) | inverted,
                    text(after)
                }));
            } else {
                doc_lines.push_back(hbox({line_num, highlighter.highlightLine(lines[i], editor.getFilename())}));
            }
        }

        Element editor_area = vbox(std::move(doc_lines)) | frame | flex;
        if (show_git) {
            Elements g_elems;
            for (const auto& gl : git_lines) g_elems.push_back(text(gl) | dim);
            Element git_panel = vbox({
                text(" Git Visualizer (Ctrl+G) ") | bold | color(Color::RedLight),
                separator(),
                vbox(std::move(g_elems)) | frame | flex
            }) | border | size(WIDTH, EQUAL, 42);

            editor_area = hbox({editor_area, git_panel}) | flex;
        }

        Element repl_panel = text("");
        if (show_repl) {
            Elements hist_lines;
            int start = std::max(0, static_cast<int>(repl_history.size()) - 4);
            for (int i = start; i < static_cast<int>(repl_history.size()); ++i) {
                hist_lines.push_back(text("  " + repl_history[i]) | dim);
            }
            repl_panel = vbox({
                separator(),
                text(" StarkScript REPL (Ctrl+R to close, Esc for Normal) ") | bold | color(Color::Yellow),
                vbox(std::move(hist_lines)),
                hbox({text(" > ") | bold | color(Color::Cyan), text(repl_input), text(" ") | inverted})
            });
        }

        Element bottom_info = (mode == Mode::COMMAND)
            ? text(" :" + cmd_buffer) | bold | flex
            : text("  " + editor.getFilename() + " | Ln " + std::to_string(crow + 1) +
                    ", Col " + std::to_string(ccol + 1) + " | " + status_msg) | dim | flex;

        return vbox({
            text(" jstark // v0.3 ") | bold | color(Color::Yellow),
            separator(),
            editor_area,
            repl_panel,
            hbox({
                text(badge) | bold | bgcolor(badge_color) | color(Color::Black),
                bottom_info,
            })
        }) | border;
    });

    auto app = CatchEvent(renderer, [&](Event event) {
        if (event.is_mouse()) return true;

        if (event == Event::Escape) {
            mode = Mode::NORMAL;
            return true;
        }

        if (event == Event::Special({18})) { // Ctrl + R (R = 18th letter)
            show_repl = !show_repl;
            mode = show_repl ? Mode::REPL : Mode::NORMAL;
            return true;
        }

        if (event == Event::Special({7})) { // Ctrl+G (G = 7th letter)
            show_git = !show_git;
            if (show_git) git_lines = getGitInfo();
            return true;
        }


        if (event == Event::ArrowUp)    { editor.moveUp(); return true;}
        if (event == Event::ArrowDown)  { editor.moveDown(); return true;}
        if (event == Event::ArrowLeft)  { editor.moveLeft(); return true;}
        if (event == Event::ArrowRight) { editor.moveRight(); return true;}

        if (mode == Mode::NORMAL) {
            if (event == Event::Character('i')) { mode = Mode::INSERT; return true; }
            if (event == Event::Character('q')) { screen.ExitLoopClosure()(); return true; }
            if (event == Event::Character(':')) {
                mode = Mode::COMMAND;
                cmd_buffer = "";
                status_msg = "";
                return true;
            }

            if (event == Event::Character('h')) { editor.moveLeft(); return true; }
            if (event == Event::Character('j')) { editor.moveDown(); return true; }
            if (event == Event::Character('k')) { editor.moveUp(); return true; }
            if (event == Event::Character('l')) { editor.moveRight(); return true; }
        } else if (mode == Mode::INSERT) {
            if (event.is_character()) {
                std::string ch = event.character();
                if (ch.size() == 1 && ch[0] >= 32 && ch[0] <= 126) {
                    editor.insertChar(ch[0]);
                }
                return true;
            }
            if (event == Event::Return) { editor.insertNewline(); return true; }
            if (event == Event::Backspace) { editor.backspace(); return true; }
        } else if (mode == Mode::COMMAND) {
            if (event == Event::Return) {
                if (cmd_buffer == "q") {
                    screen.ExitLoopClosure()();
                } else if (cmd_buffer == "w") {
                    status_msg = editor.saveFile() ? "Saved!" : "Error: No filename (use :w <file>)";
                } else if (cmd_buffer.rfind("w ", 0) == 0) {
                    std::string path = cmd_buffer.substr(2);
                    status_msg = editor.saveFile(path) ? "Saved " + path : "Failed to save " + path;
                } else if (cmd_buffer.rfind("e ", 0) == 0) {
                    std::string path = cmd_buffer.substr(2);
                    status_msg = editor.loadFile(path) ? "Opened " + path : "File not found: " + path;
                } else if (cmd_buffer == "run") {
                    if (!editor.saveFile()) {
                        status_msg = "Save first (:w <file>) before :run";
                    } else {
                        show_repl = true;
                        repl_history.push_back("$ run " + editor.getFilename());
                        for (const auto& out_line : code_runner.runFile(editor.getFilename())) {
                            repl_history.push_back("  " + out_line);
                        }
                        status_msg = "Executed " + editor.getFilename();
                    }
                } else {
                    status_msg = "Unknown command: " + cmd_buffer;
                }
                mode = Mode::NORMAL;
                return true;
            }
            if (event == Event::Backspace) {
                if (!cmd_buffer.empty()) cmd_buffer.pop_back();
                else mode = Mode::NORMAL;
                return true;
            }
            if (event.is_character()) {
                std::string ch = event.character();
                if (ch.size() == 1 && ch[0] >= 32 && ch[0] <= 126) {
                    cmd_buffer += ch[0];
                }
                return true;
            }
        } else if (mode == Mode::REPL) {
            if (event == Event::Return) {
                if (!repl_input.empty()) {
                    repl_history.push_back("> " + repl_input);
                    std::string out = (repl_input.rfind("lua ", 0) == 0)
                        ? lua_engine.runString(repl_input.substr(4))
                        : interpreter.eval(repl_input, editor);
                    if (!out.empty()) repl_history.push_back("  " + out);
                    repl_input = "";
                }
                return true;
            }
            if (event == Event::Backspace) {
                if (!repl_input.empty()) repl_input.pop_back();
                return true;
            }
            if (event.is_character()) {
                std::string ch = event.character();
                if (ch.size() == 1 && ch[0] >= 32 && ch[0] <= 126) {
                    repl_input += ch[0];
                }
                return true;
            }
        }
        return false;
    });

    screen.Loop(app);
    return 0;
}