##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
## What the same workload costs to compile, written once with kumi and once with the standard library. Each source is
## compiled at four sizes, so the report shows a slope rather than a point. Nothing here is run.
##======================================================================================================================
## From 8 to 64: the slope is what the comparison is about, and a single point says nothing.
set(KUMI_BENCH_SIZES "" CACHE STRING "Tuple sizes the compilation benchmark is run at, empty for 8, 16, 32, and 64")
set(BENCH_SIZES ${KUMI_BENCH_SIZES})
if(NOT BENCH_SIZES)
  set(BENCH_SIZES 8 16 32 64)
endif()

## Each point is compiled more than once. CPU time moves by about a fifth between two runs of the same translation
## unit, so a single figure says nothing about the one next to it. The reading takes the median of the runs.
set(KUMI_BENCH_REPEATS 10 CACHE STRING "How many times each point of the compilation benchmark is compiled")
set(BENCH_REPEATS ${KUMI_BENCH_REPEATS})

## Four shapes of the same workload: every element of a type of its own, every element of the same type, which is the
## shape kumi has a representation for, the second shape in a power type, and the first one in a record, which the
## standard library lacks.
set(BENCH_SHAPES hetero homo array record)
set(BENCH_NO_RECORD map_index)

add_library(kumi_bench INTERFACE)
target_compile_features(kumi_bench INTERFACE cxx_std_20)
target_include_directories(kumi_bench INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

set(BENCH_SIDES kumi std)
if(KUMI_BENCH_CXX26)
  if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_VERSION VERSION_LESS 16)
    message(FATAL_ERROR "[KUMI] - KUMI_BENCH_CXX26 requires g++ 16 or later, found ${CMAKE_CXX_COMPILER_ID} "
                        "${CMAKE_CXX_COMPILER_VERSION}")
  endif()

  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  list(APPEND BENCH_SIDES std26)
  target_compile_features(kumi_bench INTERFACE cxx_std_26)
endif()

## The kumi side sees the library, the standard side must not: a header it does not include is a header it does not pay
## for, and that is the whole measurement.
add_library(kumi_bench_kumi INTERFACE)
target_link_libraries(kumi_bench_kumi INTERFACE kumi_bench)
target_include_directories(kumi_bench_kumi INTERFACE ${PROJECT_SOURCE_DIR}/include)

add_custom_target(kumi-bench COMMENT "[KUMI] - Building every compilation benchmark")

## Compile a unit through measure.py, which writes its user CPU time and peak memory next to its object.
function(kumi_bench_measure target)
  if(KUMI_BENCH_CXX26)
    set(launcher ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/measure.py)
    set_target_properties(${target} PROPERTIES CXX_COMPILER_LAUNCHER "${launcher}")
  endif()
endfunction()

file(GLOB headers CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/headers headers/*.cpp)
math(EXPR last_repeat "${BENCH_REPEATS} - 1")

## The whole benchmark is compiled once per repeat, every side in turn: a slow period of the machine then touches the
## same repeat of every point, and the median leaves it out.
foreach(repeat RANGE 0 ${last_repeat} 1)
  ## One generated source per size, so that the cost report carries a line for each: three lines of the same file share
  ## a path, and the report would sum them into one.
  foreach(side IN LISTS BENCH_SIDES)
    file(GLOB sources CONFIGURE_DEPENDS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/${side} ${side}/*.cpp)

    foreach(source IN LISTS sources)
      cmake_path(GET source STEM name)

      foreach(shape IN LISTS BENCH_SHAPES)
        if(shape STREQUAL "record" AND (side MATCHES "^std" OR name IN_LIST BENCH_NO_RECORD))
          continue()
        endif()

        set(BENCH_SHAPE_DEFINE "")
        if(side STREQUAL "kumi")
          string(APPEND BENCH_SHAPE_DEFINE "#define BENCH_KUMI\n")
        endif()
        if(shape STREQUAL "homo")
          string(APPEND BENCH_SHAPE_DEFINE "#define BENCH_HOMOGENEOUS\n")
        elseif(shape STREQUAL "array")
          string(APPEND BENCH_SHAPE_DEFINE "#define BENCH_HOMOGENEOUS\n#define BENCH_ARRAY\n")
        elseif(shape STREQUAL "record")
          string(APPEND BENCH_SHAPE_DEFINE "#define BENCH_RECORD\n")
        endif()

        foreach(size IN LISTS BENCH_SIZES)
          set(BENCH_TARGET bench.${side}.${shape}.${name}.${size}.${repeat}.exe)
          set(BENCH_GENERATED ${CMAKE_CURRENT_BINARY_DIR}/${side}/${shape}/${name}.${size}.${repeat}.cpp)

          file(WRITE ${BENCH_GENERATED}
               "#define BENCH_N ${size}\n" "#define BENCH_REPEAT ${repeat}\n" "${BENCH_SHAPE_DEFINE}"
               "#include \"${CMAKE_CURRENT_SOURCE_DIR}/${side}/${source}\"\n")

          add_executable(${BENCH_TARGET} ${BENCH_GENERATED})
          set_target_properties(${BENCH_TARGET} PROPERTIES EXCLUDE_FROM_ALL TRUE EXCLUDE_FROM_DEFAULT_BUILD TRUE
                                                           RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/benchmarks")

          if(side STREQUAL "kumi")
            target_link_libraries(${BENCH_TARGET} PRIVATE kumi_bench_kumi)
          else()
            target_link_libraries(${BENCH_TARGET} PRIVATE kumi_bench)
          endif()

          kumi_bench_measure(${BENCH_TARGET})
          add_dependencies(kumi-bench ${BENCH_TARGET})
        endforeach()
      endforeach()
    endforeach()
  endforeach()

  foreach(source IN LISTS headers)
    cmake_path(GET source STEM name)
    set(BENCH_TARGET bench.headers.${name}.${repeat}.exe)
    set(BENCH_GENERATED ${CMAKE_CURRENT_BINARY_DIR}/headers/${name}.${repeat}.cpp)

    file(WRITE ${BENCH_GENERATED} "#define BENCH_REPEAT ${repeat}\n"
                                  "#include \"${CMAKE_CURRENT_SOURCE_DIR}/headers/${source}\"\n")

    add_executable(${BENCH_TARGET} ${BENCH_GENERATED})
    set_target_properties(${BENCH_TARGET} PROPERTIES EXCLUDE_FROM_ALL TRUE EXCLUDE_FROM_DEFAULT_BUILD TRUE
                                                     RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/benchmarks")

    if(name MATCHES "^kumi")
      target_link_libraries(${BENCH_TARGET} PRIVATE kumi_bench_kumi)
    else()
      target_link_libraries(${BENCH_TARGET} PRIVATE kumi_bench)
    endif()

    kumi_bench_measure(${BENCH_TARGET})
    add_dependencies(kumi-bench ${BENCH_TARGET})
  endforeach()
endforeach()
