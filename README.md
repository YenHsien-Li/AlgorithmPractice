# AlgorithmPractice

This project uses CMake, Ninja, GoogleTest, and a Git submodule for `googletest`.

## Project Layout

- `lib/myAlgo/` contains the reusable library code
- `lib/myAlgo/image.h` defines the grayscale image type used by the algorithms
- `lib/myAlgo/gaussian_filter.h` and `lib/myAlgo/gaussian_filter.cpp` implement the Gaussian filter
- `UnitTest/` contains GoogleTest-based unit tests
- `build.sh` and `test.sh` mirror the local and CI build/test steps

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
./build.sh
```

Build outputs are written to:

- `build/bin` for executables
- `build/lib` for libraries

## Test

Run all tests with:

```bash
./test.sh
```

## CI

GitHub Actions runs the following on every push and pull request:

1. Checks out the repository with submodules
2. Builds the project with `./build.sh`
3. Runs tests with `./test.sh`
4. Publishes the generated test report in the Actions UI
