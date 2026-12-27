//
// Created by reald on 12/27/2026.
//

#ifndef JSTARK_SYNTAXHIGHLIGHTER_H
#define JSTARK_SYNTAXHIGHLIGHTER_H
#include "ftxui/dom/elements.hpp"


class SyntaxHighlighter {
public:
    ftxui::Element highlightLine(const std::string& line, const std::string& filename) const;

private:
    std::string getExtension(const std::string& filename) const;
    bool isKeyword(const std::string& word, const std::string& ext) const;
};


#endif //JSTARK_SYNTAXHIGHLIGHTER_H