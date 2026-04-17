# Log Analyzer

A fast command-line log analyzer written in modern C++20. Reads plain-text log files in the format:

```
[timestamp] [log level] [source] message
```

and provides flexible filtering, searching, and counting with composable criteria.

## Features

- Filter by log level, source, message content, and time range - in any combination
- Time range filtering with arbitrary precision (day, hour, minute, second)
- Case-sensitive / case-insensitive matching (independently for message and source)
- Three message-matching modes: substring, whole-word, regex
- Compose filters with AND (default) or OR (`--any`)
- Invert the result (`--invert`)
- Count-only mode (`--count`) for quick statistics
- Unix-friendly: writes to stdout, plays well with pipes

## Quick view

![Alt text](/screenshots/app.png "App view")

> [!IMPORTANT]
> There are no profiles for Conan, and I've only added one CMakePreset.json file for GCC + Ninja in Debug mode. Please create your own or customize this one for debug/release with compatible compiler and generator.

## Prerequisites

To install the dependencies, you need the Conan Package Manager. Ensure Python is installed on your system, as Conan requires it to run.

Since this project uses C++20 modules, you should use newer compiler versions. Here is a list of the minimum required versions:

- GCC >= 14
- Clang >= 16
- MSVC >= 19.4

The project uses additional tools such as Valgrind, LCOV and Callgrind, so you can explore their capabilities if you have them installed. This project achieves a 98.8% line coverage and 98.9% function coverage. Callgrind profiling revealed that stream I/O dominates (25%) the runtime — in a log analyzer, moving bytes costs more than interpreting them.

### Conan - install dependencies

```bash
conan install . --build=missing
```

> [!IMPORTANT]
> You need to enable the installed dependencies in your environment.

### Build

cmake --preset gcc-ninja-debug
cmake --build --preset gcc-ninja-debug

### Run

```bash
./logger
```

### Controls

You can use mouse and/or keyboard to click buttons.

## Tests & Analysis

### Unit tests

```bash
cmake --build --preset gcc-ninja-debug --target unit_tests
./build/gcc-ninja-debug/test/unit_tests
```

### Coverage

```bash
cmake --preset gcc-ninja-debug -DENABLE_COVERAGE=ON
cmake --build --preset gcc-ninja-debug --target coverage_unit_tests
```

### Valgrind

```bash
cmake --preset gcc-ninja-debug -DUSE_VALGRIND=ON
cmake --build --preset gcc-ninja-debug --target memcheck_unit_tests
```

## Dependencies

- C++20
- Google Test 1.17.0
- CMake 4.3.0
- Ninja 1.13.2
