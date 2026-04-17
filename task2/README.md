# Blueprint Auto Layout

Force-directed graph layout engine with interactive SFML visualization. Reads a JSON graph where all nodes sit at `(0,0)`, automatically arranges them using the Fruchterman–Reingold algorithm, and renders a readable diagram.

## Quick Start

![Alt text](/screenshots/app.png "App view")

> [!IMPORTANT]
> There are no profiles for Conan, and I've only added one CMakePreset.json file for GCC + Ninja in Debug mode. Please create your own or customize this one for debug/release with compatible compiler and generator.

## Prerequisites

To install the dependencies, you need the Conan Package Manager. Ensure Python is installed on your system, as Conan requires it to run.

Since this project uses C++20 modules, you should use newer compiler versions. Here is a list of the minimum required versions:

- GCC < 14
- Clang < 16
- MSVC < 19.4

The project uses additional tools such as Valgrind and LCOV, so you can explore their capabilities if you have them installed. This project achieves a 98.5% line coverage and 97.6% function coverage.

### Conan - install dependencies

```bash
conan install . --build=missing
```

> [!IMPORTANT]
> You need to enable the installed dependencies in your environment.

### Build

```bash
cmake --preset gcc-ninja-debug
cmake --build --preset gcc-ninja-debug
```

### Run — interactive window

```bash
./auto_layout data/sample.json
```

### Run — export to PNG

```bash
./auto_layout data/sample.json -o output.png
```

### Interactive Controls

```
| Key / Action | Effect |
|---|---|
| Scroll | Zoom in / out |
| Drag (LMB / MMB) | Pan the view |
| `R` | Reset view |
| `S` | Save screenshot |
| `Esc` | Quit |
```

## Input Format

```json
{
  "nodes": [
    { "id": 1, "name": "Start", "x": 0, "y": 0 },
    { "id": 2, "name": "Process", "x": 0, "y": 0 }
  ],
  "edges": [{ "from": 1, "to": 2 }]
}
```

After layout, the computed positions are saved to `<input>Outcome.json`.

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
- SFML 3.0.2
- nlohmann/json 3.12.0
- Google Test 1.17.0
- CMake 4.3.0
- Ninja 1.13.2
- Doxygen 1.16.1
