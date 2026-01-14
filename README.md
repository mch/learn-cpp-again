# Learn C++ Again

A C++ project with CMake build system and Google Test integration.

## Project Structure

```
.
├── .clang-format          # Code formatting configuration (Google style, indent 4, column limit 100)
├── .devcontainer/         # VS Code devcontainer configuration
├── CMakeLists.txt         # CMake build configuration
├── include/               # Header files
│   └── project.h
├── src/                   # Source files
│   ├── project.cpp
│   └── main.cpp
└── tests/                 # Unit tests
    └── project_test.cpp
```

## Building the Project

```bash
mkdir build
cd build
cmake ..
make
```

## Running the Application

```bash
./build/main
```

## Running Tests

```bash
cd build
ctest --output-on-failure
```

Or run the test executable directly:

```bash
./build/project_test
```

## Development Container

This project includes a devcontainer configuration. Open the project in VS Code and select "Reopen in Container" to use the pre-configured development environment.
