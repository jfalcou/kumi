//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/difference.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::left_difference_t behavior")
{
  TTS_TYPE_IS((kumi::result::left_difference_t<>), (kumi::tuple<>));
  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<char, int, double>>), (kumi::tuple<char, int, double>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<char, int, double>, kumi::tuple<int>>),
              (kumi::tuple<char, double>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<int, char, double>, kumi::tuple<int, char>>),
              (kumi::tuple<double>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<int, char, double>, kumi::tuple<int, char, double>>),
              (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<>, kumi::tuple<int, char>>), (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<int, char>, kumi::tuple<>>), (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<char, int, int, char, double>, kumi::tuple<int, char>>),
              (kumi::tuple<double>));

  // A type present in two different remaining sources is still discarded.
  TTS_TYPE_IS(
    (kumi::result::left_difference_t<kumi::tuple<int, char, double>, kumi::tuple<int, double>, kumi::tuple<int, char>>),
    (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<int, char, double, float>, kumi::tuple<int, double>,
                                               kumi::tuple<char>>),
              (kumi::tuple<float>));

  TTS_TYPE_IS(
    (kumi::result::left_difference_t<kumi::tuple<int, char, double, float>, kumi::tuple<int, double>, kumi::tuple<>>),
    (kumi::tuple<char, float>));

  TTS_TYPE_IS((kumi::result::left_difference_t<kumi::tuple<int, char, double, float>, kumi::tuple<>, kumi::tuple<>>),
              (kumi::tuple<int, char, double, float>));
};

TTS_CASE("Check runtime kumi::left_difference behavior")
{
  auto r = kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}};
  int a = 1;

  TTS_EQUAL(kumi::left_difference(), kumi::tuple{});
  TTS_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_EQUAL(kumi::left_difference(kumi::tuple{}, kumi::tuple<int>{}), kumi::tuple{});
  TTS_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple{}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple{2.f, 'x'}), (kumi::tuple{1, 3}));
  TTS_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x', 4.0}, kumi::tuple<int, double>{}),
            (kumi::tuple{2.f, 'x'}));
  TTS_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple<int>{}, kumi::tuple<int, double>{}),
            (kumi::tuple{2.f, 'x'}));
  TTS_EQUAL(
    kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}}, kumi::tuple<int, double>{}, kumi::tuple<char>{}),
    (kumi::tuple{2.f, short{55}}));
  TTS_EQUAL(kumi::left_difference(std::move(r), kumi::tuple<int, char>{}), (kumi::tuple{2.f, 4.0, short{55}}));

  auto t = kumi::tuple{moveonly{}, 1, &a};
  TTS_EXPECT_COMPILES(t, { kumi::left_difference(std::move(t), kumi::tuple<moveonly>{}); });
};

TTS_CASE("Check constexpr kumi::left_difference behavior")
{
  constexpr auto r = kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}};

  TTS_CONSTEXPR_EQUAL(kumi::left_difference(), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(kumi::tuple{}, kumi::tuple<int>{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple{}), (kumi::tuple{1, 2.f, 3, 'x'}));
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple{2.f, 'x'}), (kumi::tuple{1, 3}));
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x', 4.0}, kumi::tuple<int, double>{}),
                      (kumi::tuple{2.f, 'x'}));
  TTS_CONSTEXPR_EQUAL(
    kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x'}, kumi::tuple<int>{}, kumi::tuple<int, double>{}),
    (kumi::tuple{2.f, 'x'}));
  TTS_CONSTEXPR_EQUAL(
    kumi::left_difference(kumi::tuple{1, 2.f, 3, 'x', 4.0, short{55}}, kumi::tuple<int, double>{}, kumi::tuple<char>{}),
    (kumi::tuple{2.f, short{55}}));
  TTS_CONSTEXPR_EQUAL(kumi::left_difference(std::move(r), kumi::tuple<int, char>{}),
                      (kumi::tuple{2.f, 4.0, short{55}}));
};
