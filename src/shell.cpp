
#include "shell.hpp"

#include <iostream>
#include <string>
#include <sstream>
#include <unistd.h>
#include <cstdlib>
#include <limits.h>
#include <sys/wait.h>
#include <vector>
#include <cstring>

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


void Shell::executePipeline(const std::string& command) {

    // Split command into two parts
    size_t pipePosition = command.find('|');

    std::string firstCommand = command.substr(0, pipePosition);
    std::string secondCommand = command.substr(pipePosition + 1);

    // Convert each command into arguments
    auto parseArguments = [](const std::string& cmd) {
        std::istringstream input(cmd);
        std::vector<std::string> arguments;
        std::string word;

        while (input >> word) {
            arguments.push_back(word);
        }

        return arguments;
    };

    auto firstArgs = parseArguments(firstCommand);
    auto secondArgs = parseArguments(secondCommand);

    if (firstArgs.empty() || secondArgs.empty()) {
        std::cerr << "Invalid pipeline\n";
        return;
    }

    // Create argument arrays for execvp
    auto makeArgv = [](std::vector<std::string>& arguments) {
        std::vector<char*> args;

        for (auto& arg : arguments) {
            args.push_back(arg.data());
        }

        args.push_back(nullptr);
        return args;
    };

    auto args1 = makeArgv(firstArgs);
    auto args2 = makeArgv(secondArgs);

    // Create pipe
    int pipefd[2];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        return;
    }

    // First child process
    pid_t pid1 = fork();

    if (pid1 == -1) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return;
    }

    if (pid1 == 0) {

        // Redirect stdout to pipe's write end
        dup2(pipefd[1], STDOUT_FILENO);

        close(pipefd[0]);
        close(pipefd[1]);

        execvp(args1[0], args1.data());

        perror("execvp");
        _exit(127);
    }

    // Second child process
    pid_t pid2 = fork();

    if (pid2 == -1) {
        perror("fork");

        close(pipefd[0]);
        close(pipefd[1]);

        waitpid(pid1, nullptr, 0);
        return;
    }

    if (pid2 == 0) {

        // Redirect stdin to pipe's read end
        dup2(pipefd[0], STDIN_FILENO);

        close(pipefd[0]);
        close(pipefd[1]);

        execvp(args2[0], args2.data());

        perror("execvp");
        _exit(127);
    }

    // Parent closes both pipe ends
    close(pipefd[0]);
    close(pipefd[1]);

    // Wait for both children
    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);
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

        if (command.find('|') != std::string::npos) {
            executePipeline(command);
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
