#ifndef JSTARK_RUNNER_H
#define JSTARK_RUNNER_H

#include <string>
#include <vector>

class runner {
public:
    std::vector<std::string> runFile(const std::string& path);

private:
    std::string getExtension(const std::string& path);
};


#endif //JSTARK_RUNNER_H