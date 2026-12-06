# Project Instructions for AI Agent

## Purpose

This repository is a C++26 CMake project using GoogleTest (`GTest::gtest_main` via `FetchContent`).
When the user asks to write unit tests for a specific function or method, follow these rules strictly.

## Workflow for Writing Unit Tests

1. **Read only what is needed**: Inspect only the relevant header/source files containing the target function/method and
   `CMakeLists.txt` to minimize token usage.
2. **Create a new test `.cpp` file**:
    - Place the tests in a dedicated new `.cpp` file (e.g., `tests/<function_or_method>_test.cpp`).
    - Use GoogleTest (`#include <gtest/gtest.h>`).
    - Cover both **common/typical cases** and **edge cases** (e.g., empty state, single element, boundary values,
      duplicates, missing keys, invalid inputs).
3. **Update `CMakeLists.txt`**:
    - Add a new executable target containing the new test `.cpp` file and any required implementation `.cpp`/`.h` files
      (do **not** include files containing `main()`, such as `shuffle.cpp`).
    - Link the new target to `GTest::gtest_main`:
      ```cmake
      target_link_libraries(<test_target> PRIVATE GTest::gtest_main)
      ```
    - Register the target with CTest so `ctest` runs all tests:
      ```cmake
      gtest_discover_tests(<test_target>)
      ```
      (Ensure `enable_testing()` and `include(GoogleTest)` remain enabled in `CMakeLists.txt`.)
    - Add `<test_target>` to the `DEPENDS` list of the `run-test` custom target in `CMakeLists.txt` so running `run-test` in IntelliJ IDEA builds and executes all tests via `ctest`.
4. **Commit changes automatically**:
    - Stage only the newly created test file and `CMakeLists.txt` (`git add <test_file> CMakeLists.txt`), and commit
      them with a concise message (e.g., `Add unit tests for <function_or_method>`).

## Strict Constraints

- **DO NOT run tests or build the project**: Never invoke `cmake`, `make`, `ninja`, `ctest`, or run test binaries to
  check or verify your tests. The user is conserving tokens.
- **DO NOT fix implementation bugs**: Never edit the user's implementation files (`*.h`, `*.cpp` outside `tests/`) to
  fix bugs or syntax errors.
- **Report bugs found**: If you notice any bugs, syntax errors, undefined behavior, or logic mistakes in the user's
  implementation while writing tests, list them clearly in your final response without modifying the implementation.
- **Never use `EXPECT_EQ`**: Use `EXPECT_TRUE` with `operator==` (e.g., `EXPECT_TRUE(a == b)`) instead of `EXPECT_EQ` (and `EXPECT_FALSE(a == b)` / `EXPECT_TRUE(a != b)` instead of `EXPECT_NE`), because `EXPECT_EQ` does not work well with custom pointer-linked objects.
- **Keep responses concise**: Minimize unnecessary explanation to save tokens.
