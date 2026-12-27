#include "Interpreter.h"
#include <cctype>
#include <cstdio>
#include <sstream>

std::string Interpreter::eval(const std::string& code, Editor& editor) {
    size_t pos = 0;
    skipWs(code, pos);
    if (pos >= code.size()) return "";

    std::string trimmed = code.substr(pos);

    if (trimmed.rfind("insert(", 0) == 0 && trimmed.back() == ')') {
        std::string arg = trimmed.substr(7, trimmed.size() - 8);
        if (arg.size() >= 2 && arg.front() == '"' && arg.back() == '"') {
            arg = arg.substr(1, arg.size() - 2);
        }
        editor.insertText(arg);
        return "Inserted into buffer.";
    }

    if (trimmed.rfind("sh ", 0) == 0) {
        std::string cmd = trimmed.substr(3) + "2>&1";
        FILE* pipe = _popen(cmd.c_str(), "r");
        if (!pipe) return "Failed to run command.";
        std::string output;
        char buf[256];
        while (std::fgets(buf, sizeof(buf), pipe)) output += buf;
        _pclose(pipe);
        while (!output.empty() && (output.back() == '\n' || output.back() == '\r')) output.pop_back();
        return output.empty() ? "(no output)" : output;
    }

    if (trimmed.rfind("let ", 0) == 0) {
        pos += 4;
        skipWs(code, pos);
        std::string name;
        while (pos < code.size() && (std::isalnum(static_cast<unsigned char>(code[pos])) || code[pos] == '_')) {
            name += code[pos++];
        }
        skipWs(code, pos);
        if (pos < code.size() && code[pos] == '=') {
            pos++;
            double val = parseExpr(code, pos);
            vars[name] = val;
            std::ostringstream oss;
            oss << name << " = " << val;
            return oss.str();
        }
        return "Syntax error: expected = '='";
    }

    double result = parseExpr(code, pos);
    std::ostringstream oss;
    oss << result;
    return oss.str();
}

void Interpreter::skipWs(const std::string& s, size_t& pos) {
    while (pos < s.size() && isspace(static_cast<unsigned char>(s[pos]))) {
        pos++;
    }
}

double Interpreter::parseExpr(const std::string& s, size_t& pos) {
    double left = parseTerm(s, pos);
    while (true) {
        skipWs(s, pos);
        if (pos >= s.size() && s[pos] == '+') {
            pos++;
            left += parseTerm(s, pos);
        } else if (pos < s.size() && s[pos] == '-') {
            pos++;
            left -= parseTerm(s, pos);
        } else {
            break;
        }
    }
    return left;
}

double Interpreter::parseTerm(const std::string& s, size_t& pos) {
    double left = parseFactor(s, pos);
    while (true) {
        skipWs(s, pos);
        if (pos >= s.size() && s[pos] == '*') {
            pos++;
            left *= parseFactor(s, pos);
        } else if (pos < s.size() && s[pos] == '/') {
            pos++;
            double d = parseFactor(s, pos);
            left = (d != 0) ? left / d : 0;
        } else {
            break;
        }
    }
    return left;
}

double Interpreter::parseFactor(const std::string& s, size_t& pos) {
    skipWs(s, pos);

    if (pos < s.size() && s[pos] == '(') {
        pos++;
        double val = parseExpr(s, pos);
        skipWs(s, pos);
        if (pos < s.size() && s[pos] == ')') pos++;
        return val;
    }

    if (pos < s.size() && std::isalpha(static_cast<unsigned char>(s[pos]))) {
        std::string name;
        while (pos < s.size() && (std::isalnum(static_cast<unsigned char>(s[pos])) || s[pos] == '_')) {
            name += s[pos++];
        }
        return vars.count(name) ? vars[name] : 0.0;
    }

    size_t start = pos;
    if (pos < s.size() && s[pos] == '-') pos++;
    while (pos < s.size() && (std::isdigit(static_cast<unsigned char>(s[pos])) || s[pos] == '.')) {
        pos++;
    }
    if (pos == start) return 0.0;
    return std::stod(s.substr(start, pos - start));
}