# C++ Relearning Exercises

This document contains a progressive series of exercises to help you refresh your C++ knowledge and learn modern C++ features through C++17. Each exercise builds on previous concepts and introduces new language features.

## Prerequisites

- CMake build system
- Google Test framework (already configured)
- C++17 compiler

## How to Approach These Exercises

1. Create one new class/module per exercise in `src/` and `include/`
2. Write tests in `tests/` using Google Test
3. Update `CMakeLists.txt` as needed
4. Run tests frequently: `cd build && ctest --output-on-failure`
5. Focus on understanding the "why" behind modern C++ features

---

## Phase 1: Fundamentals Refresher (C++03 and earlier)

### Exercise 1.1: String Utilities Library
**Goal:** Refresh basic C++ concepts: classes, const correctness, references

Create a `StringUtils` class with static methods:
- `trim(const std::string& str)` - remove leading/trailing whitespace
- `split(const std::string& str, char delimiter)` - return `std::vector<std::string>`
- `join(const std::vector<std::string>& parts, const std::string& separator)`
- `toUpper(const std::string& str)` and `toLower(const std::string& str)`

**Key concepts:** const correctness, pass-by-reference vs pass-by-value, STL containers

**Tests:** Write comprehensive tests for edge cases (empty strings, no delimiters, etc.)

---

### Exercise 1.2: Dynamic Array Template
**Goal:** Refresh template basics, memory management, Rule of Three

Implement `DynamicArray<T>` - a simplified vector-like container:
- Dynamic resizing with capacity management
- Copy constructor, assignment operator, destructor (Rule of Three)
- `push_back()`, `pop_back()`, `size()`, `capacity()`
- Indexing with `operator[]` (const and non-const versions)
- `at()` with bounds checking (throw `std::out_of_range`)

**Key concepts:** Templates, RAII, manual memory management, operator overloading

**Tests:** Test with different types (int, string, custom class), test copying

---

### Exercise 1.3: Observer Pattern
**Goal:** Refresh design patterns, polymorphism, virtual functions

Implement a simple observer pattern:
- Abstract `Observable` base class with `attach()`, `detach()`, `notify()`
- Abstract `Observer` interface with `update()`
- Concrete `EventSource` class (Observable)
- Concrete `EventLogger` and `EventCounter` classes (Observers)

**Key concepts:** Virtual functions, abstract classes, polymorphism, design patterns

**Tests:** Test multiple observers, attach/detach behavior

---

## Phase 2: Modern C++ Basics (C++11)

### Exercise 2.1: Smart Pointers Resource Manager
**Goal:** Learn `std::unique_ptr`, `std::shared_ptr`, `std::weak_ptr`

Create a `ResourceManager` class:
- Manage file handles or connections using smart pointers
- Implement a resource pool using `std::shared_ptr`
- Use `std::weak_ptr` to avoid circular references
- Demonstrate proper ownership semantics

**Key concepts:** Smart pointers, RAII, move semantics, ownership

**Tests:** Test that resources are properly cleaned up (no leaks)

---

### Exercise 2.2: Move Semantics and Perfect Forwarding
**Goal:** Understand move semantics, rvalue references

Enhance `DynamicArray<T>` from Exercise 1.2:
- Add move constructor and move assignment operator (Rule of Five)
- Implement `emplace_back()` with perfect forwarding
- Add `std::move` support for pushing existing objects efficiently

Create a "heavy" test class that logs constructor/destructor calls to verify moves.

**Key concepts:** Rvalue references, `std::move`, `std::forward`, perfect forwarding

**Tests:** Count constructor/destructor calls to verify moves happen

---

### Exercise 2.3: Lambda Functions and Algorithm Library
**Goal:** Master lambda expressions, modern algorithms

Create `DataProcessor` class with methods that accept lambdas:
- `filter(const std::vector<T>&, predicate)` - filter elements
- `transform(const std::vector<T>&, transformer)` - map elements
- `reduce(const std::vector<T>&, reducer, initial)` - fold/reduce
- Use `std::find_if`, `std::count_if`, `std::sort` with custom comparators

**Key concepts:** Lambda expressions, captures, function objects, `<algorithm>`

**Tests:** Various lambda captures (by value, by reference, mixed)

---

### Exercise 2.4: Range-Based For and Auto
**Goal:** Modern iteration and type deduction

