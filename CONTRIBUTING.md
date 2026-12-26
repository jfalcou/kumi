# Contributing to KUMI

<!-- [contributing] -->

The project takes these contributions:

- bug reports.
- documentation fixes.
- new algorithms.
- extensions of the tuple protocol.

A contribution is licensed under the [Boost Software License
1.0](https://github.com/jfalcou/kumi/blob/main/LICENSE.md), like the rest of the project.

Everyone taking part follows the [Code of
Conduct](https://github.com/jfalcou/kumi/blob/main/CODE_OF_CONDUCT.md).

## Issues

Bug reports and feature requests are filed with the [issue
templates](https://github.com/jfalcou/kumi/issues/new/choose). A bug report gives the compiler, its
version, and the types involved, or a Compiler Explorer link that reproduces the defect.

Questions, and designs to discuss before their patch is written, go to
[Discord](https://discord.com/channels/692734675726237696/916823794230886481).

## Pull requests

A pull request comes from a branch on a fork, and targets `main`. It contains:

- the change, in the style of the files it edits.
- a test that fails without the change, in the test file of the entity it changes, or in a new file
  beside that one.
- the documentation of every entity it changes, with the `kumi-doxygen` target building without a
  warning.
- an entry under Upcoming version in
  [doc/changelog.md](https://github.com/jfalcou/kumi/blob/main/doc/changelog.md), if the change
  affects a project using the library.

The CI builds a pull request on compilers and platforms its author may not have, and the description
names the ones the author tested.

A change to CMake, the CI workflows, or the presets has no unit test. Its description says what
changes for someone building the project, and whether an existing build directory keeps working.

A contributor who takes an [open issue](https://github.com/jfalcou/kumi/issues) says so on the
issue.

## Generative AI

A patch can be written with a language model. Its author has read every line of it, can explain it,
and has checked that it solves the problem of the issue rather than matching its wording. Reviewers
close a pull request its author cannot explain.

An account that opens pull requests in bulk is blocked from the repository.

## Courses and hackathons

A pull request opened for the quota of a course, a hackathon, or a seasonal event is welcome when it
solves an issue. A batch of whitespace fixes, typo fixes, or reformatted headers is closed.

The [good first issue](https://github.com/jfalcou/kumi/labels/good%20first%20issue) label lists open
issues sized for a newcomer. Asked on
[Discord](https://discord.com/channels/692734675726237696/916823794230886481), the maintainers
suggest an issue that fits the time available.

## Building and testing

```bash
cmake --preset gcc
cmake --build build/gcc --target unit.tuple.algo.cat.exe
ctest --preset gcc -R unit.tuple.algo.cat.exe
```

`ctest -R` runs the tests whose name matches its regular expression.

Each test file is a target named after its path, and CMake globs the test directories, so a new
`.cpp` needs no CMake edit. Tuples and records have test trees of their own, and a change that
applies to both is tested in both.

`cmake --list-presets` lists the configure presets, one per compiler and configuration.

A contributor builds the whole suite and the documentation before a push:

```bash
cmake --build --preset gcc
ctest --preset gcc --output-on-failure
cmake --preset gcc -DKUMI_BUILD_DOCUMENTATION=ON
cmake --build build/gcc --target kumi-doxygen
```

In a clone of the repository with `pre-commit` installed, the `kumi-setup-hooks` target sets up the
hooks that format the code at each commit:

```bash
cmake --build build/gcc --target kumi-setup-hooks
```

The CI `Meta Checks` job runs the same hooks.

## Commits and pull requests

- Everything committed is in English, Doxygen comments included.
- A commit title is one short imperative line. A change that is not obvious has a body of a few
  sentences that explains it, and an obvious change has none.
- A branch name is `issue-<n>/<short-description>` for a tracked issue, or a short explicit name.
- The commit title and the pull request title of a change that closes a tracked issue read `Fix
  #<n> - short description`.
- A pull request description is prose that explains why the change is made. It has no section
  headers and no checklist of the steps run.

<!-- [contributing] -->
