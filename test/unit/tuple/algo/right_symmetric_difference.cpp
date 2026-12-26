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

TTS_CASE("Check result::right_symmetric_difference_t behavior")
{
  // right_sym_diff(t,u) = (u\t) + (t\u)
  // t={int}, u={char,double} → all types in exactly one → {char,double,int}
  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<int>, kumi::tuple<char, double>>),
              (kumi::tuple<char, double, int>));

  // t={int,char}, u={char,double} → char in both → t\u={int}, u\t={double}
  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<char, double>>),
              (kumi::tuple<double, int>));

  // t={int,char}, u={int,char} → all in both → empty
  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<int, char>>),
              (kumi::tuple<>));

  // t empty → u\t={int,char}, t\u={} → {int,char}
  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<>, kumi::tuple<int, char>>),
              (kumi::tuple<int, char>));

  // u empty → u\t={}, t\u={int,char} → {int,char}
  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<int, char>, kumi::tuple<>>),
              (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::right_symmetric_difference_t<kumi::tuple<>, kumi::tuple<>>), (kumi::tuple<>));
};

TTS_CASE("Check runtime kumi::right_symmetric_difference behavior")
{
  // rSD = (u\t) + (t\u)
  TTS_EQUAL(kumi::right_symmetric_difference(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  TTS_EQUAL(kumi::right_symmetric_difference(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  // t={1, 'x'}, u={1, 2.f, 'x', 4.0}
  // u\t = {2.f, 4.0} (1,x in t), t\u = {} (1,x in u)
  TTS_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}),
            (kumi::tuple{2.f, 4.0}));
  // t={1, 2.f, 3}, u={'x', short, 3.0}
  // u\t = {'x', short, 3.0} (all unique to u), t\u = {1, 2.f, 3} (all unique to t)
  TTS_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
            (kumi::tuple{'x', short{}, 3.0, 1, 2.f, 3}));
};

TTS_CASE("Check constexpr kumi::right_symmetric_difference behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}),
                      (kumi::tuple{2.f, 4.0}));
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
                      (kumi::tuple{'x', short{}, 3.0, 1, 2.f, 3}));
  // rSD({1,2.f,3}, {1,2.f,3}) = {} (all match)
  constexpr auto empty_tuple = kumi::tuple<>{};
  TTS_CONSTEXPR_EQUAL(kumi::right_symmetric_difference(kumi::tuple{1, 2.f, 3}, kumi::tuple{1, 2.f, 3}), empty_tuple);
};
