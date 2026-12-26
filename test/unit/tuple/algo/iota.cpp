//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/generate.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check kumi::iota return type")
{
  TTS_TYPE_IS((kumi::result::iota_t<0, int>), kumi::array<>);
  TTS_TYPE_IS((kumi::result::iota_t<3, char>), (kumi::array<char, 3>));
  TTS_TYPE_IS((kumi::result::iota_t<3, char, kumi::tuple<>>), (kumi::tuple<char, char, char>));
};

TTS_CASE("Check runtime kumi::iota behavior")
{
  TTS_EQUAL(kumi::iota<0>(1), kumi::array{});
  TTS_EQUAL(kumi::iota<1>(1), (kumi::array{1}));
  TTS_EQUAL(kumi::iota<2>(2.f), (kumi::array{2.f, 3.f}));
  TTS_EQUAL(kumi::iota<2>(2.f, kumi::as<kumi::tuple<>>{}), (kumi::tuple{2.f, 3.f}));
  TTS_EQUAL(kumi::iota<3>(3.), (kumi::array{3., 4., 5.}));
  TTS_EQUAL(kumi::iota<7>('0'), (kumi::array{'0', '1', '2', '3', '4', '5', '6'}));
};

TTS_CASE("Check constexpr kumi::iota behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::iota<0>(1), kumi::array{});
  TTS_CONSTEXPR_EQUAL(kumi::iota<1>(1), (kumi::array{1}));
  TTS_CONSTEXPR_EQUAL(kumi::iota<2>(2.f), (kumi::array{2.f, 3.f}));
  TTS_CONSTEXPR_EQUAL(kumi::iota<3>(3.), (kumi::array{3., 4., 5.}));
  TTS_CONSTEXPR_EQUAL(kumi::iota<7>('0'), (kumi::array{'0', '1', '2', '3', '4', '5', '6'}));
};
