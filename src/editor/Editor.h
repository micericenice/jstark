#ifndef JSTARK_EDITOR_H
#define JSTARK_EDITOR_H

#include <string>
#include <vector>


class Editor {
public:
    Editor();

    void insertChar(char c);
    void insertNewline();
    void insertText(const std::string& text);
    void backspace();

    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();

    const std::vector<std::string>& getLines() const { return lines; }
    int getCursorRow() const { return cursor_row; }
    int getCursorCol() const { return cursor_col; }

    bool loadFile(const std::string& path);
    bool saveFile(const std::string& path = "");
    std::string getFilename() const { return filename; }

private:
    std::string filename = "[No Name]";
    std::vector<std::string> lines;
    int cursor_row = 0;
    int cursor_col = 0;
};


#endif //JSTARK_EDITOR_H