#ifndef SHELL_HPP
#define SHELL_HPP

#include <string>

class Shell {
public:
    void run();

private:
    std::string readCommand();
    std::string getCurrentDirectory();
};

#endif