# Mini Shell

This project is a command-line shell built from scratch using **C++20** on Linux (Ubuntu via WSL).



## Tech Stack

| Technology | Details |
|---|---|
| Language | C++20 |
| Compiler | GCC |
| Environment | Ubuntu 24.04 (WSL) |
| Version Control | Git and GitHub |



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
| `ls` | list the files in mini-shell |
| `ls | wc -l`| output is a count of files in mini-shell|

## Linux Functions Used

| Function | Purpose |
|---|---|
| `getcwd()` | Retrieve the current working directory |
| `chdir()` | Change the current working directory |
| `getenv()` | Retrieve environment variables |
| `perror()` | Display system error messages |
| `fork()` | creates a child process |
| `execvp()` | executes the requested program in the child |
| `waitpid` | makes the parent wait for the child |
|`pipe()`| creates a communication channel |

## Project Status

**In Development**

This is an educational systems programming project. The shell is being developed incrementally to understand Linux and process management through practical implementation.
