#include "runner.h"
#include <cstdio>

std::string runner::getExtension(const std::string& filepath) {
    size_t dot = filepath.find_last_of('.');
    if (dot == std::string::npos) return "";
    return filepath.substr(dot);
}

std::vector<std::string> runner::runFile(const std::string& filepath) {
    if (filepath == "[No Name]" || filepath.empty()) {
        return {"Error: Save the file first using ;w <filename> before running: run"};
    }

    std::string ext = getExtension(filepath);
    std::string cmd = "";

    if (ext == ".py") {
        cmd = "python \"" + filepath + "\"";
    } else if (ext == ".c") {
        cmd = "gcc \"" + filepath + "\" -o jstark_temp.exe && . \\jstark_temp.exe";
    } else if (ext == ".cpp") {
        cmd = "g++ -std=c++20 \"" + filepath + "\" -o jstark_temp.exe && .\\jstark_temp.exe";
    } else if (ext == ".lua") {
        cmd = "lua \"" + filepath + "\"";
    } else if (ext == ".sh") {
        cmd = "bash \"" + filepath + "\"";
    } else if (ext == ".vim") {
        cmd = "nvim --headless -u NONE -S \"" + filepath + "\" +q";
    } else {
        return {"Unsupported file extension: " + (ext.empty() ? "(none)" : ext)};
    }

    cmd += " 2>&1";
    FILE* pipe = _popen(cmd.c_str(), "r");
    if (!pipe) return {"Error: Failed to spawn process."};

    std::vector<std::string> output;
    char buf[256];
    while (std::fgets(buf, sizeof(buf), pipe)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }
        output.push_back(line);
    }
    _pclose(pipe);

    if (output.empty()) output.push_back("(Program exited with no output)");
    return output;
}