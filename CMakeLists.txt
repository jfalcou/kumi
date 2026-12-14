##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.28)
project(KUMI LANGUAGES CXX)

if(DEFINED CMAKE_CUDA_COMPILER)
  enable_language(CUDA)
endif()

if(DEFINED CMAKE_HIP_COMPILER)
  enable_language(HIP)
endif()

##======================================================================================================================
## Retrieve dependencies
##======================================================================================================================
include(${PROJECT_SOURCE_DIR}/cmake/dependencies.cmake)

##======================================================================================================================
## Project setup via copacabana
##======================================================================================================================
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake ${COPACABANA_SOURCE_DIR}/copacabana/cmake)
include(${COPACABANA_SOURCE_DIR}/copacabana/cmake/copacabana.cmake)

copa_add_option(KUMI_BUILD_TEST "Build tests using Kumi headers" ${PROJECT_IS_TOP_LEVEL} LABEL "Unit tests")
copa_add_option(KUMI_BUILD_DOCUMENTATION "Build Doxygen for Kumi" OFF LABEL "Doxygen")
copa_add_option(KUMI_ENABLE_SANITIZERS "Build tests with AddressSanitizer + UndefinedBehaviorSanitizer" OFF
                LABEL "Sanitizers")
copa_add_option(KUMI_ENABLE_COVERAGE "Build tests with code coverage instrumentation" OFF LABEL "Coverage")
copa_add_option(KUMI_COMPILE_COST "Measure what every test unit costs to compile" OFF)
copa_add_option(KUMI_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF)
copa_add_option(KUMI_BUILD_BENCHMARKS "Build the compilation benchmarks against the standard library" OFF)
copa_add_option(KUMI_TIME_TRACE "Break the compile cost of the benchmarks down by phase" OFF)
copa_add_option(KUMI_BENCH_CXX26 "Add the C++26 version of the benchmarks, measured with g++ 16" OFF)
copa_add_option(KUMI_BENCHMARK_DOCUMENTATION "Draw the last measurement of the benchmarks in the documentation" OFF)

copa_project_version(
  MAJOR 5
  MINOR 0
  PATCH 0
  REPOSITORY https://github.com/jfalcou/kumi)

##======================================================================================================================
## Summary Display
##======================================================================================================================
copa_show_options()

if(NOT KUMI_QUIET)
  set(QUIET_OPTION "")
else()
  set(QUIET_OPTION "QUIET")
endif()

##======================================================================================================================
## Pre-commit hooks setup targets
##======================================================================================================================
copa_setup_precommit_hooks(${QUIET_OPTION})

##======================================================================================================================
## Install Process setup
##======================================================================================================================
copa_setup_install(
  LIBRARY kumi
  FEATURES cxx_std_20
  DOC ${PROJECT_SOURCE_DIR}/LICENSE.md
  INCLUDE ${PROJECT_SOURCE_DIR}/include/kumi)

##======================================================================================================================
## Setup doxygen
##======================================================================================================================
if(KUMI_BUILD_DOCUMENTATION)
  copa_setup_doxygen(
    ${QUIET_OPTION}
    TARGET kumi-doxygen
    DESTINATION "${PROJECT_BINARY_DIR}/doc"
    GODBOLT_LIBRARIES kumi
    GODBOLT_COMPILER clang1600
    GODBOLT_OPTIONS "-O3 -std=c++20 -DNDEBUG"
    COLOR_HUE 293
    COLOR_SATURATION 40
    COLOR_LIGHTNESS 50)

  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  if(KUMI_BENCHMARK_DOCUMENTATION)
    add_custom_target(
      kumi-bench-documentation
      COMMAND
        ${Python3_EXECUTABLE} "${PROJECT_SOURCE_DIR}/benchmarks/compilation/plot.py"
        "https://raw.githubusercontent.com/jfalcou/kumi/ct-bench/latest.json" "${PROJECT_BINARY_DIR}/doc/bench"
        "https://raw.githubusercontent.com/jfalcou/kumi/ct-bench/cxx26/latest.json"
      COMMENT "[KUMI] - Drawing the last measurement of the compilation benchmark"
      VERBATIM)
    add_dependencies(kumi-doxygen kumi-bench-documentation)
  else()
    execute_process(COMMAND ${Python3_EXECUTABLE} "${PROJECT_SOURCE_DIR}/benchmarks/compilation/plot.py" ""
                            "${PROJECT_BINARY_DIR}/doc/bench")
  endif()
endif()

##======================================================================================================================
## Standalone generation
##======================================================================================================================
copa_setup_standalone(
  QUIET
  FILE kumi.hpp
  SOURCE include
  ROOT kumi
  TARGET kumi-standalone
  OUTPUT "${PROJECT_BINARY_DIR}")

##======================================================================================================================
## Tests setup
##======================================================================================================================
if(KUMI_BUILD_TEST)
  kumi_get_package(TTS)
  include(${PROJECT_SOURCE_DIR}/cmake/compiler.cmake)

  if(KUMI_ENABLE_SANITIZERS)
    copa_setup_sanitizers(kumi_opts ENABLE_ASAN ENABLE_UBSAN)
  endif()

  enable_testing()
  add_custom_target(kumi-unit COMMENT "[kumi] - Building the unit tests")
  add_subdirectory(test)

  # After the test targets exist, so the coverage targets can depend on them
  if(KUMI_ENABLE_COVERAGE)
    copa_setup_coverage(kumi_opts)
  endif()

  # clang only: -fproc-stat-report is its flag. After the test targets, as the measurement rebuilds them.
  if(KUMI_COMPILE_COST)
    copa_setup_compile_cost(kumi_opts)
  endif()
endif()

##======================================================================================================================
## Compilation benchmarks against the standard library
##======================================================================================================================
if(KUMI_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)

  if(KUMI_COMPILE_COST)
    copa_setup_compile_cost(kumi_bench PREFIX kumi-bench DEPENDS kumi-bench)
  endif()

  # clang only, and a megabyte of JSON per unit: meant for a handful of sizes, see KUMI_BENCH_SIZES.
  if(KUMI_TIME_TRACE)
    copa_setup_time_trace(
      kumi_bench
      PREFIX kumi-bench
      DEPENDS kumi-bench
      SCAN "${PROJECT_BINARY_DIR}/benchmarks")
  endif()
endif()
