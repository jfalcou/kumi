//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#error This file is for documentation only - DO NOT INCLUDE
//! @page kumi_compile_time Compile Time
//!
//! @tableofcontents
//!
//! **KUMI** is a header-only library, so a translation unit that uses a product type instantiates the templates of the
//! library whenever it is compiled. The compilation benchmark of **KUMI** measures that cost on the inclusion of the
//! headers and on 25 operations. The operations are written twice, once with **KUMI** and once with the standard
//! library, on a tuple and on a power type. A power type is a product type whose elements all have one type. On a
//! record, which the standard library lacks, the operations run on kumi::record and on kumi::tuple. A second
//! measurement adds a third side to 21 operations, which uses the standard library and the language of C++26.
//!
//! @section kumi_compile_time_protocol Protocol
//!
//! A push to the main branch of **KUMI** that changes the headers or the benchmark starts a measurement on a
//! [GitHub-hosted runner](https://docs.github.com/en/actions/reference/runners/github-hosted-runners), a virtual
//! machine with 4 cores, which compiles all the units of the benchmark with clang. The results come from the last
//! measurement:
//!
//! @htmlinclude bench-meta.html
//!
//! - A point is a unit compiled at one size. A unit is compiled the number of times that Compilations per point
//!   gives, and the time of a point is the median of these compilations.
//! - clang reports the user CPU time and the peak memory of a compilation through `-fproc-stat-report`. The
//!   tooltip of a point gives both.
//! - The units are compiled in the Debug configuration, with `-g -std=gnu++20` and no optimization flag, so a time
//!   includes the code generation and the debug information.
//! - The runner compiles 4 units at a time, and every unit once before any unit a second time, so a slowdown of the
//!   runner affects all the sides of an operation.
//! - Nothing is run, and no time includes the link.
//!
//! The processor of the runner can change from one measurement to the next, so the times of a measurement compare only
//! with one another.
//!
//! The same push starts the C++26 measurement on a second runner, which compiles all the units again with g++ 16,
//! together with the units of the [C++26 side](@ref kumi_compile_time_cxx26). The two lists give different commits when
//! the C++26 measurement of the last push failed. The results come from the last C++26 measurement:
//!
//! @htmlinclude bench-meta-cxx26.html
//!
//! - `-fproc-stat-report` is an option of clang alone, so the script `measure.py` runs each compilation of g++ and
//!   reads from `wait4` the user CPU time of g++ and of the processes it starts, `cc1plus` and the assembler, with the
//!   largest of their peak memories.
//! - The units are compiled with `-g -std=gnu++26`, 4 at a time, with the other flags of the measurement of clang.
//! - The spread of `bindings` comes from its units compiled by g++, which have no chart, since `bindings` has no C++26
//!   side.
//!
//! @section kumi_compile_time_workload Workload
//!
//! The product types of the benchmark contain elements of type `elem<I>`. The structure `elem<I>` contains an `int`
//! and compares by value.
//!
//! The heterogeneous shape gives the element of index `I` the type `elem<I>`, so that no instantiation is shared
//! between two elements.
//!
//! The homogeneous shape gives all the elements the type `elem<0>`. **KUMI** stores a product type whose elements share
//! a type as an array, while `std::tuple` stores the elements in distinct base classes. In `payload.hpp`, that type is
//! `elem<I * 0>`, which depends on `I`: with `elem<0>`, clang 18 expands `product_of<element<I>...>` to a single
//! element in some of the sources.
//!
//! The operations run on three kinds of product type:
//!
//! - A tuple, kumi::tuple against `std::tuple`, in both shapes.
//! - A power type, kumi::array against `std::array`, in the homogeneous shape. The standard side reads the elements
//!   through `std::get` and `std::apply`, and builds its results with `std::array`.
//! - A record, kumi::record against kumi::tuple, in the heterogeneous shape. A field of a record contains a name and
//!   a value, and the fields of the benchmark are named `f000`, `f001`, and so on.
//!
//! The header `payload.hpp` defines the shapes and the alias `product_of<T...>`, which is the product type of the kind
//! with the elements `T...`. CMake generates a source file per point, which defines the number of elements as
//! `BENCH_N` and includes the source of the operation. The source file also defines:
//!
//! - `BENCH_KUMI` on the **KUMI** side.
//! - `BENCH_HOMOGENEOUS` for the homogeneous shape and for a power type.
//! - `BENCH_ARRAY` for a power type, and `BENCH_RECORD` for a record.
//!
//! The part of `payload.hpp` that defines a tuple of the standard side is the following.
//!
//! @code
//! #include <compare>
//! #include <cstddef>
//! #include <tuple>
//! #include <utility>
//!
//! #if !defined(BENCH_N)
//! #define BENCH_N 16
//! #endif
//!
//! template<std::size_t I> struct elem
//! {
//!   int value = I;
//!
//!   friend constexpr auto operator<=>(elem const&, elem const&) = default;
//!   friend constexpr bool operator==(elem const&, elem const&) = default;
//! };
//!
//! #if defined(BENCH_HOMOGENEOUS)
//! template<std::size_t I> using element = elem<I * 0>;
//! #else
//! template<std::size_t I> using element = elem<I>;
//! #endif
//!
//! using bench_indices = std::make_index_sequence<BENCH_N>;
//!
//! template<typename... T> using product_of = std::tuple<T...>;
//! @endcode
//!
//! @section kumi_compile_time_code Test code
//!
//! An operation has two source files, under `kumi/` and `std/` of
//! [benchmarks/compilation](https://github.com/jfalcou/kumi/tree/main/benchmarks/compilation). The function `run` of a
//! file calls the operation on a product type of `BENCH_N` elements and returns a value of the result. The function
//! `main` returns `run(bench_indices{})`, except in two operations:
//!
//! - `bindings` has no function `run`, and decomposes a product type of four elements whatever `BENCH_N`. The time of
//!   `bindings` is the cost of the headers and of one structured binding. Its points compile the same unit at every
//!   size, so their spread gives the noise of a point, which the list of the measurement gives.
//! - `instantiate` instantiates `BENCH_N * 32` product types of two elements through `sizeof`, and calls no function
//!   on them. Each type contains an empty `distinct<I>`, which makes the types distinct. The time of `instantiate`
//!   is the cost of the class templates and of the headers. Its chart gives the time against `BENCH_N`, with 32 types
//!   per unit of `BENCH_N`.
//!
//! The standard side computes the same result as the **KUMI** side. Where the standard library has a function for the
//! operation, the standard side calls it. Otherwise, the standard side writes the operation with `std::apply`,
//! `std::get`, and an index sequence, and calls the callables through `std::invoke`, as the algorithms of **KUMI** use
//! kumi::invoke.
//!
//! A source includes the headers its code uses:
//!
//! - The standard side includes `<tuple>`, with `<functional>` where it calls `std::invoke` and `<algorithm>` where it
//!   calls `std::max` or `std::min`. `flatten` includes `<array>` for its table of indices.
//! - The **KUMI** side includes `<kumi/tuple.hpp>` and the header of the algorithm.
//! - `payload.hpp` adds `<array>` for a power type on the standard side, and `<kumi/array.hpp>` or `<kumi/record.hpp>`
//!   for a power type or a record on the **KUMI** side.
//!
//! Without the function `main`, the two files of `apply` are the following.
//!
//! @tab_begin
//!
//! @tab{KUMI}
//!
//!   @code
//!   #include <kumi/tuple.hpp>
//!   #include <kumi/algorithm/apply.hpp>
//!   #include "payload.hpp"
//!
//!   template<std::size_t... I> auto run(std::index_sequence<I...>)
//!   {
//!     product_of<element<I>...> t;
//!     return kumi::apply([](auto const&... e) { return (e.value + ...); }, t);
//!   }
//!   @endcode
//!
//! @tab{Standard library}
//!
//!   @code
//!   #include <tuple>
//!   #include "payload.hpp"
//!
//!   template<std::size_t... I> auto run(std::index_sequence<I...>)
//!   {
//!     product_of<element<I>...> t;
//!     return std::apply([](auto const&... e) { return (e.value + ...); }, t);
//!   }
//!   @endcode
//!
//! @tab_end
//!
//! A source declares its product types through the aliases of `payload.hpp`, so that one source serves the three
//! kinds. On a record:
//!
//! - kumi::get returns the field of an index. A **KUMI** source reads its value through the macro `BENCH_VALUE`,
//!   which calls kumi::field_value_of on a record and gives its argument on the other kinds.
//! - `cartesian_product`, `cat`, and `zip` take a second product type of the alias `other_of`, whose fields are named
//!   `g000`, `g001`, and so on, since the fields of a record have unique names. On the other kinds, `other_of` is
//!   `product_of`.
//! - `transpose` takes a record of kumi::tuple pairs, by the alias `pair_of`. The transpose of a record of records
//!   would put fields of the same name in one record.
//! - `push_front` adds a field named `h000`, by the macro `BENCH_FIELD`.
//! - kumi::map_index takes no record, so `map_index` is not measured on a record.
//!
//! The 25 operations use the following functions on a tuple. On a power type, the **KUMI** side of `make` calls
//! kumi::make_array, and the standard side builds a `std::array` from the elements. On a record, `make` calls
//! kumi::make_record. `fold` and `inclusive_scan_left` pass an initial value on both sides.
//!
//! Operation             | **KUMI**                                   | Standard library
//! --------------------- | ------------------------------------------ | -----------------------------------------------
//! `any_of`              | kumi::any_of                               | `std::apply` and a fold of logical or
//! `apply`               | kumi::apply                                | `std::apply`
//! `bindings`            | a structured binding of four elements      | a structured binding of four elements
//! `cartesian_product`   | kumi::cartesian_product with a pair        | `std::get` over one index sequence of pairs
//! `cat`                 | kumi::cat of two product types             | `std::tuple_cat`
//! `compare`             | `operator==`                               | `operator==`
//! `count_if`            | kumi::count_if                             | `std::apply` and a fold of `+`
//! `extract`             | kumi::extract of the middle half           | `std::get` over a shifted index sequence
//! `flatten`             | kumi::flatten of pairs                     | `std::tuple_cat` of the pairs
//! `fold`                | kumi::fold_left                            | `std::apply` and a fold over the comma operator
//! `for_each`            | kumi::for_each                             | `std::apply` and a fold over the comma operator
//! `get`                 | kumi::get of all the elements              | `std::get` of all the elements
//! `inclusive_scan_left` | kumi::inclusive_scan_left                  | `std::apply` and a `std::tuple` of partial sums
//! `inner_product`       | kumi::inner_product of two tuples          | `std::get` and a fold over the comma operator
//! `instantiate`         | many kumi::tuple types of two elements     | many `std::tuple` types of two elements
//! `make`                | kumi::make_tuple                           | `std::make_tuple`
//! `map`                 | kumi::map                                  | `std::apply` and `std::make_tuple`
//! `map_index`           | kumi::map_index                            | `std::make_tuple` over an index sequence
//! `max`                 | kumi::max                                  | `std::apply` and `std::max`
//! `min`                 | kumi::min                                  | `std::apply` and `std::min`
//! `push_front`          | kumi::push_front                           | `std::tuple_cat` after `std::make_tuple`
//! `reverse`             | kumi::reverse                              | `std::get` over a reversed index sequence
//! `sum`                 | kumi::sum                                  | `std::apply` and a fold of `std::plus`
//! `transpose`           | kumi::transpose of pairs                   | `std::get` over two index sequences
//! `zip`                 | kumi::zip of two product types             | `std::get` over one index sequence of pairs
//!
//! @section kumi_compile_time_cxx26 C++26 side
//!
//! The C++26 side writes 21 operations with the standard library and the language of C++26, under `std26/`. It keeps
//! the headers, the functions, the callables, and the types of the standard side, and changes the language alone:
//!
//! - A structured binding pack, `auto const& [... e] = t;`, replaces `std::apply`, and an index sequence that only
//!   enumerates the elements.
//! - Pack indexing, `e...[I]`, replaces `std::get<I>` on the bound elements.
//! - An expansion statement, `template for`, over `{e...}` replaces a fold of statements over a product type.
//!
//! A call that none of these constructs replaces stays, such as `std::tuple_cat`, so the C++26 side of `flatten` is
//! its standard side. **KUMI** uses none of these constructs. `bindings`, `compare`,
//! `instantiate`, and `make` have no C++26 side, since no construct changes them. A record has no C++26 side, as it
//! has no standard side.
//!
//! clang 22 lacks `template for`, so the C++26 measurement compiles the three sides with g++ 16. Its charts compare the
//! three sides, and its tables the C++26 side with **KUMI**. The compiler, the standard, the instrument of measure, and
//! possibly the commit differ from the measurement of clang, so the times of the two measurements do not compare.
//!
//! Without the function `main`, the file of `apply` on the C++26 side is the following.
//!
//! @code
//! #include <tuple>
//! #include "payload.hpp"
//!
//! template<std::size_t... I> auto run(std::index_sequence<I...>)
//! {
//!   product_of<element<I>...> t;
//!   auto f = [](auto const&... x) { return (x.value + ...); };
//!   auto const& [... e] = t;
//!
//!   return f(e...);
//! }
//! @endcode
//!
//! @section kumi_compile_time_headers Headers
//!
//! A header unit includes a single header and builds nothing. It does not depend on `BENCH_N`, and is compiled in the
//! same build, as many times as a point of the operations. The headers of the algorithms have no unit, and their cost
//! is part of the time of each operation.
//!
//! An empty unit includes no header, and gives the fixed cost of a compilation in the benchmark. The time of a header
//! unit less the time of the empty unit is the cost of the header alone.
//!
//! The length of a bar gives the CPU time of a unit, and its label gives the CPU time and the peak memory. With clang
//! at C++20:
//!
//! @htmlinclude bench-headers.html
//!
//! With g++ 16 at C++26:
//!
//! @htmlinclude bench-headers-cxx26.html
//!
//! @section kumi_compile_time_types Product types
//!
//! Five operations build, read, compare, decompose, or instantiate a product type, without an algorithm.
//!
//! A chart gives the median CPU time of an operation against the number of elements, or against `BENCH_N` for
//! `bindings` and `instantiate`, in a tab per kind of product type. The charts of `get` also give the C++26
//! measurement, below the charts of clang.
//!
//! @tab_begin
//!
//! @tab{make}
//!
//!   @htmlinclude bench-make.html
//!
//! @tab{get}
//!
//!   @htmlinclude bench-get.html
//!
//! @tab{compare}
//!
//!   @htmlinclude bench-compare.html
//!
//! @tab{bindings}
//!
//!   @htmlinclude bench-bindings.html
//!
//! @tab{instantiate}
//!
//!   @htmlinclude bench-instantiate.html
//!
//! @tab_end
//!
//! @section kumi_compile_time_summary Summary
//!
//! The charts of the 20 algorithms are on their reference entries, linked from the table. Such a chart gives the median
//! CPU time of a unit that calls the algorithm, headers included, against the number of elements, on a tuple and on a
//! power type against the standard library, and on a record against kumi::tuple. Under them, the charts of the C++26
//! measurement give the three sides on a tuple and on a power type, on a time scale of their own.
//!
//! The tables give, in seconds, the times of the operations at the largest size and the growth of each time from the
//! smallest size to the largest. They also give the ratio of the two times of each operation, computed on the times
//! before rounding:
//!
//! - On a tuple and on a power type, a ratio divides the time of the standard library by the time of **KUMI**, so a
//!   ratio above 1 means that the unit of **KUMI** compiles faster.
//! - On a record, a ratio divides the time of kumi::tuple by the time of kumi::record, so a ratio above 1 means that
//!   the unit of the record compiles faster.
//! - In the tables of the C++26 measurement, a ratio divides the time of the C++26 side by the time of **KUMI**, both
//!   compiled by g++ 16.
//!
//! A growth smaller than the spread of `bindings` in the list of its measurement is within the noise of the
//! measurement.
//!
//! A time is that of a whole unit, with the headers of its side. The [Headers](@ref kumi_compile_time_headers) section
//! measures the headers of the product types and of the standard library. The cost of an operation without the
//! headers is the growth of its time between two sizes, which the charts give at every size and the tables from the
//! smallest size to the largest.
//!
//! On the standard side, `<functional>` adds a constant time to the 11 units that call `std::invoke`, about 0.15 s with
//! clang 22 and with g++ 16. The ratios of these units include that time, and their growths do not.
//!
//! @htmlinclude bench-table.html
