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

constexpr auto t1 = [](auto const& p) { return static_cast<int>(p); };
constexpr auto t2 = [](auto) { return 2.f; };
constexpr auto t3 = [](auto p) { return static_cast<double>(p); };
constexpr auto t4 = [](auto) { return '7'; };
constexpr auto t5 = []<typename I>(I) {
  if constexpr (I::value == 0) return 1;
  else return 2.;
};
constexpr auto t6 = [](auto) { return kumi::tuple{1, 2}; };

TTS_CASE("Check kumi::generate return type")
{
  TTS_TYPE_IS((kumi::result::generate_t<0, decltype(t1)>), kumi::array<>);
  TTS_TYPE_IS((kumi::result::generate_t<9, decltype(t3)>), (kumi::array<double, 9>));
  TTS_TYPE_IS((kumi::result::generate_t<2, decltype(t5)>), (kumi::tuple<int, double>));
  TTS_TYPE_IS((kumi::result::generate_t<1, decltype(t6)>), (kumi::array<kumi::tuple<int, int>, 1>));
  TTS_TYPE_IS((kumi::result::generate_t<2, decltype(t2), kumi::tuple<>>), (kumi::tuple<float, float>));
};

TTS_CASE("Check runtime kumi::generate behavior")
{
  TTS_EQUAL(kumi::generate<0>(t1), kumi::array{});
  TTS_EQUAL(kumi::generate<1>(t1), (kumi::array{0}));
  TTS_EQUAL(kumi::generate<2>(t2), (kumi::array{2.f, 2.f}));
  TTS_EQUAL(kumi::generate<2>(t2, kumi::as<kumi::tuple<>>{}), (kumi::tuple{2.f, 2.f}));
  TTS_EQUAL(kumi::generate<9>(t3), (kumi::array{0., 1., 2., 3., 4., 5., 6., 7., 8.}));
  TTS_EQUAL(kumi::generate<7>(t4), (kumi::array{'7', '7', '7', '7', '7', '7', '7'}));
};

TTS_CASE("Check constexpr kumi::generate behavior")
{
  TTS_CONSTEXPR_EQUAL(kumi::generate<0>(t1), kumi::array{});
  TTS_CONSTEXPR_EQUAL(kumi::generate<1>(t1), (kumi::array{0}));
  TTS_CONSTEXPR_EQUAL(kumi::generate<2>(t2), (kumi::array{2.f, 2.f}));
  TTS_CONSTEXPR_EQUAL(kumi::generate<9>(t3), (kumi::array{0., 1., 2., 3., 4., 5., 6., 7., 8.}));
  TTS_CONSTEXPR_EQUAL(kumi::generate<7>(t4), (kumi::array{'7', '7', '7', '7', '7', '7', '7'}));
};
