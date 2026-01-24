# Learn C++ Again

A C++ project with CMake build system and Google Test integration.

## Project Structure

```
.
├── .clang-format          # Code formatting configuration
├── .clang-tidy            # Code linting configuration
├── .devcontainer/         # VS Code devcontainer configuration
├── .mise-tasks/           # Mise task scripts
├── .zed/                  # Project specific Zed configuration
├── build*                 # CMake build outputs
├── CMakeLists.txt         # CMake build configuration
├── include/               # Header files
├── src/                   # Source files
└── tests/                 # Unit tests
```

## Mise
This project uses [mise-en-place](https://mise.jdx.dev/) for installing some tools and as a task runner.

Most common development tasks can be run with mise. Use `mise run` (`mise r` for short) to see a list of scripts.

### Building the Project

```bash
mise r build
```

### Running the Application

```bash
mise r run
```

### Running Tests

```bash
mise r test
```

### Watch mode
Mise can run tasks in response to filesystem changes. This is useful for tests for example:

```bash
mise watch test
```

### Code Formatting

Use clang-format to maintain consistent style:

```bash
mise r format
```

### Linting / Static Analysis

Use clang-tidy to check for errors:

```bash
mise r lint
```

It can also automatically fix some problems:
```bash
mise r lint-fix
```

Cppcheck could also be used, but is not wrapped in a mise task yet:
```bash
cppcheck --enable=all --std=c++17 src/
```

### Sanitizers

Build with sanitizers enabled to catch bugs at runtime:

```bash
mise r run-with-sanitizers
```

### Memory Checking

```bash
# Run with Valgrind
valgrind --leak-check=full ./build/project_test
```


## Devcontainer
This project includes a [devcontainer](https://containers.dev) definition and is the recommended way to work with this project, as it eliminates the need to install a bunch of tools on your host that might conflict or have version differences with other tools you use.

Using the devcontainer requires that you have [Docker](https://www.docker.com/) installed.

## Zed
The recommended development environment is [Zed](https://zed.dev/). Zed should show a toast in the lower right corner when opening this project for the first time, asking if you want to open the project in the devcontainer. Say yes.

Zed devcontainer support is early, and so there are several limitations to work around:
- Start the devcontainer before connecting to it with Zed by running `mise r devc-up`
  - This is to work-around a short coming in the devcontainer cli with respect to personalization.
- Zed doesn't use the correct shell when opening a terminal inside the devcontainer. Manually run zsh after opening the terminal.
- Zed doesn't have a way to easily rebuild the devcontainer. Instead, close the Zed window, stop the container, and rebuild it manually:
  ```shell
  mise r devc-stop
  mise r devc-build
  mise r devc-up
  ```
  Then reopen the directory in Zed and let it prompt to open in the devcontainer.

### Tasks
Most mise tasks can be easily invoked from within Zed using the "task: spawn" command.
