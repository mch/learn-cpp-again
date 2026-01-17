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

## Development Tools

### Sanitizers

Build with sanitizers enabled to catch bugs at runtime:

```bash
# AddressSanitizer + UndefinedBehaviorSanitizer
mkdir build && cd build
cmake -DENABLE_ASAN=ON -DENABLE_UBSAN=ON ..
make
ctest --output-on-failure

# ThreadSanitizer (for multi-threaded code)
cmake -DENABLE_TSAN=ON ..
make
ctest --output-on-failure
```

### Static Analysis

```bash
# Run clang-tidy on your code
clang-tidy -p build src/yourfile.cpp

# Run cppcheck
cppcheck --enable=all --std=c++17 src/
```

### Memory Checking

```bash
# Run with Valgrind
valgrind --leak-check=full ./build/project_test
```