Refactor previous exercises to use:
- Range-based for loops where appropriate
- `auto` for type deduction (but not excessively)
- `decltype` for return type deduction

Create custom iterator for your `DynamicArray<T>` to support range-based for.

**Key concepts:** Range-based for, `auto`, `decltype`, iterators

**Tests:** Test iteration over custom containers

---

### Exercise 2.5: Threading and Synchronization
**Goal:** Learn `std::thread`, `std::mutex`, `std::lock_guard`

Create a thread-safe `MessageQueue<T>`:
- `push()` and `pop()` with mutex protection
- Use `std::condition_variable` for blocking `pop()`
- Create producer-consumer example
- Use `std::lock_guard` and `std::unique_lock`

**Key concepts:** Threading, mutexes, condition variables, RAII locks

**Tests:** Multi-threaded tests with multiple producers/consumers

---

### Exercise 2.6: Variadic Templates and Type Traits
**Goal:** Advanced templates, compile-time programming

Create a `Logger` class with:
- Variadic template `log(Args... args)` that accepts any number of arguments
- Use `std::enable_if` to enable methods only for specific types
- Create `is_printable` type trait
- Implement compile-time string formatting

**Key concepts:** Variadic templates, type traits, SFINAE, metaprogramming

**Tests:** Test with various argument counts and types

---

## Phase 3: Modern C++ Refinements (C++14/C++17)

### Exercise 3.1: Return Type Deduction and Generic Lambdas
**Goal:** C++14 features: auto return types, generic lambdas

Create a `FunctionalUtils` library:
- Functions with `auto` return type deduction
- Generic lambdas (lambda parameters with `auto`)
- `std::make_unique` for creating smart pointers
- Binary literals and digit separators in constants

**Key concepts:** Auto return types, generic lambdas, modern conveniences

**Tests:** Test type deduction correctness

---

### Exercise 3.2: Optional, Variant, and Any
**Goal:** C++17 vocabulary types

Create a configuration parser:
- Use `std::optional<T>` for values that may not exist
- Use `std::variant<int, double, std::string, bool>` for config values
- Use `std::any` where truly type-erased storage is needed
- Implement `std::visit` for variant handling

**Key concepts:** `std::optional`, `std::variant`, `std::any`, `std::visit`

**Tests:** Test all type combinations, missing values, type safety

---

### Exercise 3.3: Structured Bindings and If-Init Statements
**Goal:** C++17 syntax improvements

Refactor a key-value store:
- Use structured bindings to unpack `std::pair` and `std::tuple`
- Use if-init statements: `if (auto it = map.find(key); it != map.end())`
- Use inline variables in headers
- Fold expressions with variadic templates

**Key concepts:** Structured bindings, if-init, inline variables, fold expressions

**Tests:** Test various binding scenarios

---

### Exercise 3.4: Filesystem Library
**Goal:** C++17 `<filesystem>` library

Create a `FileExplorer` utility:
- List directory contents recursively
- Filter files by extension
- Get file sizes and modification times
- Copy/move/delete files safely
- Use `std::filesystem::path` for path manipulation

**Key concepts:** `<filesystem>`, path handling, directory iteration

**Tests:** Create temporary test directories, verify operations

---

### Exercise 3.5: String_view and Compile-Time Programming
**Goal:** `std::string_view`, `constexpr` improvements

Create compile-time utilities:
- String parsing with `std::string_view` (no allocations)
- `constexpr` functions for string hashing
- `constexpr if` for compile-time branching
- Compare performance: `std::string` vs `std::string_view`

**Key concepts:** `std::string_view`, `constexpr`, compile-time programming

**Tests:** Verify zero-allocation operations, constexpr evaluation

---

## Phase 4: Text UI Projects

### Exercise 4.1: Command-Line Parser
**Goal:** Practical library development

Create a modern command-line argument parser:
- Support flags: `--verbose`, `-v`
- Support options: `--output=file.txt`, `-o file.txt`
- Support positional arguments
- Generate help text automatically
- Use `std::optional` for optional arguments
- Use type-safe parsing with templates

**Key concepts:** Library design, API usability, modern C++ features

**Tests:** Test various command-line combinations, error cases

---

### Exercise 4.2: Table Formatter
**Goal:** Text formatting and alignment

