//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#error This file is for documentation only - DO NOT INCLUDE
//! @mainpage Introduction
//!
//! **KUMI** is a header-only C++20 library of tuples, records, and algorithms on them. Its tuple is close to
//! `std::tuple`, with an interface designed for C++20. The library is built with the
//! [COPACABANA](https://jfalcou.github.io/copacabana/) CMake functions.
//!
//! # Features
//!
//! - **Header-only**: the header `<kumi/kumi.hpp>` contains the whole library, and the CMake target `kumi::kumi` sets
//!   its include path and its C++ standard.
//! - **Tuples**: kumi::tuple stores elements of different types, and kumi::array elements of one type. An element is
//!   read by its index, by its type, or by a structured binding.
//! - **Records**: each field of a kumi::record has an identifier, such as `"x"_id`, by which it is read.
//! - **Algorithms**: each [algorithm](@ref kumi_algorithm) is a callable object, which can be passed to another
//!   function as it is.
//! - **User-defined types**: the algorithms accept a class that follows the
//!   [tuple protocol](@ref glossary-tuple-protocol), with specializations of `std::tuple_size` and
//!   `std::tuple_element` and a free function `get`.
//! - **Compile time**: the [compile time](@ref compile-time) of **KUMI** and of the standard library is measured on
//!   the same operations.
//! - **Version**: kumi::version gives the major and minor version numbers, and kumi::codename the release name.
//!
//! # Example
//!
//! ## Tuple
//!
//! kumi::make_tuple builds a kumi::tuple, whose elements are read by `%kumi::get` or by a structured binding.
//! kumi::for_each_index calls a function on each element and its index, and kumi::transpose turns the tuple of three
//! students into a tuple whose first element has their three grade point averages:
//!
//! @godbolt{doc/introduction/tuple.cpp,snippet}
//!
//! ## Record
//!
//! kumi::make_record builds a kumi::record from fields. A field is an identifier and its value, such as
//! `"GPA"_id = 3.8`, and the `_id` literal is declared in the namespace `kumi::literals`. A field's
//! [label](@ref kumi_nomenclature_label) is its identifier's name.
//!
//! `%kumi::get` reads a field's value by its label, while a structured binding gives the fields, which are printed
//! with their labels. kumi::for_each_field calls a function on each field's label and value:
//!
//! @godbolt{doc/introduction/record.cpp,snippet}
//!
//! # Installation
//!
//! With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake):
//!
//! @code{.cmake}
//! CPMAddPackage(NAME kumi GIT_REPOSITORY "https://github.com/jfalcou/kumi.git" GIT_TAG main)
//! add_executable(my_app main.cpp)
//! target_link_libraries(my_app PRIVATE kumi::kumi)
//! @endcode
//!
//! **KUMI** can also be fetched by @ref setup-fetchcontent "FetchContent", @ref setup-git-clone "cloned with Git", or
//! copied as a @ref setup-standalone "single header".
//!
//! # Supported Compilers
//!
//! **KUMI** compiles as C++20 with one of these compilers:
//!
//! | Compiler | Minimum version |
//! |---|---|
//! | GCC | 14 |
//! | Clang | 19 |
//! | Apple Clang | 15 |
//! | MSVC | Visual Studio 2022 |
//! | clang-cl | 19 |
//! | Emscripten | 5 |
//! | Intel icpx | 2025 |
//! | NVIDIA nvcc | 13.2.5 |
//! | NVIDIA nvc++ | 26.3.0 |
//! | Clang for HIP | ROCm 6.0 |
//!
//! # Documentation
//!
//! Every **KUMI** entity is in the namespace @ref kumi.
//!
//! # Building and Testing
//!
//! @code{.sh}
//! cmake -S . -B build -G Ninja
//! cmake --build build --target kumi-test
//! ctest --test-dir build
//! @endcode
//!
//! The build takes @ref testing-options "CMake options", such as `KUMI_ENABLE_SANITIZERS`.
//!
//! # Contributing
//!
//! Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/kumi/issues). Changes are
//! submitted as pull requests, and a pull request follows the [contribution guide](@ref contributing).
//!
//! # License
//!
//! **KUMI** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):
//!
//! ```text
//! Boost Software License - Version 1.0 - August 17th, 2003
//!
//! Copyright : KUMI Project Contributors
//!
//! Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the software and
//! accompanying documentation covered by this license (the "Software") to use, reproduce, display, distribute, execute,
//! and transmit the Software, and to prepare derivative works of the Software, and to permit third-parties to whom the
//! Software is furnished to do so, all subject to the following:
//!
//! The copyright notices in the Software and this entire statement, including the above license grant, this restriction
//! and the following disclaimer, must be included in all copies of the Software, in whole or in part, and all
//! derivative works of the Software, unless such copies or derivative works are solely in the form of
//! machine-executable object code generated by a source language processor.
//!
//! THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE
//! WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT SHALL THE
//! COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN
//! CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
//! THE SOFTWARE.
//! ```
