#include "EditorAPI.h"
#include "../os/Platform.h"

EditorAPI::EditorAPI(Editor &editor, std::string &status_ref)
    : editor(editor), status_msg(status_ref) {}

void EditorAPI::insert(const std::string &text) {
    editor.insertText(text);
}

bool EditorAPI::open(const std::string &path) {
    bool ok = editor.loadFile(path);
    status_msg = ok ? "API opened " + path : "API failed to open " + path;
    return ok;
}

bool EditorAPI::save(const std::string &path) {
    bool ok = editor.saveFile(path);
    status_msg = ok ? "API saved file" : "API save failed";
    return ok;
}

int EditorAPI::lineCount() const {
    return static_cast<int>(editor.getLines().size());
}

int EditorAPI::currentLine() const {
    return editor.getCursorRow() + 1;
}

void EditorAPI::notify(const std::string &msg) {
    status_msg = msg;
}

std::string EditorAPI::shell(const std::string& cmd) {
    auto out = Platform::execCommand(cmd);
    return out.empty() ? "" : out[0];
}
