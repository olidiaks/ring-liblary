# edas-2

A C++26 implementation of a templated **Doubly-Linked Ring List (`DRL<Key, Info>`)** with a circular sentinel-based iterator and a `Shuffle` algorithm, developed for the *Algorithms & Data Structures (EDAS)* laboratory.

## Features

- **Header-only `DRL<Key, Info>` (`DRL.h`)**:
  - Sentinel-based circular doubly-linked list storing `(Key, Info)` pairs.
  - `insert` at a given iterator position or at the end of the list.
  - `remove` at a given iterator position or from the end of the list.
  - `get_key`, `get_info`, `set_key`, and `set_info` accessors/mutators with bounds and foreign-iterator validation (`std::out_of_range`).
  - Automatic cleanup in `~DRL()`.
- **Circular `DRL<Key, Info>::Iterator`**:
  - Supports prefix/postfix `++` and `--`, as well as `+`, `+=`, `-`, and `-=` offsets.
  - Equality/inequality comparisons (`==`, `!=`).
  - State checks: `is_null()`, `is_begin()`, `is_end()`.
- **`Shuffle` algorithm (`shuffle.h`)**:
  - Interleaves elements from two `DRL<Key, Info>` lists by alternating chunks of `step1` and `step2` elements, starting at `start1` and `start2`, traversing either forward (`true`) or backward (`false`) with wrap-around until `length` elements are collected.
- **Unit Test Suite (`tests/`)**:
  - 34 GoogleTest executables covering `DRL`, `DRL::Iterator`, and `Shuffle`, with AddressSanitizer enabled on GCC/Clang.

## Project Structure

```text
.
├── CMakeLists.txt      # CMake build and CTest configuration
├── DRL.h               # DRL<Key, Info> container and Iterator implementation
├── shuffle.h           # Shuffle template function
├── shuffle.cpp         # Main executable entry point
├── tests/              # GoogleTest unit tests
└── LICENSE             # GNU General Public License v3.0
```

## Prerequisites

- A C++26-compatible compiler (GCC or Clang recommended; AddressSanitizer is enabled automatically for both)
- [CMake](https://cmake.org/) 4.1 or newer
- Git and internet access during configure (to fetch [GoogleTest](https://github.com/google/googletest) via `FetchContent`)

## Building and Running Tests

Configure and build the project:

```bash
cmake -S . -B build
cmake --build build
```

Run the entire test suite via CTest:

```bash
ctest --test-dir build --output-on-failure -j
```

Or build and run all tests using the custom `run-test` target:

```bash
cmake --build build --target run-test
```

## Usage Example

```cpp
#include "DRL.h"
#include "shuffle.h"

int main() {
    DRL<char, int> first;
    first.insert('A', 1);
    first.insert('B', 2);
    first.insert('C', 3);

    DRL<char, int> second;
    second.insert('1', 10);
    second.insert('2', 20);
    second.insert('3', 30);

    // Take 2 elements forward from `first` starting at index 0,
    // alternating with 1 element backward from `second` starting at index 2,
    // for a total of 4 elements.
    DRL<char, int> result = Shuffle(first, 0, 2, true, second, 2, 1, false, 4);
    return 0;
}
```

## License

This project is licensed under the **GNU General Public License v3.0**. See [LICENSE](LICENSE) for details.
