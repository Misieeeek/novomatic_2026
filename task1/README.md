# TicketMachine

A modern Ticket Machine application featuring a Text User Interface (TUI) powered by FTXUI.

The application simulates the creation of users (up to 3). Each user has a set amount of time to make a purchase and a set amount of time to complete payment. The timer resets when the user exits the payment process and when a ticket is purchased. The ticket machine has a set amount of money (just like the users) and a set number of tickets. You can end a user’s session, or it will end automatically after a timeout, but the tickets will not be returned to the pool.

## Quick view

![Alt text](/screenshots/app.png "App view")

> [!IMPORTANT]
> There are no profiles for Conan, and I've only added one CMakePreset.json file for GCC + Ninja in Debug mode. Please create your own or customize this one for debug/release with compatible compiler and generator.

## Prerequisites

To install the dependencies, you need the Conan Package Manager. Ensure Python is installed on your system, as Conan requires it to run.

Since this project uses C++20 modules, you should use newer compiler versions. Here is a list of the minimum required versions:

- GCC < 14
- Clang < 16
- MSVC < 19.4

The project uses additional tools such as Valgrind and LCOV, so you can explore their capabilities if you have them installed. This project achieves a 96.5% line coverage and 95% function coverage. Since DRD and Helgrind had issues with their implementations of `shared_mutex`, the program relies on TSan to verify multithreading correctness.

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
./ticket_machine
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
- FTXUI 6.1.9
- Google Test 1.17.0
- CMake 4.3.0
- Ninja 1.13.2
- Doxygen 1.16.1
