#include "Platform.h"
#include <cstdio>
#include <fstream>

std::string Platform::getOSName() {
#ifdef _WIN32
    return "Windows";
#elif __APPLE__
    return "macOS";
#else
    return "Linux";
#endif
}

std::vector<std::string> Platform::execCommand(const std::string& cmd) {
    std::string full_cmd = cmd + " 2>&1";
#ifdef _WIN32
    FILE* pipe = _popen(full_cmd.c_str(), "r");
#else
    FILE* pipe = popen(full_cmd.c_str(), "r");
#endif
    if (!pipe) return {"Error: Failed to execute command."};

    std::vector<std::string> lines;
    char buf[256];
    while (std::fgets(buf, 256, pipe)) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }
        lines.push_back(line);
    }

#ifdef _WIN32
    _pclose(pipe);
#else
    pclose(pipe);
#endif
    return lines;
}

bool Platform::fileExists(const std::string &path) {
    std::ifstream f(path);
    return f.good();
}
