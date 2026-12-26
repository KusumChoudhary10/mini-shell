#ifndef SHELL_HPP
#define SHELL_HPP

#include <string>

class Shell {
public:
    void run();

private:
    std::string readCommand();
    std::string getCurrentDirectory();
    void executeCommand(const std::string& command);
    void executePipeline(const std::string& command);
};

#endif