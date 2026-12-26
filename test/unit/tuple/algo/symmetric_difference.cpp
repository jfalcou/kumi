//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/symmetric_difference.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::left_symmetric_difference_t behavior")
{
  // sym_diff(t,u) = (t\u) + (u\t)
  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<int>, kumi::tuple<char, double>>),
              (kumi::tuple<int, char, double>));

  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<char, double>>),
              (kumi::tuple<int, double>));

  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<int, char>>),
              (kumi::tuple<>));

  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<>, kumi::tuple<int, char>>),
              (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<>>),
              (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_symmetric_difference_t<kumi::tuple<>, kumi::tuple<>>), (kumi::tuple<>));
};

TTS_CASE("Check runtime kumi::left_symmetric_difference behavior")
{
  // sym_diff({}, {}) = {}
  TTS_EQUAL(kumi::left_symmetric_difference(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  // sym_diff({1,2.f}, {}) = {1,2.f} (all of t)
  TTS_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  // sym_diff({}, {1,2.f}) = {1,2.f} (all of u)
  TTS_EQUAL(kumi::left_symmetric_difference(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  // sym_diff({1, 'x'}, {1, 2.f, 'x', 4.0})
  // t\u = {} (int, char both in u)
  // u\t = {2.f, 4.0} (int, char in t)
  TTS_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}),
            (kumi::tuple{2.f, 4.0}));
  // sym_diff({1, 2.f, 3}, {'x', short, 3.0})
  // t\u = {1, 2.f, 3} (int, float not in u)
  // u\t = {'x', short, 3.0} (char, short, double not in t)
  TTS_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
            (kumi::tuple{1, 2.f, 3, 'x', short{}, 3.0}));
};

TTS_CASE("Check constexpr kumi::left_symmetric_difference behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}),
                      (kumi::tuple{2.f, 4.0}));
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
                      (kumi::tuple{1, 2.f, 3, 'x', short{}, 3.0}));
  // sym_diff({1,2.f,3}, {1,2.f,3}) = {} (all match)
  constexpr auto empty_tuple = kumi::tuple<>{};
  TTS_CONSTEXPR_EQUAL(kumi::left_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{1, 2.f, 3}), empty_tuple);
};
