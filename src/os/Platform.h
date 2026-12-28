#ifndef JSTARK_PLATFORM_H
#define JSTARK_PLATFORM_H

#include <string>
#include <vector>


class Platform {
public:
    static std::string getOSName();
    static std::vector<std::string> execCommand(const std::string& cmd);
    static bool fileExists(const std::string& path);
};


#endif //JSTARK_PLATFORM_H