//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/intersection.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::right_intersection_t behavior")
{
  TTS_TYPE_IS((kumi::result::right_intersection_t<>), (kumi::tuple<>));
  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int, char, double>>), (kumi::tuple<int, char, double>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int>, kumi::tuple<char, int, double>>),
              (kumi::tuple<int>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int, char>, kumi::tuple<int, char, double>>),
              (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int, char, double>, kumi::tuple<int, char, double>>),
              (kumi::tuple<int, char, double>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int>, kumi::tuple<>>), (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<>, kumi::tuple<int, char>>), (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::right_intersection_t<kumi::tuple<int, char>, kumi::tuple<char, int, int, char, double>>),
              (kumi::tuple<char, int, int, char>));
};

TTS_CASE("Check runtime kumi::right_intersection behavior")
{
  auto r = kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}};
  int a = 1;

  TTS_EQUAL(kumi::right_intersection(), kumi::tuple{});
  TTS_EQUAL(kumi::right_intersection(kumi::tuple{1, 2.f, 3, 'x'}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_EQUAL(kumi::right_intersection(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_EQUAL(kumi::right_intersection(kumi::tuple<int>{}, kumi::tuple{}), kumi::tuple{});
  TTS_EQUAL(kumi::right_intersection(kumi::tuple{2.f, 'x'}, kumi::tuple{1, 2.f, 3, 'x'}), (kumi::tuple{2.f, 'x'}));
  TTS_EQUAL(kumi::right_intersection(kumi::tuple<int, double>{}, kumi::tuple{1, 2.f, 3, 'x', 4.0}),
            (kumi::tuple{1, 3, 4.0}));
  TTS_EQUAL(kumi::right_intersection(kumi::tuple{int{}, char{}}, kumi::tuple{1, 2.f, 3, 'x'}),
            (kumi::tuple{1, 3, 'x'}));
  TTS_EQUAL(kumi::right_intersection(kumi::tuple{int{}, short{}}, std::move(r)), (kumi::tuple{1, 3, short{55}}));

  auto t = kumi::tuple{moveonly{}, 1, &a};
  TTS_EXPECT_COMPILES(t, { kumi::right_intersection(kumi::tuple<moveonly>{}, std::move(t)); });
};

TTS_CASE("Check constexpr kumi::right_intersection behavior")
{
  constexpr auto r = kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}};

  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple{1, 2.f, 3, 'x'}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple<int>{}, kumi::tuple{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple{2.f, 'x'}, kumi::tuple{1, 2.f, 3, 'x'}),
                      (kumi::tuple{2.f, 'x'}));
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple<int, double>{}, kumi::tuple{1, 2.f, 3, 'x', 4.0}),
                      (kumi::tuple{1, 3, 4.0}));
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple{int{}, char{}}, kumi::tuple{1, 2.f, 3, 'x'}),
                      (kumi::tuple{1, 3, 'x'}));
  TTS_CONSTEXPR_EQUAL(kumi::right_intersection(kumi::tuple{int{}, short{}}, std::move(r)),
                      (kumi::tuple{1, 3, short{55}}));
};
