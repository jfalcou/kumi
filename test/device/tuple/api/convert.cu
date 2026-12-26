//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <tts/tts.hpp>
#include "device.hpp"

/*
 *
 *  There is an open issue in EDG regarding the handling of explicit(bool).
 *  This test is to be activated once [EDG PR 222](https://github.com/edgcpp/compiler/pull/222) is closed.
 *  As it is not blocking ignoring the test at this point isn't an issue.
 * */

namespace
{
  struct Int
  {
    int value = 0;

    Int() = default;

    __host__ __device__ Int(int v) : value(v) {}
  };

  // Issue #192: a member whose constructor is explicit.
  struct ExpInt
  {
    int value = 0;

    ExpInt() = default;

    __host__ __device__ explicit ExpInt(int v) : value(v) {}
  };

  __global__ void convert(kumi::tuple<int, int>* out)
  {
    auto in = kumi::tuple{1, 2};
    auto to = static_cast<kumi::tuple<Int, Int>>(in);

    *out = {kumi::get<0>(to).value, kumi::get<1>(to).value};
  }

// nvcc 13.2.51 rejects these conversions, in host code as much as in a kernel; clang and g++ accept them.
#if !defined(__NVCC__)
  __global__ void convert_explicit(kumi::tuple<int, int>* out)
  {
    auto in = kumi::tuple{1, 2};
    auto to = static_cast<kumi::tuple<ExpInt, ExpInt>>(in);

    *out = {kumi::get<0>(to).value, kumi::get<1>(to).value};
  }
#endif
}

TTS_CASE("Check tuple to constructible type device conversion")
{
  kumi::tuple<int, int> out;

  TTS_EXPECT(run_on_device(convert, out));
  TTS_EQUAL(out, (kumi::tuple{1, 2}));
};

#if !defined(__NVCC__)
TTS_CASE("Check tuple to explicitly constructible type device conversion")
{
  kumi::tuple<int, int> out;

  TTS_EXPECT(run_on_device(convert_explicit, out));
  TTS_EQUAL(out, (kumi::tuple{1, 2}));
};
#endif
