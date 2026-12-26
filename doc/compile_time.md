Compile Time {#compile-time}
============

@tableofcontents

**KUMI** is a header-only library, so a translation unit that uses a product type instantiates the library's templates
whenever it is compiled. The **KUMI** compilation benchmark measures that cost on header inclusion and on 25 operations.
The operations are written twice, once with **KUMI** and once with the standard library, on a tuple and on a power type.
A power type is a product type whose elements all have one type. The standard library has no record type, so the
benchmark compares kumi::record with kumi::tuple instead. In a second measurement, 21 operations also have a third side,
which uses the standard library and C++26 language features.

# Protocol {#kumi_compile_time_protocol}

A push to the **KUMI** main branch that changes the headers or the benchmark starts a measurement on a
[GitHub-hosted runner](https://docs.github.com/en/actions/reference/runners/github-hosted-runners). The runner is a
virtual machine with 4 cores, which compiles all the benchmark units with clang. The results come from the last
measurement:

@htmlinclude bench-meta.html

- A point is a unit compiled at one size. Each unit is compiled `Compilations per point` times, and the point shows its
  median CPU time.
- clang reports the user CPU time and the peak memory of a compilation through `-fproc-stat-report`. A point's tooltip
  gives both.
- The units are compiled in the Debug configuration, with `-g -std=gnu++20` and no optimization flag, so the compile
  time of a unit includes code generation and debug information generation.
- The runner compiles 4 units at a time. Every unit is compiled once before any unit is compiled again, so a runner
  slowdown affects all of an operation's sides.
- The compiled programs are never run, and no time includes the link step.

The runner's processor can change from one measurement to the next, so times are comparable only within one measurement.

The same push starts the C++26 measurement on a second runner, which compiles all the units again with g++ 16, together
with the units of the [C++26 side](@ref kumi_compile_time_cxx26). When a push's C++26 measurement fails, the previous
C++26 results stay, so their commit differs from the clang one. The results come from the last successful C++26
measurement:

@htmlinclude bench-meta-cxx26.html

- The option `-fproc-stat-report` exists in clang alone, so the script `measure.py` runs each g++ compilation and reads
  its cost from `wait4`. g++ starts two processes, `cc1plus` and the assembler. The user CPU time is the sum over
  g++ and these two processes. The peak memory is the highest memory use of a single process.
- The units are compiled with `-g -std=gnu++26`, 4 at a time, with the other flags of the clang measurement.
- `bindings` has no C++26 side, so its g++ points have no chart. Their spread is the measurement noise.

# Workload {#kumi_compile_time_workload}

The benchmark's product types contain elements of type `elem<I>`. The structure `elem<I>` contains an `int` and compares
by value.

The heterogeneous shape gives the element of index `I` the type `elem<I>`, so that no instantiation is shared between
two elements.

The homogeneous shape gives all the elements the type `elem<0>`. **KUMI** stores a product type as an array when its
elements share a type, while `std::tuple` stores the elements in distinct base classes. In `payload.hpp`, that type is
`elem<I * 0>`, which depends on `I`: with `elem<0>`, clang 18 expands `product_of<element<I>...>` to a single element in
some of the sources.

The operations run on three kinds of product type:

- A tuple, kumi::tuple against `std::tuple`, in both shapes.
- A power type, kumi::array against `std::array`, in the homogeneous shape. The standard side reads the elements through
  `std::get` and `std::apply`, and builds its results with `std::array`.
- A record, kumi::record against kumi::tuple, in the heterogeneous shape. A record field contains a name and a value,
  and the benchmark's fields are named `f000`, `f001`, and so on.

The header `payload.hpp` defines the shapes. For each kind, it also defines the alias `product_of<T...>`, which is the
product type with the element types `T...`.

CMake generates a source file per point, which defines `BENCH_N` as the number of elements and includes the operation's
source. The source file also defines:

- `BENCH_KUMI` on the **KUMI** side.
- `BENCH_HOMOGENEOUS` for the homogeneous shape and for a power type.
- `BENCH_ARRAY` for a power type, and `BENCH_RECORD` for a record.

On the standard side, `payload.hpp` defines `product_of<T...>` for a tuple as `std::tuple<T...>`:

```cpp
#include <compare>
#include <cstddef>
#include <tuple>
#include <utility>

#if !defined(BENCH_N)
#define BENCH_N 16
#endif

template<std::size_t I> struct elem
{
  int value = I;

  friend constexpr auto operator<=>(elem const&, elem const&) = default;
};

#if defined(BENCH_HOMOGENEOUS)
template<std::size_t I> using element = elem<I * 0>;
#else
template<std::size_t I> using element = elem<I>;
#endif

using bench_indices = std::make_index_sequence<BENCH_N>;

template<typename... T> using product_of = std::tuple<T...>;
```

# Test code {#kumi_compile_time_code}

An operation has two source files, under `kumi/` and `std/` of
[benchmarks/compilation](https://github.com/jfalcou/kumi/tree/main/benchmarks/compilation). A file's `run` function
calls the operation on a product type of `BENCH_N` elements and returns a value computed from the result. The function
`main` returns `run(bench_indices{})`, except in two operations:

- `bindings` has no `run` function, and decomposes a product type of four elements for any value of `BENCH_N`. The time
  of `bindings` is the cost of the headers and of one structured binding. The `bindings` unit is the same at every size,
  so the spread of its points is the measurement noise. The spread is listed with each measurement's results, under
  [Protocol](@ref kumi_compile_time_protocol).
- `instantiate` instantiates `BENCH_N * 32` product types of two elements through `sizeof`, and calls no function on
  them. Each type contains an empty `distinct<I>`, which makes the types distinct. The time of `instantiate` is the cost
  of the class templates and of the headers.

The standard side computes the same result as the **KUMI** side. Where the standard library has a function for the
operation, the standard side calls it. Otherwise, the operation is written with `std::apply`, `std::get`, and an index
sequence. The callables are called through `std::invoke`, as they are through kumi::invoke in the **KUMI** algorithms.

A source includes the headers its code uses:

- The standard side includes `<tuple>`, with `<functional>` where it calls `std::invoke` and `<algorithm>` where it
  calls `std::max` or `std::min`. `flatten` includes `<array>` for its index table.
- The **KUMI** side includes `<kumi/tuple.hpp>` and the algorithm's header.
- `payload.hpp` adds `<array>` for a power type on the standard side, and `<kumi/array.hpp>` or `<kumi/record.hpp>` for
  a power type or a record on the **KUMI** side.

The two `apply` sources without `main` call kumi::apply and `std::apply` on the same callable:

@tab_begin

@tab{KUMI}

  ```cpp
  #include <kumi/tuple.hpp>
  #include <kumi/algorithm/apply.hpp>
  #include "payload.hpp"

  template<std::size_t... I> auto run(std::index_sequence<I...>)
  {
    product_of<element<I>...> t;
    return kumi::apply([](auto const&... e) { return (e.value + ...); }, t);
  }
  ```

@tab{Standard library}

  ```cpp
  #include <tuple>
  #include "payload.hpp"

  template<std::size_t... I> auto run(std::index_sequence<I...>)
  {
    product_of<element<I>...> t;
    return std::apply([](auto const&... e) { return (e.value + ...); }, t);
  }
  ```

@tab_end

A source declares its product types through the `payload.hpp` aliases, so that one source compiles for the three kinds.
On a record:

- kumi::get returns the field at an index. A **KUMI** source reads the field's value through the macro `BENCH_VALUE`,
  which calls kumi::field_value_of on a record and expands to its argument on the other kinds.
- `cartesian_product`, `cat`, and `zip` take a second product type, declared with the alias `other_of`. A record's field
  names are unique, so the second record has names of its own, `g000`, `g001`, and so on. On the other kinds, `other_of`
  is `product_of`.
- `transpose` takes a record of kumi::tuple pairs, declared with the alias `pair_of`. The transpose of a record of
  records would put fields of the same name in one record.
- `push_front` adds a field named `h000`, which the macro `BENCH_FIELD` creates.
- kumi::map_index takes no record, so `map_index` is not measured on a record.

On a tuple, most of the 25 operations call one function on the **KUMI** side. The standard side combines `std::apply` or
`std::get` with a fold or an index sequence for most of them. On both sides, `fold` and `inclusive_scan_left` start from
an initial value.

On a power type, the **KUMI** side of `make` calls kumi::make_array, and the standard side builds a `std::array` from
the elements. On a record, `make` calls kumi::make_record.

Operation             | **KUMI**                                   | Standard library
--------------------- | ------------------------------------------ | -----------------------------------------------
`any_of`              | kumi::any_of                               | `std::apply` and a fold of logical or
`apply`               | kumi::apply                                | `std::apply`
`bindings`            | a structured binding of four elements      | a structured binding of four elements
`cartesian_product`   | kumi::cartesian_product of a tuple and a pair | `std::get` over indices computed by `%` and `/`
`cat`                 | kumi::cat of two product types             | `std::tuple_cat`
`compare`             | `operator==`                               | `operator==`
`count_if`            | kumi::count_if                             | `std::apply` and a fold of `+`
`extract`             | kumi::extract of the middle half           | `std::get` over a shifted index sequence
`flatten`             | kumi::flatten of pairs                     | `std::get` over an index table
`fold`                | kumi::fold_left                            | `std::apply` and a fold over the comma operator
`for_each`            | kumi::for_each                             | `std::apply` and a fold over the comma operator
`get`                 | kumi::get of all the elements              | `std::get` of all the elements
`inclusive_scan_left` | kumi::inclusive_scan_left                  | `std::apply` and a `std::tuple` of partial sums
`inner_product`       | kumi::inner_product of two tuples          | `std::get` and a fold over the comma operator
`instantiate`         | many kumi::tuple types of two elements     | many `std::tuple` types of two elements
`make`                | kumi::make_tuple                           | `std::make_tuple`
`map`                 | kumi::map                                  | `std::apply` and `std::make_tuple`
`map_index`           | kumi::map_index                            | `std::make_tuple` over an index sequence
`max`                 | kumi::max                                  | `std::apply` and `std::max`
`min`                 | kumi::min                                  | `std::apply` and `std::min`
`push_front`          | kumi::push_front                           | `std::apply` and `std::make_tuple`
`reverse`             | kumi::reverse                              | `std::get` over a reversed index sequence
`sum`                 | kumi::sum                                  | `std::apply` and a fold of `std::plus`
`transpose`           | kumi::transpose of pairs                   | `std::get` over two index sequences
`zip`                 | kumi::zip of two product types             | `std::get` on both types over an index sequence

# C++26 side {#kumi_compile_time_cxx26}

The C++26 side has 21 operations, written under `std26/` with the standard library and the C++26 language. It
includes the same headers as the standard side, and has the same functions, callables, and types. The two sides differ
only by three language constructs, none of which **KUMI** uses:

- A structured binding pack such as `auto const& [... e] = t;` replaces `std::apply`. It also replaces an index sequence
  that only enumerates the elements.
- Pack indexing such as `e...[I]` replaces `std::get<I>` on the bound elements.
- The expansion statement `template for` over `{e...}` replaces a fold of statements over a product type.

In `apply`, the function `run` calls the callable on a structured binding pack:

```cpp
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto f = [](auto const&... x) { return (x.value + ...); };
  auto const& [... e] = t;

  return f(e...);
}
```

No construct replaces a library call such as `std::tuple_cat`, which stays in the C++26 source of `cat`. `bindings`,
`compare`, `instantiate`, and `make` have no C++26 side, since no construct changes them. A record has no C++26 side,
as it has no standard side.

clang 22 lacks `template for`, so the three sides are compiled with g++ 16 for the C++26 measurement. Its charts compare
the three sides, and its tables the C++26 side with **KUMI**. The two measurements use different compilers, standards,
and measuring tools, and possibly different commits, so their times are not comparable.

# Headers {#kumi_compile_time_headers}

A header unit includes a single header and builds nothing. It does not depend on `BENCH_N`. A header unit and a point
are compiled the same number of times, in the same build. The algorithm headers have no unit, and their cost is part of
each operation's time.

An empty unit includes no header, and gives the fixed cost of a compilation in the benchmark. The time of a header unit
less the time of the empty unit is the cost of the header alone.

The length of a bar gives the CPU time of a unit, and its label gives the CPU time and the peak memory. With clang at
C++20:

@htmlinclude bench-headers.html

With g++ 16 at C++26:

@htmlinclude bench-headers-cxx26.html

# Product types {#kumi_compile_time_types}

Five operations build, read, compare, decompose, or instantiate a product type, without an algorithm.

A chart gives the median CPU time of an operation against the number of elements, or against `BENCH_N` for `bindings`
and `instantiate`, in a tab per kind of product type. The `get` tab also has the C++26 charts, below the clang charts.

@tab_begin

@tab{make}

  @htmlinclude bench-make.html

@tab{get}

  @htmlinclude bench-get.html

@tab{compare}

  @htmlinclude bench-compare.html

@tab{bindings}

  @htmlinclude bench-bindings.html

@tab{instantiate}

  @htmlinclude bench-instantiate.html

@tab_end

# Summary {#kumi_compile_time_summary}

Each of the 20 algorithms has its charts on its reference entry, linked from the table. Each chart plots the median
CPU time of a unit that calls the algorithm, headers included, against the number of elements:

- On a tuple and on a power type, it compares **KUMI** with the standard library.
- On a record, it compares kumi::record with kumi::tuple.

Below these charts, the C++26 charts compare the three sides on a tuple and on a power type, on a time scale of their
own.

The tables give, in seconds, the operation times at the largest size and their growth from the smallest size to the
largest. They also give, for each operation, the ratio of its two times, computed before rounding:

- On a tuple and on a power type, the ratio is the standard library time divided by the **KUMI** time, so a ratio above
  1 means that the **KUMI** unit compiles faster.
- On a record, the ratio is the kumi::tuple time divided by the kumi::record time, so a ratio above 1 means that the
  record unit compiles faster.
- In the C++26 tables, the ratio is the C++26 side's time divided by the **KUMI** time, both measured with g++ 16.

A growth is within the measurement noise when it is smaller than the spread of the `bindings` points in the same
measurement.

A unit's compile time includes its headers' compile time. The product type headers and the standard library headers are
also [measured alone](@ref kumi_compile_time_headers). The header time does not depend on the number of elements, so
the growth of a unit's compile time from one number of elements to another measures the operation alone. The charts
give the compile time at every size, and the tables its growth from the smallest size to the largest. On the standard
side, `<functional>` adds a constant time to the 11 units that call `std::invoke`, about 0.15 s with clang 22 and with
g++ 16. These units' ratios include that time, while the units' growth excludes it.

@htmlinclude bench-table.html
