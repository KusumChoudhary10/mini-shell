#include "shell.hpp"
#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <cstdlib>

std::string Shell::readCommand() {
    std::string command;
    std::getline(std::cin, command);

    return command;
}

void Shell::run() {
    while (true) {
        std::cout << "mini-shell> " << std::flush;

        std::string command = readCommand();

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