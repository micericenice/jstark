#include "Editor.h"
#include <algorithm>
#include <fstream>

Editor::Editor() {
    lines.push_back("");
}

void Editor::insertChar(char c) {
    lines[cursor_row].insert(cursor_col, 1, c);
    cursor_col++;
}

void Editor::insertNewline() {
    std::string remainder = lines[cursor_row].substr(cursor_col);
    lines[cursor_row].erase(cursor_col);
    lines.insert(lines.begin() + cursor_row + 1, remainder);
    cursor_row++;
    cursor_col = 0;
}

void Editor::backspace() {
    if (cursor_col > 0) {
        lines[cursor_row].erase(cursor_col - 1, 1);
        cursor_col--;
    } else if (cursor_row > 0) {
        int prev_len = static_cast<int>(lines[cursor_row - 1].size());
        lines[cursor_row - 1] += lines[cursor_row];
        lines.erase(lines.begin() + cursor_row);
        cursor_row--;
        cursor_col = prev_len;
    }
}

void Editor::moveLeft() {
    if (cursor_col > 0) cursor_col--;
}

void Editor::moveRight() {
    if (cursor_col < static_cast<int>(lines[cursor_row].size())) cursor_col++;
}

void Editor::moveUp() {
    if (cursor_row > 0) {
        cursor_row--;
        cursor_col = std::min(cursor_col, static_cast<int>(lines[cursor_row].size()));
    }
}

void Editor::moveDown() {
    if (cursor_row + 1 < static_cast<int>(lines.size())) {
        cursor_row++;
        cursor_col = std::min(cursor_col, static_cast<int>(lines[cursor_row].size()));
    }
}

bool Editor::loadFile(const std::string &path) {
    FILE* file = std::fopen(path.c_str(), "rb");
    if (!file) return false;

    lines.clear();
    std::string current_line;
    int ch;
    while ((ch = std::fgetc(file)) != EOF) {
        if (ch == '\r') continue;
        if (ch == '\n') {
            lines.push_back(current_line);
            current_line.clear();
        } else {
            current_line += static_cast<char>(ch);
        }
    }
    lines.push_back(current_line);
    std::fclose(file);

    filename = path;
    cursor_row = 0;
    cursor_col = 0;
    return true;
}


bool Editor::saveFile(const std::string &path) {
    std::string target = path.empty() ? filename : path;
    if (target == "[No Name]" || target.empty()) return false;

    FILE* file = std::fopen(target.c_str(), "wb");
    if (!file) return false;

    for (size_t i = 0; i < lines.size(); ++i) {
        if (!lines[i].empty()) {
            std::fwrite(lines[i].data(), 1, lines[i].size(), file);
        }
        if (i + 1 < lines.size()) {
            std::fputc('\n', file);
        }
    }

    std::fclose(file);
    filename = target;
    return true;
}

void Editor::insertText(const std::string &text) {
    for (char c : text) {
        if (c == '\n') insertNewline();
        else insertChar(c);
    }
}
