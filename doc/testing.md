Testing KUMI {#testing}
============

# Running the tests {#testing-run}

The tests can be built from the root of a [repository](https://github.com/jfalcou/kumi) clone. Unless
`KUMI_EXTERNAL_DEPENDENCIES` is set, the configure step fetches **COPACABANA** along with the test library, **TTS**:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target kumi-test
ctest --test-dir build
```

The configure command uses the default C++ compiler. With `-DCMAKE_CXX_COMPILER=<compiler>`, it uses one of the
[supported compilers](@ref setup-requirements) instead, as in `-DCMAKE_CXX_COMPILER=g++-14`.

Tests are outside the default target, so `cmake --build build` alone builds none of them. A test name is a build
target, as in `cmake --build build --target unit.tuple.algo.map.exe`. A folder of `test/unit` or `test/doc` has a target
of its own: `unit.tuple.exe` builds every test under `test/unit/tuple`. `ctest -R` runs the built tests whose name
matches a regular expression, as in `ctest --test-dir build -R unit.tuple.algo.map.exe`.

## Presets {#testing-presets}

`cmake --list-presets` lists the configure presets of `CMakePresets.json` whose generator is available on the host. The
presets cover:

- the native compilers, such as `gcc` and `clang-libc++`, and their variants, such as `gcc-sanitize` and
  `clang-compile-cost`.
- the cross-compiled targets, `wasm` and `android-arm64`.
- the CUDA and HIP compilers, which also build the [device tests](@ref testing-device).
- the [compilation benchmark](@ref testing-benchmarks), with the presets `clang-bench` and `gcc-bench26`.
- the Windows compilers, `msvc` and `clangcl`, listed under Windows alone.

Each preset is configured in a tree of its own, `build/<preset>`, for both the Debug and Release configurations. A build
preset of the same name builds `kumi-test`, or `kumi-bench` for the benchmark presets. For the other presets, a test
preset of the same name runs the Debug tests:

```bash
cmake --preset gcc-sanitize
cmake --build --preset gcc-sanitize
ctest --preset gcc-sanitize
```

For the Release tests, the configuration is given to both commands:

```bash
cmake --build --preset gcc-sanitize --config Release
ctest --preset gcc-sanitize --build-config Release
```

# CMake options {#testing-options}

The build takes these CMake options:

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

An option is passed in the configure command, as in `cmake -S . -B build-sanitize -G Ninja -DKUMI_ENABLE_SANITIZERS=ON`.

`KUMI_ENABLE_COVERAGE` requires g++ or clang, as well as [gcovr](https://gcovr.com). Building `kumi-coverage-report`
runs every test before it writes a report to `coverage/index.html` in the build tree.

`KUMI_COMPILE_COST` requires clang. Building `kumi-compile-cost-report` cleans the build tree, then compiles
`kumi-test` again before it writes a summary to `compile-cost/summary.md` in the build tree.

# Device tests {#testing-device}

`test/device` has the tests that run **KUMI** in a kernel on a GPU. They are built if `CMAKE_CUDA_COMPILER` or
`CMAKE_HIP_COMPILER` is set. These presets set one of the two:

- `nvcc` compiles with nvcc, while `nvcc-g++` and `nvcc-clang++` also select its host compiler.
- `clang-cuda` compiles CUDA with clang.
- `hipcc` and `hip-clang++` compile the same files for an AMD GPU.

The target `device.exe` builds the device tests alone:

```bash
cmake --preset nvcc
cmake --build --preset nvcc --target device.exe
ctest --preset nvcc -R '^device\.'
```

A device test fails if the machine has no GPU.

The CUDA presets compile for the architecture `75`, while the HIP presets compile for `gfx1200`. Another architecture
can be selected in the configure command, with `-DCMAKE_CUDA_ARCHITECTURES=<architecture>` or
`-DCMAKE_HIP_ARCHITECTURES=<architecture>`.

# Benchmarks {#testing-benchmarks}

`benchmarks/compilation` has the [compilation benchmark](@ref compile-time), a comparison between **KUMI** and the
standard library.

## Compile cost {#testing-benchmarks-cost}

With the `clang-bench` preset, the target `kumi-bench-compile-cost-report` measures the compile cost of each
benchmark [unit](@ref kumi_compile_time_protocol):

```bash
cmake --preset clang-bench
cmake --build --preset clang-bench --target kumi-bench-compile-cost-report
```

This target cleans the build tree, then compiles every unit again to record its CPU time and peak memory. A summary is
written to `build/clang-bench/compile-cost/summary.md`, while `kumi-bench-compile-cost.md`, in the same directory, lists
all the units.

`KUMI_BENCH_SIZES` is the list of the tuple sizes at which a unit is compiled, 8, 16, 32, and 64 by default.
`KUMI_BENCH_REPEATS` is the number of compilations at each size, 10 by default. Fewer repeats and sizes give a shorter
measurement:

```bash
cmake --preset clang-bench -DKUMI_BENCH_REPEATS=1 "-DKUMI_BENCH_SIZES=8;64"
```

## C++26 version {#testing-benchmarks-cxx26}

The `gcc-bench26` preset sets `KUMI_BENCH_CXX26`, with `g++-16` as the compiler:

```bash
cmake --preset gcc-bench26
cmake --build --preset gcc-bench26
```

With this preset, a unit's CPU time and peak memory are written to a `.time` file beside its object file.

## Time trace {#testing-benchmarks-trace}

`KUMI_TIME_TRACE` requires clang. Building `kumi-bench-time-trace` compiles the benchmark again before it prints a
[ClangBuildAnalyzer](https://github.com/aras-p/ClangBuildAnalyzer) report:

```bash
cmake --preset clang-bench -DKUMI_TIME_TRACE=ON
cmake --build --preset clang-bench --target kumi-bench-time-trace
```

# Test layout {#testing-layout}

The `test` directory has five kinds of tests:

- `test/unit`: each source file has [**TTS**](https://jfalcou.github.io/tts/) test cases, compiled to the test
  `unit.<path>.exe`.
- `test/doc`: each source file is a documentation example, compiled to the test `doc.<path>.exe`, which passes if the
  program returns 0. The file begins with its license banner, then has its program between two `//! [snippet]` lines. A
  doc comment shows the program with `@godbolt{doc/<path>.cpp,snippet}`. In a file shown in parts, each part is between
  two lines that contain its name, such as `//! [plus]` in `test/doc/functional/monoid.cpp`. `@snippet` shows one part.
- `test/failure`: each source file is a program that must not compile. It is built when its test `failure.<path>.exe`
  runs. The test passes if the compiler output contains the text of each `// build error: <text>` line in the file.
- `test/device`: each `.cu` file is compiled to the test `device.<path>.exe`. Its **TTS** test cases compare the
  result of a kernel with its expected value.
- `test/integration`: the projects `cpm-test`, `fetch-test`, and `install-test`, which the integration workflow builds
  outside `kumi-test` and CTest. They get **KUMI** through CPM, through FetchContent, or as an installed package.

A test name has a `.` in place of each `/` of the source file path: `test/unit/tuple/algo/map.cpp` is compiled to
`unit.tuple.algo.map.exe`.

`test/unit` has these folders:

- `array`, `record`, and `tuple`: the tests of one product type each, with an `algo` subfolder for the algorithm tests
  and an `api` subfolder for the other tests.
- `functional`: the callable tests.
- `infra`: the identifier, field, and trait tests.
- `std`: the `std::reference_wrapper` tests.

`test/doc` has folders of the same names for the reference examples. Its `glossary` and `introduction` folders contain
the examples of the [Glossary](@ref glossary) and of the main page.

A source file added to `test/unit`, `test/doc`, `test/failure`, or `test/device` becomes a test at the next build, since
the build collects the files of these directories again. Every test is compiled with the options of
`cmake/compiler.cmake`, such as `-Werror -Wall -Wextra -Wshadow` under g++, so a warning is an error.

A unit test source file begins with the license banner, then defines `TTS_MAIN` so that **TTS** generates its `main`
function, as in `test/unit/version.cpp`:

@include unit/version.cpp

A unit test that compares product types also includes `test/test.hpp` as `"test.hpp"`. With this header, **TTS**
reports a value of a product type as **KUMI** prints it. Without it, **TTS** reports the bytes of the value.
