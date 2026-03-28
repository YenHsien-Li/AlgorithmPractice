# AlgorithmPractice

This project uses CMake, Ninja, GoogleTest, and a Git submodule for `googletest`.

## Clone

Clone the repository and initialize submodules:

```bash
git clone <your-repo-url>
cd algo_project
git submodule update --init --recursive
```

## Build

Configure and build with the default CMake preset:

```bash
cmake --preset default
cmake --build --preset default
```

Build outputs are written to:

- `build/bin` for executables
- `build/lib` for libraries

## Test

Run all tests with:

```bash
ctest --preset default
```

## CI

GitHub Actions runs the following on every push and pull request:

1. Checks out the repository with submodules
2. Configures the project with `cmake --preset default`
3. Builds with `cmake --build --preset default`
4. Runs tests with `ctest --preset default`
