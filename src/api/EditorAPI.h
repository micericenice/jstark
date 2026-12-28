#ifndef JSTARK_EDITORAPI_H
#define JSTARK_EDITORAPI_H

#include <string>
#include "../editor/Editor.h"

class EditorAPI {
public:
    EditorAPI(Editor& editor, std::string& status_ref);

    void insert(const std::string& text);
    bool open(const std::string& path);
    bool save(const std::string& path);
    int lineCount() const;
    int currentLine() const;
    void notify(const std::string& msg);
    std::string shell(const std::string& cmd);

private:
    Editor& editor;
    std::string& status_msg;
};


#endif //JSTARK_EDITORAPI_H