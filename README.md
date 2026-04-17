# Recruitment tasks for Novomatic

The tasks are in separate files and must be compiled individually. Since your platform may differ from mine, I decided not to create profiles for Windows or Linux. The programs were tested on Linux with the GCC 15.2.1 compiler and Conan on Python version 3.14.3. Additionally, I created a CMakePreset.json profile for GCC + Ninja + Debug, but I strongly encourage you to create your own Conan profile and CMake preset.

## Prerequisites

It’s very important to use the new compilers, because I’ve been using modules in my projects that were added in the C++20 standard.

- GCC >= 14
- Clang >= 16
- MSVC >= 19.4
