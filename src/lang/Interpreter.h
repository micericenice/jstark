#ifndef JSTARK_INTERPRETER_H
#define JSTARK_INTERPRETER_H

#include <string>
#include <unordered_map>
#include "../editor/Editor.h"


class Interpreter {
public:
    std::string eval(const std::string& code, Editor& editor);

private:
    std::unordered_map<std::string, double> vars;

    void skipWs(const std::string& s, size_t& pos);
    double parseExpr(const std::string& s, size_t& pos);
    double parseTerm(const std::string& s, size_t& pos);
    double parseFactor(const std::string& s, size_t& pos);
};


#endif //JSTARK_INTERPRETER_H