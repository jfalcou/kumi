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
#include <functional>

TTS_CASE("Check kumi::fill return type")
{
  TTS_TYPE_IS((kumi::result::fill_t<0, int>), kumi::array<>);
  TTS_TYPE_IS((kumi::result::fill_t<3, double>), (kumi::array<double, 3>));
  TTS_TYPE_IS((kumi::result::fill_t<1, kumi::tuple<int, int>>), (kumi::array<kumi::tuple<int, int>, 1>));
  TTS_TYPE_IS((kumi::result::fill_t<2, std::reference_wrapper<int>>), (kumi::array<int&, 2>));
  TTS_TYPE_IS((kumi::result::fill_t<3, int, kumi::tuple<>>), (kumi::tuple<int, int, int>));
};

TTS_CASE("Check runtime kumi::fill behavior")
{
  TTS_EQUAL(kumi::fill<0>(1), kumi::array{});
  TTS_EQUAL(kumi::fill<1>(1), (kumi::array{1}));
  TTS_EQUAL(kumi::fill<2>(2.f), (kumi::array{2.f, 2.f}));
  TTS_EQUAL(kumi::fill<2>(2.f, kumi::as<kumi::tuple<>>{}), (kumi::tuple{2.f, 2.f}));
  TTS_EQUAL(kumi::fill<3>(3.), (kumi::array{3., 3., 3.}));
  TTS_EQUAL(kumi::fill<7>('7'), (kumi::array{'7', '7', '7', '7', '7', '7', '7'}));
};

TTS_CASE("Check constexpr kumi::fill behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::fill<0>(1), kumi::array{});
  TTS_CONSTEXPR_EQUAL(kumi::fill<1>(1), (kumi::array{1}));
  TTS_CONSTEXPR_EQUAL(kumi::fill<2>(2.f), (kumi::array{2.f, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::fill<3>(3.), (kumi::array{3., 3., 3.}));
  TTS_CONSTEXPR_EQUAL(kumi::fill<7>('7'), (kumi::array{'7', '7', '7', '7', '7', '7', '7'}));
};
