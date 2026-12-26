//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/extract.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::extract<T, I...> behavior on tuples")
{
  using T = kumi::tuple<int, float, double, char>;
  TTS_TYPE_IS((kumi::result::extract_t<T, 0>), T);
  TTS_TYPE_IS((kumi::result::extract_t<T, 1>), (kumi::tuple<float, double, char>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 1, 3>), (kumi::tuple<float, double>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 0, 4>), T);
  TTS_TYPE_IS((kumi::result::extract_t<T, 0, 4, 2>), (kumi::tuple<int, double>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 1, 4, 2>), (kumi::tuple<float, char>));

  using R = kumi::tuple<int&, float, double const&, char>;
  TTS_TYPE_IS((kumi::result::extract_t<R, 0, 4, 2>), (kumi::tuple<int&, double const&>));
};

TTS_CASE("Check tuple::extract behavior")
{
  using namespace kumi::literals;

  kumi::tuple t = {'1', 2., 3.f, 4};

  TTS_EQUAL((kumi::extract(t, 0_c)), (kumi::tuple{'1', 2., 3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 4_c)), (kumi::tuple{'1', 2., 3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::tuple{'1', 2., 3.f}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::tuple{'1', 2.}));
  TTS_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::tuple{'1'});
  TTS_EQUAL((kumi::extract(t, 0_c, 0_c)), kumi::tuple{});
  TTS_EQUAL((kumi::extract(t, 1_c)), (kumi::tuple{2., 3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::tuple{2., 3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::tuple{2., 3.f}));
  TTS_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::tuple{2.});
  TTS_EQUAL((kumi::extract(t, 1_c, 1_c)), kumi::tuple{});
  TTS_EQUAL((kumi::extract(t, 2_c)), (kumi::tuple{3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 4_c)), (kumi::tuple{3.f, 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::tuple{3.f}));
  TTS_EQUAL((kumi::extract(t, 2_c, 2_c)), kumi::tuple{});
  TTS_EQUAL((kumi::extract(t, 3_c)), kumi::tuple{4});
  TTS_EQUAL((kumi::extract(t, 3_c, 4_c)), kumi::tuple{4});
  TTS_EQUAL((kumi::extract(t, 3_c, 3_c)), kumi::tuple{});
  TTS_EQUAL((kumi::extract(t, 4_c)), kumi::tuple{});
  TTS_EQUAL((kumi::extract(t, 4_c, 4_c)), kumi::tuple{});

  TTS_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::tuple{'1', 3.f}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c, 3_c)), (kumi::tuple{'1'}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::tuple{'1', 2.}));

  TTS_EQUAL((kumi::extract(std::move(t), 0_c)), (kumi::tuple{'1', 2., 3.f, 4}));

  kumi::tuple t2 = {moveonly{}, 3., 'f'};
  TTS_EXPECT_COMPILES(t2, { kumi::extract(std::move(t2), 0_c); });
};

TTS_CASE("Check tuple::extract constexpr behavior")
{
  using namespace kumi::literals;

  constexpr kumi::tuple t = {'1', 2., 3.f, 4};

  TTS_CONSTEXPR_EQUAL(kumi::extract(t, 0_c), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 4_c)), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::tuple{'1', 2., 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::tuple{'1', 2.}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::tuple{'1'});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 0_c)), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c)), (kumi::tuple{2., 3.f, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::tuple{2., 3.f, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::tuple{2., 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::tuple{2.});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 1_c)), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c)), (kumi::tuple{3.f, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 4_c)), (kumi::tuple{3.f, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::tuple{3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 2_c)), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c)), kumi::tuple{4});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c, 4_c)), kumi::tuple{4});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c, 3_c)), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 4_c)), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 4_c, 4_c)), kumi::tuple{});

  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::tuple{'1', 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 3_c, 3_c)), (kumi::tuple{'1'}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::tuple{'1', 2.}));
};
