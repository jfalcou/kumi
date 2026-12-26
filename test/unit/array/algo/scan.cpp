//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/array.hpp>
#include <kumi/algorithm/generate.hpp>
#include <kumi/algorithm/reverse.hpp>
#include <kumi/algorithm/scan.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check kumi::inclusive_scan_right behavior")
{
  auto t = kumi::array{1, 2, 3, 4};

  auto empty = kumi::inclusive_scan_right([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_EQUAL(empty, kumi::array{});

  auto sum = kumi::inclusive_scan_right([](auto m, auto acc) { return m + acc; }, t, 0);
  TTS_EQUAL(sum, (kumi::array{10, 9, 7, 4}));
};

TTS_CASE("Check array::inclusive_scan_right constexpr behavior")
{
  constexpr auto t = kumi::array{1, 2, 3, 4};

  constexpr auto empty = kumi::inclusive_scan_right([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::array{});

  constexpr auto sum = kumi::inclusive_scan_right([](auto m, auto acc) { return m + acc; }, t, 0);
  TTS_CONSTEXPR_EQUAL(sum, (kumi::array{10, 9, 7, 4}));
};

TTS_CASE("Check kumi::exclusive_scan_right behavior")
{
  auto t = kumi::array{1, 2, 3, 4};

  auto empty = kumi::exclusive_scan_right([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_EQUAL(empty, kumi::array{});

  auto sum = kumi::exclusive_scan_right([](auto m, auto acc) { return m + acc; }, t, 0);
  TTS_EQUAL(sum, (kumi::array{9, 7, 4, 0}));
};

TTS_CASE("Check array::exclusive_scan_right constexpr behavior")
{
  constexpr auto t = kumi::array{1, 2, 3, 4};

  constexpr auto empty = kumi::exclusive_scan_right([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::array{});

  constexpr auto sum = kumi::exclusive_scan_right([](auto m, auto acc) { return m + acc; }, t, 0);
  TTS_CONSTEXPR_EQUAL(sum, (kumi::array{9, 7, 4, 0}));
};

TTS_CASE("Check kumi::inclusive_scan_left behavior")
{
  auto t = kumi::array{1, 2, 3, 4};

  auto empty = kumi::inclusive_scan_left([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_EQUAL(empty, kumi::array{});

  auto sum = kumi::inclusive_scan_left([](auto acc, auto m) { return acc + m; }, t, 0);
  TTS_EQUAL(sum, (kumi::array{1, 3, 6, 10}));
};

TTS_CASE("Check array::inclusive_scan_left constexpr behavior")
{
  constexpr auto t = kumi::array{1, 2, 3, 4};

  constexpr auto empty = kumi::inclusive_scan_left([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::array{});

  constexpr auto sum = kumi::inclusive_scan_left([](auto acc, auto m) { return acc + m; }, t, 0);
  TTS_CONSTEXPR_EQUAL(sum, (kumi::array{1, 3, 6, 10}));
};

TTS_CASE("Check kumi::exclusive_scan_left behavior")
{
  auto t = kumi::array{1, 2, 3, 4};

  auto empty = kumi::exclusive_scan_left([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_EQUAL(empty, kumi::array{});

  auto sum = kumi::exclusive_scan_left([](auto acc, auto m) { return acc + m; }, t, 0);
  TTS_EQUAL(sum, (kumi::array{0, 1, 3, 6}));
};

TTS_CASE("Check array::exclusive_scan_left constexpr behavior")
{
  constexpr auto t = kumi::array{1, 2, 3, 4};

  constexpr auto empty = kumi::exclusive_scan_left([](auto acc, auto) { return acc; }, kumi::array<int, 0>{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::array{});

  constexpr auto sum = kumi::exclusive_scan_left([](auto acc, auto m) { return acc + m; }, t, 0);
  TTS_CONSTEXPR_EQUAL(sum, (kumi::array{0, 1, 3, 6}));
};

TTS_CASE("Check scans of 128 elements")
{
  auto add = [](int a, int b) { return a + b; };
  auto ones = kumi::fill<128>(1);

  TTS_EQUAL(kumi::inclusive_scan_left(add, ones, 0), kumi::iota<128>(1));
  TTS_EQUAL(kumi::exclusive_scan_left(add, ones, 0), kumi::iota<128>(0));
  TTS_EQUAL(kumi::inclusive_scan_right(add, ones, 0), kumi::reverse(kumi::iota<128>(1)));
  TTS_EQUAL(kumi::exclusive_scan_right(add, ones, 0), kumi::reverse(kumi::iota<128>(0)));
};

TTS_CASE("Check scans with kumi::function::bit_and on integers")
{
  constexpr auto t = kumi::array{6, 3, 7};

  TTS_CONSTEXPR_EQUAL(kumi::inclusive_scan_left(kumi::function::bit_and, t), (kumi::array{6, 2, 2}));
  TTS_CONSTEXPR_EQUAL(kumi::inclusive_scan_right(kumi::function::bit_and, t), (kumi::array{2, 3, 7}));
  TTS_CONSTEXPR_EQUAL(kumi::inclusive_scan_left(kumi::function::bit_and, kumi::array{6U, 3U}), (kumi::array{6U, 2U}));
};
