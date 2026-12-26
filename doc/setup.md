Installation {#setup}
============

# Prerequisites {#setup-requirements}

- C++ standard: C++20.
- Compilers:
  - GCC 14 or later
  - Clang 19 or later
  - Apple Clang 15 or later
  - MSVC, with Visual Studio 2022 or later
  - clang-cl 19 or later
  - Emscripten 5 or later
  - Intel icpx 2025 or later
  - NVIDIA nvcc 13.2.5
  - NVIDIA nvc++ 26.3.0
  - Clang for HIP, with ROCm 6.0 or later
- CMake 3.28 or later.

When it is configured, the **KUMI** CMake project fetches the **COPACABANA** CMake functions it is built with.

@warning Under Clang 19 and 20, a kumi::tuple of more than 256 elements, or a kumi::array deduced from more than 257
values, fails to compile, with an error that ends with `exceeded expression nesting limit of 256`. **KUMI** folds over
the element types of a [product type](@ref kumi_product_type), and these compilers reject a fold expression of more
than 256 arguments. The option `-fbracket-depth=1024`, or the same option with any value above the number of elements,
raises the limit. In CMake, `target_compile_options(my_app PRIVATE -fbracket-depth=1024)` sets it. From Clang 21 on,
these product types compile without the option.

# Installation {#setup-install}

The CMake target to link is `kumi::kumi`, which sets the include path and the C++ standard.

With CPM or FetchContent, `GIT_TAG main` selects the `main` branch, and a release tag such as `v5.0` selects that
release. The `main` branch also has the changes of the [upcoming version](@ref changelog).

## CPM {#setup-cpm}

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage(NAME kumi GIT_REPOSITORY "https://github.com/jfalcou/kumi.git" GIT_TAG main)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE kumi::kumi)
```

## FetchContent {#setup-fetchcontent}

FetchContent declares the library and makes its target available:

```cmake
include(FetchContent)
FetchContent_Declare(kumi GIT_REPOSITORY "https://github.com/jfalcou/kumi.git" GIT_TAG main)
FetchContent_MakeAvailable(kumi)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE kumi::kumi)
```

## Git clone {#setup-git-clone}

The library is header-only, so it installs without a build step, under a prefix the user chooses:

```bash
git clone https://github.com/jfalcou/kumi.git
cmake -S kumi -B kumi/build -G Ninja -DKUMI_BUILD_TEST=OFF
cmake --install kumi/build --prefix <prefix>
```

A project configured with `-DCMAKE_PREFIX_PATH=<prefix>` finds the library with:

```cmake
find_package(kumi CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE kumi::kumi)
```

A project built without CMake adds `<prefix>/include` to its include path and compiles as C++20:

```bash
g++ -std=c++20 -I <prefix>/include main.cpp
```

## Single header {#setup-standalone}

The `standalone` branch has the whole library of `main` as one header, `kumi.hpp`, which needs no other library file.
`wget -P %kumi` downloads it into a folder named `%kumi`, and a program compiled beside that folder with `-I .`
includes it as `<kumi/kumi.hpp>`:

```bash
wget -P kumi https://raw.githubusercontent.com/jfalcou/kumi/refs/heads/standalone/kumi.hpp
```

# First program {#setup-first}

The program, saved as `main.cpp`, prints the library version:

@godbolt{doc/version.cpp,snippet}
