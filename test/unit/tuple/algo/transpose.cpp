//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/transpose.hpp>
#include <kumi/algorithm/zip.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::transpose<Tuple> behavior")
{
  using tuple1_t = kumi::tuple<char, short, int>;
  using tuple2_t = kumi::tuple<long double, double, float>;
  using tuple_t = kumi::tuple<tuple1_t, tuple2_t>;

  TTS_TYPE_IS((kumi::result::transpose_t<tuple_t>),
              (kumi::tuple<kumi::tuple<char, long double>, kumi::tuple<short, double>, kumi::tuple<int, float>>));

  using nested_t = kumi::tuple<kumi::tuple<int>>;
  TTS_TYPE_IS((kumi::result::transpose_t<nested_t>), (kumi::tuple<kumi::tuple<int>>));
};

TTS_CASE("Check tuple::transpose behavior")
{
  using kumi::tuple;

  auto numbers = tuple{1, 2, 3, 4};
  auto letters = tuple{'a', 'b', 'c', 'd'};
  auto ratio = tuple{1.f, 0.1f, 0.01f, 0.001f};

  TTS_EQUAL(kumi::transpose(kumi::tuple{}), kumi::tuple{});

  TTS_EQUAL((kumi::transpose(tuple{numbers, letters, ratio})),
            (tuple{tuple{1, 'a', 1.f}, tuple{2, 'b', 0.1f}, tuple{3, 'c', 0.01f}, tuple{4, 'd', 0.001f}}));

  auto t = kumi::tuple{1., 'x', moveonly{}, short{55}};
  auto t2 = kumi::tuple{2., 'y', 3, short{66}};
  auto r = kumi::tuple{std::move(t), t2};
  TTS_EXPECT_COMPILES(r, { kumi::transpose(std::move(r)); });
};

TTS_CASE("Check constexpr tuple::transpose behavior")
{
  using kumi::tuple;

  constexpr auto numbers = tuple{1, 2, 3, 4};
  constexpr auto letters = tuple{'a', 'b', 'c', 'd'};
  constexpr auto ratio = tuple{1.f, 0.1f, 0.01f, 0.001f};

  TTS_CONSTEXPR_EQUAL((kumi::transpose(tuple{numbers, letters, ratio})),
                      (tuple{tuple{1, 'a', 1.f}, tuple{2, 'b', 0.1f}, tuple{3, 'c', 0.01f}, tuple{4, 'd', 0.001f}}));
};

TTS_CASE("Check tuple::transpose of a product type of non product types")
{
  using kumi::tuple;

  constexpr auto row = tuple{1, 'a', 2.5};
  constexpr auto column = tuple{tuple{1}, tuple{'a'}, tuple{2.5}};

  TTS_TYPE_IS((kumi::result::transpose_t<tuple<int, char, double>>), (tuple<tuple<int>, tuple<char>, tuple<double>>));
  TTS_CONSTEXPR_EQUAL(kumi::transpose(row), column);
  TTS_CONSTEXPR_EQUAL(kumi::transpose(row), kumi::zip(row));
};
