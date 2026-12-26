//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/union.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::left_union_t behavior")
{
  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<int>, kumi::tuple<char, double>>),
              (kumi::tuple<int, char, double>));

  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<int, char>, kumi::tuple<char, double>>),
              (kumi::tuple<int, char, double>));

  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<int, char>, kumi::tuple<int, char>>), (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<>, kumi::tuple<int, char>>), (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<int, char>, kumi::tuple<>>), (kumi::tuple<int, char>));

  TTS_TYPE_IS((kumi::result::left_union_t<kumi::tuple<>, kumi::tuple<>>), (kumi::tuple<>));
};

TTS_CASE("Check runtime kumi::left_union behavior")
{
  TTS_EQUAL(kumi::left_union(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_EQUAL(kumi::left_union(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  TTS_EQUAL(kumi::left_union(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  TTS_EQUAL(kumi::left_union(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}), (kumi::tuple{1, 'x', 2.f, 4.0}));
  TTS_EQUAL(kumi::left_union(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
            (kumi::tuple{1, 2.f, 3, 'x', short{}, 3.0}));
};

TTS_CASE("Check constexpr kumi::left_union behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{}, kumi::tuple{}), kumi::tuple{});
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{1, 2.f}, kumi::tuple{}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{}, kumi::tuple{1, 2.f}), (kumi::tuple{1, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0}),
                      (kumi::tuple{1, 'x', 2.f, 4.0}));
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{1, 2.f, 3}, kumi::tuple{'x', short{}, 3.0}),
                      (kumi::tuple{1, 2.f, 3, 'x', short{}, 3.0}));
  TTS_CONSTEXPR_EQUAL(kumi::left_union(kumi::tuple{1, 2.f, 3}, kumi::tuple{1, 2.f, 3}), (kumi::tuple{1, 2.f, 3}));
};
