Change Log {#kumi_changelog}
==========

# Upcoming version

### Breaking Changes
* Return a [`kumi::array`](@ref kumi::array) in place of a `kumi::tuple` from `generate`, `fill`, `iota`, and the
  algorithms on power types when the components of the result share one type
  ([#321](https://github.com/jfalcou/kumi/pull/321)).
* Return copies of an lvalue record's values from [`kumi::flatten`](@ref kumi::flatten), and from
  [`kumi::flatten_all`](@ref kumi::flatten_all) called without a function. The values must have a copy constructor.
  Pass [`kumi::to_ref(r)`](@ref kumi::to_ref) to either function in place of a record `r` to obtain references to the
  values of `r` ([#421](https://github.com/jfalcou/kumi/pull/421)).

### New Features
* Select the product type built by `generate`, `fill`, and `iota` with a [`kumi::as`](@ref kumi::as) argument, and
  build the result of an algorithm with `kumi::array` or `kumi::tuple` when the builder of its input does not accept
  its components ([#321](https://github.com/jfalcou/kumi/pull/321)).
* **Callables**:
    * Introducing [`minus`](@ref kumi::function::minus_t), [`divides`](@ref kumi::function::divides_t),
      [`modulus`](@ref kumi::function::modulus_t), [`shift_left`](@ref kumi::function::shift_left_t),
      [`shift_right`](@ref kumi::function::shift_right_t), [`negate`](@ref kumi::function::negate_t),
      [`unary_plus`](@ref kumi::function::unary_plus_t), [`logical_not`](@ref kumi::function::logical_not_t) and
      [`bit_not`](@ref kumi::function::bit_not_t) functors, and the
      [`logical_and`](@ref kumi::function::logical_and_t) and [`logical_or`](@ref kumi::function::logical_or_t) monoids.
* **Element-wise operators**:
    * Introducing the opt-in `kumi::elementwise` namespace providing `+`, `-`, `*`, `/`, `%`, `<<`, `>>`, `&`, `|`,
      `^`, `&&` and `||` binary operators, the `+`, `-`, `~` and `!` unary ones, and the compound assignment forms of
      `+ - * / % << >> & | ^`. Each operator applies the underlying C++ operation element-wise: the binary forms on
      every pair of elements of two product types, the unary ones to every element of a single one, and the compound
      assignment forms in place, returning a reference to the first operand.
* Extend [`kumi::has_static_size_v`](@ref kumi_has_static_size_v) and
  [`kumi::container_size_v`](@ref kumi_container_size_v) to the containers with a `std::tuple_size` specialization
  ([#409](https://github.com/jfalcou/kumi/pull/409)).
* Add the CMake option `KUMI_EXTERNAL_DEPENDENCIES` to take copacabana from `COPACABANA_SOURCE_DIR`, and TTS from
  `find_package` when the tests are built, instead of downloading them through CPM
  ([#283](https://github.com/jfalcou/kumi/pull/283)).

### Fixes
* Return a product type containing a `kumi::tuple` value, in place of the value itself, from `generate<1>`, `fill<1>`,
  and the scans of a product type of one element ([#321](https://github.com/jfalcou/kumi/pull/321)).
* Return `false` from `kumi::any_of` and `true` from `kumi::none_of` with a predicate on an empty product type
  ([#326](https://github.com/jfalcou/kumi/pull/326)).
* Records with the same field names in a different order are now considered equivalent, and records with
  different field names no longer are (#204).
* Lay out the distinct empty types of a [`kumi::tuple`](@ref kumi::tuple) of up to 10 elements and the elements of
  a [`kumi::array`](@ref kumi::array) under the Microsoft ABI as g++ and clang do, where a tuple of three distinct
  empty types took two bytes and an array of three empty elements ended before its last one
  ([#329](https://github.com/jfalcou/kumi/pull/329)).
* Compile [`kumi::cartesian_product`](@ref kumi::cartesian_product) of an empty product type without a warning on
  unused parameters ([#346](https://github.com/jfalcou/kumi/pull/346)).
* Compile the [inclusive and exclusive scans](@ref kumi::inclusive_scan_left) of a product type of more than 90
  elements, and of elements without a copy constructor ([#350](https://github.com/jfalcou/kumi/pull/350)).
* Compile [`kumi::bind_front`](@ref kumi::bind_front) and [`kumi::bind_back`](@ref kumi::bind_back) with an empty
  binding that shares the callable or the arguments of the new one
  ([#351](https://github.com/jfalcou/kumi/pull/351)).
* Compile [`kumi::fold_left`](@ref kumi::fold_left) and [`kumi::fold_right`](@ref kumi::fold_right) of elements
  without a copy constructor when the call gives an initial value
  ([#352](https://github.com/jfalcou/kumi/pull/352)).
* Disable the unit tests by default when **KUMI** is built from another project
  ([#365](https://github.com/jfalcou/kumi/pull/365)).
* Fail the compilation of [`kumi::split`](@ref kumi::split) at an index greater than the size of the product type,
  and of a [`kumi::record`](@ref kumi::record) with an element that is not a field, with the static assertion that
  names the error under clang ([#407](https://github.com/jfalcou/kumi/issues/407)).
* Keep a record nested in a tuple or an array, and a tuple or an array nested in a record, as one element in the
  result of [`kumi::flatten`](@ref kumi::flatten) and [`kumi::flatten_all`](@ref kumi::flatten_all)
  ([#421](https://github.com/jfalcou/kumi/pull/421)).

### Compile Time
* Move `swap` of [`kumi::tuple`](@ref kumi::tuple), [`kumi::record`](@ref kumi::record), and
  [`kumi::array`](@ref kumi::array) from a hidden friend to a function template at namespace scope
  ([#320](https://github.com/jfalcou/kumi/pull/320)).
* Reduce the compile time and the compile memory of the
  [inclusive and exclusive scans](@ref kumi::inclusive_scan_left)
  ([#350](https://github.com/jfalcou/kumi/pull/350)).
* Reduce the compile time and the compile memory of [`kumi::fold_left`](@ref kumi::fold_left) and
  [`kumi::fold_right`](@ref kumi::fold_right) on elements of distinct types
  ([#352](https://github.com/jfalcou/kumi/pull/352)).
* Reduce the GCC and MSVC compile time and compile memory of an algorithm that calls a large callable
  ([#410](https://github.com/jfalcou/kumi/pull/410)).

### Documentation
* Compare the compile time of **KUMI** with the standard library on the inclusion of the headers and on 25 operations
  over tuples and power types, and the compile time of records with tuples, measured on each push to `main`, in a
  [compile-time page](@ref kumi_compile_time) and in the reference entries of the algorithms
  ([#327](https://github.com/jfalcou/kumi/pull/327)).
* Correct the algorithm, trait, and product type reference entries, and define an algorithm's result kind on the
  [product types](@ref kumi_product) page ([#338](https://github.com/jfalcou/kumi/issues/338)).

# Version 5.0 - Gorgeous Garnet

**KUMI** now runs inside CUDA kernels and compiles faster. Algorithms became callable objects, which breaks
unqualified calls, hence the major version bump.

### Breaking Changes
* Every algorithm is a callable object and requires full namespace qualification (#210):
    * an unqualified call that relied on ADL, `apply(f, t)` on a `kumi::tuple`, no longer compiles;
    * an algorithm can no longer be passed as a function template nor have its address taken;
    * calls with explicit template arguments keep their form, `kumi::reorder<1, 0>(t)`.

### New Features
* **Algorithms**:
    * Introducing [`remove`](@ref kumi::remove) and [`compress`](@ref kumi::compress) (#213, #214).
    * [`extract`](@ref kumi::extract) and [`remove`](@ref kumi::remove) accept a step (#215).
    * Predicates may return non-bool types (#235).
* **Strings**:
    * `string_view` utilities on [`kumi::str`](@ref kumi::str), which compiles without conversion warnings (#211, #216).
* **CUDA**:
    * nvcc support (#193).
    * **KUMI** is tested inside CUDA kernels on every nvidia toolchain (#246, #252).
* **Compile Time**:
    * Internal lambdas removed, internal calls fully qualified, and the memory footprint of algorithm
      instantiation reduced (#205, #208, #220, #223).

### Fixes
* Generating a 0-sized tuple no longer issues warnings (#200).
* Better concept for equivalence (#204).
* `bind` with const lvalues no longer inherits from qualified leaves (#217).
* Spurious markers removed and tests fixed (#248).

### Doc and CI Infra
* **Documentation**:
    * Missing attributes and documentation (#199, #203, #209, #241).
    * Doxygen-awesome integration and stable page URLs (#221, #222, #251).
    * Doxygen groups renamed to avoid collisions with external projects (#238).
* **CI & Infrastructure**:
    * Standalone generation in CI (#218, #219).
    * Coverage, sanitizers, and the copacabana shared workflows, up to v8 (#224, #226, #230, #231, #240, #242, #244, #250).
    * Compile cost measurement, and a nightly run of the whole matrix (#245, #247, #251).
    * pre-commit, Dependabot, vendored CPM and clang-format housekeeping (#225, #227, #228, #229, #232, #233, #234, #236, #243, #249).

# Version 4.0 - Flawless Fluorite

### New Features
* **Named Fields & Records**:
    * Introducing named fields and record support (#110, #112).
    * Introducing record protocol and record support in algorithms (#132, #144).
    * Support for types as identifiers and `get` via label (#168, #186).
* **New Algorithms**:
    * Introducing [`generate`](@ref kumi::generate) and [`fill`](@ref kumi::fill) (#107).
    * Introducing [`windows`](@ref kumi::windows) and [`chunks`](@ref kumi::chunks) (#123).
    * Introducing [`filter`](@ref kumi::filter)   and [`filter_not`](@ref kumi::filter_not) (#124).
    * Introducing [`reindex`](@ref kumi::reindex) algorithm (#130).
    * Introducing [`unique`](@ref kumi::unique) and [`all_unique`](@ref kumi::all_unique) algorithms (#139).
    * Introducing [`reduce`](@ref kumi::reduce) and [inclusive and exclusive scans](@ref kumi::inclusive_scan_left) (#137).
    * Introducing [rotate algorithms](@ref kumi::rotate_left)  (#154).
    * Add projection maps support (#182).
    * Implement `map_traits` (#104).
* **Core Logic & Performance**:
    * Introducing `builder` for tuple construction (#111).
    * Introducing [`empty_product_type`](@ref kumi::concepts::empty_product_type) concept (#143).
    * Make `std::array` and static `std::span` behave as product types (#140).
    * Introduce `as_streamable` extension point (#145).
    * Implicit conversion operator on tuples (#152).
    * Removed `.cast()` and callable behavior (#135).
    * Introduce static container adaptation (#158).
    * Move from opt-in to detection for product type semantic (#160).
    * Empty Base Optimization (EBO) support (#163, #167).

### Fixes
* **Compiler & Compatibility**:
    * Reimplement `cartesian_product` for latest MSVC compatibility (#97).
    * Fix shadow warnings (#108).
    * Fix qualification consideration in concepts (#136).
    * Missing `typename` for C++20 (#128).
    * Fix for TTS v3 (#129).
    * Remove spurious semicolons triggering errors on older GCC versions (#188).
* **Logic & Bug Fixes**:
    * Make `std::is_empty` work as expected on tuples and records (#138).
    * Fix IO of field capture of empty type (#165).
    * Improve diagnostic of invalid `get` (#150).
    * Use `static_assert` instead of `requires` for logic errors (#184).
    * Clarify error messages for invalid records (#166).
* **Refinement**:
    * Make `operator<` better (#98).
    * Add `KUMI_ABI` markers to enhance codegen and CUDA `__host__` `__device__` support (#119, #121).
    * Make tuple algorithms accept forwarding references (#127).
    * Move towards `invoke` instead of raw callable application (#161).
    * Simplification of `field_capture` unwrapping (#141).
    * Move concepts to their own namespace (#170).
    * Test missing record algorithms + doc (#178).

### Doc and CI Infra
* **Documentation**:
    * Fixup `FetchContent` docs (#91).
    * Rearrange tree links in documentation (#117).
    * Refurbish documentation and fix rendering/links (#185, #197).
    * Fix README code block and badge appearance (#187, #194).

* **CI & Infrastructure**:
    * Move **KUMI** standalone file to its own branch (#114, #120).
    * Add explicit standalone tests and proper standalone file (#116, #176,#174).
    * Move to CI v10 and update to latest CI infra (#105, #196).
    * Migration to `precommit` (#157).


# Version 3.1 - Exquisite Epidote

## What's Changed

### Infrastructure Changes
  - Migrate CMake infrastructure to [copacabana](https://github.com/jfalcou/copacabana)
  - Integration tests are now run on merge to main.
  - Improved warnings setup in Unit Tests
  - CI now tests for:
    - Android
    - ICPX
    - Mac OS X 14
    - Visual Studio cl.exe
    - Visual Studio clang-cl.exe
    - WASM
  - Documentation is now automatically built on merge to stop polluting PRs.
  - People can use https://jfalcou.github.io/kumi/kumi.tag as a Doxygen Tag File in their own documentation.

### New Features
  - Optimize certain data layout and type computation to reduce symbol length.
  - Add KUMI_TRIVIAL macro to ensure inlining of key functionalities.
  - Add support for homogeneous tuple detection.
  - Implement copy-efficient partition.
  - Implement apply_traits that computes the result of a traits being applied to all elements of a product type.
  - Add support for `std::invoke`-like calls in `apply`, contributed  by **jehelset**.
  - Add `std::array` as a product type, contributed  by **jehelset**.
  - Allow for automatic std adaptation to be disengaged via macro.

### Bug Fixes
  - Fix #55 - Shortcut to pure fold expression whenever possible in reduction.
  - Fix #64 - Adapt kumi::tuple to std::common_reference.
  - Fix #69 - Better apply and for_each SFINAE compliance.
  - Fix #70 - Sign issue with iota.
  - Fix #71 - Support for eductions without init values.
  - Fix #77 - Adjust type computation of cat, contributed by **jehelset**.
  - Fix as_tuple to work with non-product type value type.
  - Fix predicates to work with non-product type.
  - Fix sign issue with count.
  - Fix SFINAE compliance of comparisons operator when used on tuples with non-comparables elements.
  - Fix the definition of the non-empty product type concept.
  - Fix unqualified make_tuple calls that ADL clashed with std::make_tuple.
  - Remove useless != and fix size related checks on comparisons operators.

**Full Changelog**: https://github.com/jfalcou/kumi/compare/v3.0...v3.1

# Version 3.0 - Delicious Datolite

This Release is an API break release.

## What's Changed

### API and Infrastructure Changes
 - kumi::extract and kumi::split are now free functions (See #40)
 - **KUMI** implementation is now done in split file that get aggregated (See #34)
 - Massive documentation revamping (See #27, #28)
 - Added proper integration tests (See #35)

### New Features
 - Implemented kumi::iota and generate (See #23)
 - Implemented kumi::cartesian_product (See #26)
 - Implemented predicate based operations on tuple (See #25)
 - Implemented kumi::inner_product  (See #36)
 - Implemented kumi::back and kumi::front (See #37)
 - Implemented kumi::reverse (See #39)

### Bug Fixes
 - Fix #18 - Bad interaction with tuple of references (See #19)
 - Improve kumi::flatten implementation (See #20)

## New Contributors
 - **jehelset** made their first contribution in https://github.com/jfalcou/kumi/pull/28

**Full Changelog**: https://github.com/jfalcou/kumi/compare/v2.1...v3.0

# Version 2.1 - Charming Chrysoprase

## What's Changed

### Bug Fixes
 - Improve `kumi::cat` implementation to perform `O(N)` copies.
 - Use include guards to prevent issue when different project use **KUMI** concurrently.

### New Features
 - Added the `kumi::sized_product_type_or_more` concept
 - Implements `kumi::to_ref` to construct a tuple of references form a reference to a tuple.

**Full Changelog**: https://github.com/jfalcou/kumi/compare/v2.0...v2.1

# Version 2.0 - Bedazzling Beryl

## What's Changed

### Infrastructure
* #6 - Moved kumi.hpp to tuple/kumi.hpp

This is a slightly API breaking change but as the library gains traction, I hanged the file to a
less surprising name.

### Bug Fixes
* #12 - Make == and != SFINAE friendly

### New Features
* #4 - Add map_index
* #5 - Implements pop/push-front/back
* Implement as_flat_ptr to work with tuple as a list of member's pointers
* #7 - `kumi::tuple` supports min and max

**Full Changelog**: https://github.com/jfalcou/kumi/compare/v1.0...v2.0

# Version 1.0 - Amazing Amethyst

## First autonomous public release.

**KUMI** (組) is now independent of the OFW repository.
