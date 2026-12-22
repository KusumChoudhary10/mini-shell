
#include "shell.hpp"

#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <cstdlib>
#include <limits.h>
#include <sys/wait.h>
#include <vector>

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

void Shell::executeCommand(const std::string& command) {

    std::istringstream input(command);

    std::vector<std::string> arguments;
    std::string word;

    while (input >> word) {
        arguments.push_back(word);
    }

    if (arguments.empty()) {
        return;
    }

    std::vector<char*> args;

    for (auto& arg : arguments) {
        args.push_back(arg.data());
    }

    args.push_back(nullptr);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        execvp(args[0], args.data());

        perror("execvp");
        _exit(127);
    }

    int status;

    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
    }
}

void Shell::run() {
    while (true) {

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

        std::istringstream input(command);

        std::string commandName;
        std::string argument;

        input >> commandName;
        input >> argument;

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

        executeCommand(command);
    }
}
