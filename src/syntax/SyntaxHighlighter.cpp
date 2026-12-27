#include "SyntaxHighlighter.h"
#include <cctype>
#include <unordered_set>

using namespace ftxui;

std::string SyntaxHighlighter::getExtension(const std::string &filename) const {
    size_t dot = filename.find_last_of('.');
    if (dot == std::string::npos) return "";
    return filename.substr(dot);
}

bool SyntaxHighlighter::isKeyword(const std::string& word, const std::string& ext) const {
    static const std::unordered_set<std::string> cpp_kw = {
        "int", "double", "float", "char", "void", "bool", "auto", "const",
        "if", "else", "for", "while", "return", "class", "struct", "public",
        "private", "namespace", "using", "true", "false", "nullptr", "new", "delete"
    };
    static const std::unordered_set<std::string> py_kw = {
        "def", "class", "if", "elif", "else", "for", "while", "return",
        "import", "from", "as", "True", "False", "None", "and", "or", "not", "in", "print"
    };
    static const std::unordered_set<std::string> lua_kw = {
        "local", "function", "end", "if", "then", "elseif", "else", "for",
        "while", "do", "return", "true", "false", "nil", "and", "or", "not", "require"
    };
    static const std::unordered_set<std::string> sh_vim_kw = {
        "if", "then", "fi", "else", "for", "do", "done", "echo", "export",
        "let", "set", "map", "nnoremap", "endfunction", "call"
    };

    if (ext == ".c" || ext == ".cpp" || ext == ".h" || ext == ".hpp") return cpp_kw.count(word);
    if (ext == ".py") return py_kw.count(word);
    if (ext == ".lua") return lua_kw.count(word);
    if (ext == ".sh" || ext == ".vim") return sh_vim_kw.count(word);
    return false;
}

Element SyntaxHighlighter::highlightLine(const std::string& line, const std::string& filename) const {
    if (line.empty()) return text("");

    std::string ext = getExtension(filename);
    Elements tokens;
    size_t i = 0;

    while (i < line.size()) {
        if (((ext == ".c" || ext == ".cpp" || ext == ".h") && line.rfind("//", i) == i) ||
            ((ext == ".py" || ext == ".sh") && line[i] == '#') ||
            (ext == ".lua" && line.rfind("--", i) == i)) {
            tokens.push_back(text(line.substr(i)) | color(Color::GrayDark));
            break;
        }

        if ((ext == ".c" || ext == ".cpp" || ext == ".h") && line[i] == '#') {
            tokens.push_back(text(line.substr(i)) | color(Color::Magenta));
            break;
        }

        if (line[i] == '"' || line[i] == '\'') {
            char quote = line[i];
            size_t start = i++;
            while (i < line.size() && line[i] != quote) {
                if (line[i] == '\\' && i + 1 < line.size()) i++;
                i++;
            }
            if (i < line.size()) i++;
            tokens.push_back(text(line.substr(start, i - start)) | color(Color::GreenLight));
            continue;
        }

        if (std::isalpha(static_cast<unsigned char>(line[i])) || line[i] == '_') {
            size_t start = i;
            while (i < line.size() && (std::isalnum(static_cast<unsigned char>(line[i])) || line[i] == '_')) {
                i++;
            }
            std::string word = line.substr(start, i - start);
            if (isKeyword(word, ext)) {
                tokens.push_back(text(word) | bold | color(Color::Yellow));
            } else {
                tokens.push_back(text(word));
            }
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(line[i]))) {
            size_t start = i;
            while (i < line.size() && (std::isdigit(static_cast<unsigned char>(line[i])) || line[i] == '.')) {
                i++;
            }
            tokens.push_back(text(line.substr(start, i - start)) | color(Color::Cyan));
            continue;
        }

        tokens.push_back(text(std::string(1, line[i])));
        i++;
    }

    return hbox(std::move(tokens));
}
