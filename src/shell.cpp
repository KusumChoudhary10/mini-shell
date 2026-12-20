
#include "shell.hpp"

#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <cstdlib>
#include <limits.h>

std::string Shell::readCommand() {
    std::string command;
    std::getline(std::cin, command);

    return command;
}

std::string Shell::getCurrentDirectory() {
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) != nullptr) {
        return std::string(cwd);
    }

    return "unknown";
}

void Shell::run() {
    while (true) {

        // Display current directory
        std::cout << getCurrentDirectory() << " $ " << std::flush;

        std::string command = readCommand();

        if (std::cin.eof()) {
            std::cout << '\n';
            break;
        }

        if (command.empty()) {
            continue;
        }

        if (command == "exit") {
            std::cout << "Exiting shell...\n";
            break;
        }

        // Extract command name and argument
        std::istringstream input(command);

        std::string commandName;
        std::string argument;

        input >> commandName;
        input >> argument;

        // Handle cd
        if (commandName == "cd") {

            if (argument.empty() || argument == "~") {
                const char* home = std::getenv("HOME");

                if (home == nullptr) {
                    std::cerr << "cd: HOME not set\n";
                    continue;
                }

                argument = home;
            }

            if (chdir(argument.c_str()) != 0) {
                perror("cd");
            }

            continue;
        }

        std::cout << "You entered: " << command << '\n';
    }
}
