## libplankton
  - C++ header-only library to provide vectorised mathematical operations
  - Originally written as part of [Ammonite](https://github.com/stuarthayhurst/ammonite-engine), extracted here

## Installing libplankton:
  - `sudo make headers`

## Build system:
  - ### Targets:
    - `build` supports `-j[CORE COUNT]`
    - `make build` - Builds the tests
    - `make headers` - Installs libplankton headers and `plankton.pc` to the system
    - `make uninstall` - Removes installed headers
      - Custom install locations must be specified the same way as they were installed
    - `make clean` - Cleans the build area (`build/`)
  - All targets and optional flags are documented [here](docs/CONTRIBUTING.md#build-system)
  - Set the environment variable `PREFIX_DIR` to configure the base install path
    - The `headers` and `uninstall` targets have additional path options

## Dependencies:
  - Package names are correct for Debian, other distros may vary
  - `make`
  - `pkgconf`
  - `coreutils`
  - `sed`
  - `python3`
  - `g++ (16+)` **OR** `clang++ (19+)`
    - If using clang++, use `CXX="clang++" make [TARGET]`
      - `USE_LLVM_CPP=true` might be useful for systems without (a new enough) GCC
    - When swapping between different compilers, run `make clean`
  - ### Libraries:
    - `libglm-dev`
  - ### Linting:
    - `clang-tidy (22+)`

## Usage:
  - Compiling with `-fno-math-errno` will provide much better results
  - Only C++-26 is supported
  - Results are only "good enough", no effort is made to keep results compliant with any given standard
    - Its usage designed for real-time graphics, not anything requiring precision

## Licence:
  - This project is available under the terms of the MIT License
    - These terms can be found in `LICENCE.txt`