Create a table formatting library:
- Support multiple columns with auto-sizing
- Alignment: left, right, center
- Border styles: ASCII, Unicode box-drawing
- Color support using ANSI codes (optional)
- Streaming interface for large tables

**Key concepts:** String manipulation, formatting, template design

**Tests:** Test various table configurations, edge cases

---

### Exercise 4.3: Simple Menu System
**Goal:** Interactive text UI

Create an interactive menu framework:
- Hierarchical menus with navigation
- Input validation
- Action callbacks using `std::function`
- State management
- Error handling and recovery

**Key concepts:** State machines, `std::function`, user interaction

**Tests:** Simulate user input, test navigation

---

### Exercise 4.4: Progress Indicators
**Goal:** Dynamic console output

Create progress bar and spinner utilities:
- Progress bar with percentage and time estimates
- Spinning indicators for indeterminate operations
- Multi-line progress for multiple concurrent tasks
- Thread-safe updates from worker threads

**Key concepts:** Console control, threading, RAII (automatic cleanup on destruction)

**Tests:** Test rendering, thread safety

---

### Exercise 4.5: Log Formatting Library
**Goal:** Production-ready library design

Create a comprehensive logging library:
- Multiple log levels (DEBUG, INFO, WARN, ERROR)
- Multiple outputs (console, file, custom)
- Structured logging with key-value pairs
- Performance: lazy evaluation of log messages
- Header-only option for easy integration
- Use variadic templates for flexible arguments

**Key concepts:** Library architecture, performance, flexibility

**Tests:** Performance tests, output formatting tests

---

## Phase 5: Integration Projects

### Exercise 5.1: Mini Build System
**Goal:** Combine multiple concepts

Create a simplified build system:
- Parse build files (custom format or JSON)
- Dependency graph using custom graph class
- Parallel task execution with thread pool
- Incremental builds (check timestamps)
- Use `std::filesystem` for file operations
- Report progress with progress indicators from 4.4

**Key concepts:** Complex system design, threading, file I/O

---

### Exercise 5.2: Interactive Shell
**Goal:** Complete text UI application

Create an interactive shell/REPL:
- Command parsing and execution
- Built-in commands (cd, ls, help, exit)
- Command history
- Tab completion
- Variable storage (`std::variant` for values)
- Pipe commands together

**Key concepts:** Full application design, state management, user experience

---

## Bonus Challenges

### Bonus 1: Coroutines Preparation
While C++20 coroutines are beyond scope, implement:
- Generator pattern using iterators
- State machine-based async operations
- Callback chaining

### Bonus 2: Compile-Time JSON Parser
Create a `constexpr` JSON parser that works at compile time for static configurations.

### Bonus 3: Template Metaprogramming
Implement compile-time:
- Tuple algorithms (`tuple_map`, `tuple_filter`)
- Type list manipulation
- Compile-time sorting

### Bonus 4: Custom Allocators
Implement custom allocators for containers:
- Pool allocator for fixed-size objects
- Stack allocator for temporary allocations
- Debug allocator with leak detection

---

## Learning Resources

### Quick References
- [cppreference.com](https://en.cppreference.com/) - Comprehensive C++ reference
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/) - Best practices
- [Compiler Explorer](https://godbolt.org/) - See generated assembly

### Recommended Reading Order
1. Start with Phase 1 to refresh fundamentals
2. Work through Phase 2 systematically (C++11 is the biggest change)
3. Phase 3 builds naturally on Phase 2
4. Phase 4 and 5 apply knowledge to practical projects
5. Bonus challenges when you want to go deeper

### Tips
- Write tests FIRST (TDD approach) to clarify requirements
- Use `-Wall -Wextra -Wpedantic` compiler flags
- Run with sanitizers: AddressSanitizer, UndefinedBehaviorSanitizer
- Use `clang-tidy` for static analysis
- Profile your code to understand performance
- Read the standard library implementation for your compiler

---

## Tracking Progress

Create a `PROGRESS.md` file to track completed exercises and notes:

```markdown
# My Progress

## Phase 1: Fundamentals
- [x] Exercise 1.1 - String Utilities (2024-01-15)
  - Notes: Remembered the importance of const&
- [ ] Exercise 1.2 - Dynamic Array
...
```

Good luck, and enjoy relearning C++! Remember: modern C++ is about expressing intent clearly, leveraging the type system, and letting the compiler do more work for you.