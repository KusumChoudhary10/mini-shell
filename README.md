# Mini Shell

A simple command-line shell built from scratch using **C++20** on Linux (Ubuntu via WSL).

The project focuses on understanding how shells work internally, including command handling, Linux system calls, and process management.

## Tech Stack

| Technology | Details |
|---|---|
| Language | C++20 |
| Compiler | GCC |
| Environment | Ubuntu 24.04 (WSL) |
| Version Control | Git and GitHub |

## Project Structure

```text
mini-shell/
├── include/
│   └── shell.hpp
├── src/
│   ├── main.cpp
│   └── shell.cpp
├── tests/
├── .gitignore
├── CMakeLists.txt
└── README.md
```

## Build and Run

**Compile using GCC:**

```bash
g++ -std=c++20 -Wall -Wextra -Iinclude src/main.cpp src/shell.cpp -o mini-shell
```

**Run:**

```bash
./mini-shell
```

## Currently Supported Commands

| Command | Description |
|---|---|
| `cd` | Navigate to the home directory |
| `cd ~` | Navigate to the home directory |
| `cd ..` | Navigate to the parent directory |
| `cd /path` | Navigate to an absolute path |
| `exit` | Exit the shell |

## Linux Functions Used

| Function | Purpose |
|---|---|
| `getcwd()` | Retrieve the current working directory |
| `chdir()` | Change the current working directory |
| `getenv()` | Retrieve environment variables |
| `perror()` | Display system error messages |

## Project Status

**In Development**

This is an educational systems programming project. The shell is being developed incrementally to understand Linux and process management through practical implementation.
