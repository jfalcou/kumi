<img src="doc/logo.svg" alt="KUMI logo: stack of triangles of variable shades of purple" width="8%" align="left"/>

# KUMI - C++20 Compact Tuple Tools

[![Integration](https://github.com/jfalcou/kumi/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/kumi/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/kumi/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/kumi/coverage/)
[![CI](https://github.com/jfalcou/kumi/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/kumi/actions/workflows/ci.yml?query=event%3Aschedule)

[![Release](https://img.shields.io/github/v/release/jfalcou/kumi?style=plastic&label=release)](https://github.com/jfalcou/kumi/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![DOI](https://img.shields.io/badge/DOI-10.5281%2Fzenodo.14065421-blue?style=plastic)](https://doi.org/10.5281/zenodo.14065421)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)

<br clear="left"/>

**KUMI** is a header-only C++20 library of tuples, records, and algorithms on them. Its tuple is close to
`std::tuple`, with an interface designed for C++20. The library is built with the
[COPACABANA](https://jfalcou.github.io/copacabana/) CMake functions.

## Features

- **Header-only**: the header `<kumi/kumi.hpp>` contains the whole library, and the CMake target `kumi::kumi` sets its
  include path and its C++ standard.
- **Tuples**: `kumi::tuple` stores elements of different types, and `kumi::array` elements of one type. An element
  is read by its index, by its type, or by a structured binding.
- **Records**: each field of a `kumi::record` has an identifier, such as `"x"_id`, by which it is read.
- **Algorithms**: each [algorithm](https://jfalcou.github.io/kumi/group__kumi__algorithm.html) is a callable object,
  which can be passed to another function as it is.
- **User-defined types**: the algorithms accept a class that has specializations of `std::tuple_size` and
  `std::tuple_element` and a free function `get`.
- **Compile time**: the [compile time](https://jfalcou.github.io/kumi/compile-time.html) of **KUMI** and of the
  standard library is measured on the same operations.
- **Version**: `kumi::version` gives the major and minor version numbers, and `kumi::codename` the release name.

## Example

### Tuple

`kumi::make_tuple` builds a `kumi::tuple`, whose elements are read by `kumi::get` or by a structured binding.
`kumi::for_each_index` calls a function on each element and its index, and `kumi::transpose` turns the tuple of three
students into a tuple whose first element has their three grade point averages:

```cpp
#include <iostream>
#include <kumi/kumi.hpp>

auto get_student(int id)
{
        if (id == 0)  return kumi::make_tuple(3.8, 'A', "Lisa Simpson");
  else  if (id == 1)  return kumi::make_tuple(2.9, 'C', "Milhouse Van Houten");
  else  if (id == 2)  return kumi::make_tuple(1.7, 'D', "Ralph Wiggum");
  else                return kumi::make_tuple(0. , 'F', "Unknown");
}

int main()
{
  auto student0 = get_student(0);

  std::cout << "ID: 0, "
            << "GPA: "    << kumi::get<0>(student0) << ", "
            << "grade: "  << kumi::get<1>(student0) << ", "
            << "name: "   << kumi::get<2>(student0) << '\n';

  auto [ gpa1, grade1, name1 ] = get_student(1);
  std::cout << "ID: 1, "
            << "GPA: "   << gpa1   << ", "
            << "grade: " << grade1 << ", "
            << "name: "  << name1  << '\n';
  std::cout << "\n";

  auto all_students = kumi::make_tuple(get_student(0),get_student(1),get_student(2));

  kumi::for_each_index( [](auto i, auto const& m) { std::cout << "Data #" << i << " : " << m << "\n";}
                      , all_students
                      );
  std::cout << "\n";

  auto grades = kumi::get<0>(kumi::transpose(all_students));
  std::cout << grades << "\n";
}
```

Run this program on [Compiler Explorer](https://godbolt.org/z/c5q1cnax9).

### Record

`kumi::make_record` builds a `kumi::record` from fields. A field is an identifier and its value, such as
`"GPA"_id = 3.8`, and the `_id` literal is declared in the namespace `kumi::literals`. A field's
[label](https://jfalcou.github.io/kumi/glossary.html#kumi_nomenclature_label) is its identifier's name.

`kumi::get` reads a field's value by its label, while a structured binding gives the fields, which are printed with
their labels. `kumi::for_each_field` calls a function on each field's label and value:

```cpp
#include <iostream>
#include <kumi/kumi.hpp>

using namespace kumi::literals;
auto get_student(int id)
{
        if (id == 0)  return kumi::make_record("GPA"_id = 3.8, "grade"_id = 'A');
  else  if (id == 1)  return kumi::make_record("GPA"_id = 2.9, "grade"_id = 'C');
  else  if (id == 2)  return kumi::make_record("GPA"_id = 1.7, "grade"_id = 'D');
  else                return kumi::make_record("GPA"_id = 0. , "grade"_id = 'F');
}

int main()
{
  auto student0 = get_student(0);

  std::cout << "ID: 0, "
            << "GPA: "    << kumi::get<"GPA">(student0)   << ", "
            << "grade: "  << kumi::get<"grade">(student0) << '\n';

  auto [ gpa1, grade1 ] = get_student(1);
  std::cout << "ID: 1, "
            << gpa1   << ", "
            << grade1 << '\n';
  std::cout << "\n";

  auto all_students = kumi::make_record(
                      "Lisa Simpson"_id         = get_student(0),
                      "Milhouse Van Houten"_id  = get_student(1),
                      "Ralph Wiggum"_id         = get_student(2)
                      );

  kumi::for_each_field( [](auto name, auto const& m) { std::cout << "Student: " << name << ", Data : " << m << "\n";}
                      , all_students
                      );
  std::cout << "\n";
}
```

Run this program on [Compiler Explorer](https://godbolt.org/z/sfb3djrPM).

## Installation

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake):

```cmake
CPMAddPackage(NAME kumi GIT_REPOSITORY "https://github.com/jfalcou/kumi.git" GIT_TAG main)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE kumi::kumi)
```

**KUMI** can also be fetched by [FetchContent](https://jfalcou.github.io/kumi/setup.html#setup-fetchcontent),
[cloned with Git](https://jfalcou.github.io/kumi/setup.html#setup-git-clone), or copied as a
[single header](https://jfalcou.github.io/kumi/setup.html#setup-standalone).

## Supported Compilers

**KUMI** compiles as C++20 with one of these compilers:

| Compiler | Minimum version |
|---|---|
| GCC | 14 |
| Clang | 19 |
| Apple Clang | 15 |
| MSVC | Visual Studio 2022 |
| clang-cl | 19 |
| Emscripten | 5 |
| Intel icpx | 2025 |
| NVIDIA nvcc | 13.2.5 |
| NVIDIA nvc++ | 26.3.0 |
| Clang for HIP | ROCm 6.0 |

## Documentation

The **KUMI** documentation is online at [https://jfalcou.github.io/kumi](https://jfalcou.github.io/kumi).

## Building and Testing

```bash
cmake -S . -B build -G Ninja
cmake --build build --target kumi-test
ctest --test-dir build
```

`cmake --list-presets` lists the presets in `CMakePresets.json`, one per compiler and variant, such as `gcc-sanitize`.

| Option | Default | Effect |
|---|---|---|
| `KUMI_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `KUMI_BUILD_DOCUMENTATION` | `OFF` | adds the target `kumi-doxygen` |
| `KUMI_BENCHMARK_DOCUMENTATION` | `OFF` | with `KUMI_BUILD_DOCUMENTATION`, adds the latest compilation benchmark results of the `ct-bench` branch to the documentation |
| `KUMI_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `KUMI_ENABLE_COVERAGE` | `OFF` | adds the target `kumi-coverage-report` |
| `KUMI_COMPILE_COST` | `OFF` | adds the target `kumi-compile-cost-report`, which measures the peak memory and the CPU time that each test takes to compile |
| `KUMI_EXTERNAL_DEPENDENCIES` | `OFF` | takes **TTS** from the installed packages, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |
| `KUMI_BUILD_BENCHMARKS` | `OFF` | adds the target `kumi-bench`, which builds the compilation benchmark |
| `KUMI_TIME_TRACE` | `OFF` | with `KUMI_BUILD_BENCHMARKS`, adds the target `kumi-bench-time-trace`, which breaks the compile time of the benchmark units down by phase |
| `KUMI_BENCH_CXX26` | `OFF` | with `KUMI_BUILD_BENCHMARKS`, adds the C++26 version of the benchmark, which needs g++ 16 or later |

## Contributing

Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/kumi/issues), and changes are
submitted as pull requests. A pull request follows the [contribution guide](CONTRIBUTING.md).

The project's [pre-commit](https://pre-commit.com/) hooks format the code before each commit, once
`cmake --build build --target kumi-setup-hooks` installs them.

Every participant follows the [code of conduct](CODE_OF_CONDUCT.md).

## License

**KUMI** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):

```text
Boost Software License - Version 1.0 - August 17th, 2003

Copyright : KUMI Project Contributors

Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the
software and accompanying documentation covered by this license (the "Software") to use, reproduce,
display, distribute, execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the
following:

The copyright notices in the Software and this entire statement, including the above license grant,
this restriction and the following disclaimer, must be included in all copies of the Software, in
whole or in part, and all derivative works of the Software, unless such copies or derivative works
are solely in the form of machine-executable object code generated by a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND
NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE
BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
