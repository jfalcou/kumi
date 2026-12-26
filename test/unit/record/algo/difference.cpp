//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/difference.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::left_difference_t behavior on records")
{
  using namespace kumi;

  TTS_TYPE_IS((result::left_difference_t<>), (tuple<>));
  TTS_TYPE_IS((result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, char>>>),
              (record<field<name<"a">, int>, field<name<"b">, char>>));

  TTS_TYPE_IS(
    (result::left_difference_t<record<field<name<"a">, char>, field<name<"b">, int>, field<name<"c">, double>>,
                               record<field<name<"x">, int>>>),
    (record<field<name<"a">, char>, field<name<"c">, double>>));

  TTS_TYPE_IS(
    (result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, char>, field<name<"c">, double>>,
                               record<field<name<"x">, int>, field<name<"y">, char>>>),
    (record<field<name<"c">, double>>));

  TTS_TYPE_IS((result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, char>>,
                                         record<field<name<"x">, int>, field<name<"y">, char>>>),
              (record<>));

  TTS_TYPE_IS((result::left_difference_t<record<>, record<field<name<"x">, int>, field<name<"y">, char>>>), (record<>));

  TTS_TYPE_IS((result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, char>>, record<>>),
              (record<field<name<"a">, int>, field<name<"b">, char>>));

  // A type present in two different remaining sources is still discarded.
  TTS_TYPE_IS(
    (result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, double>>,
                               record<field<name<"x">, int>, field<name<"y">, double>>, record<field<name<"u">, int>>>),
    (record<>));

  TTS_TYPE_IS(
    (result::left_difference_t<record<field<name<"a">, int>, field<name<"b">, double>, field<name<"c">, float>>,
                               record<field<name<"x">, int>, field<name<"y">, double>>,
                               record<field<name<"u">, char>>>),
    (record<field<name<"c">, float>>));
};

TTS_CASE("Check runtime kumi::left_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  auto r = record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}};
  int a = 1;

  TTS_EQUAL(left_difference(), tuple{});
  TTS_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(left_difference(record{}, record{}), record{});
  TTS_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f}, record{}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(
    left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}, record{"x"_id = 2.f, "y"_id = 'x'}),
    (record{"a"_id = 1, "c"_id = 3}));
  TTS_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f}, record{"x"_id = 1}, record{"y"_id = 1, "z"_id = 1}),
            (record{"b"_id = 2.f}));
  TTS_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'},
                            record{"x"_id = 1, "y"_id = 2.f}, record{"u"_id = 3, "v"_id = 4.0}),
            (record{"d"_id = 'x'}));
  TTS_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0},
                            record{"x"_id = 1, "y"_id = 4.0}),
            (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_EQUAL(left_difference(std::move(r), record{"x"_id = 1, "y"_id = 'x'}),
            (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { left_difference(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::left_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  constexpr auto r = record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}};

  TTS_CONSTEXPR_EQUAL(left_difference(), tuple{});
  TTS_CONSTEXPR_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(left_difference(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f}, record{}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(
    left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}, record{"x"_id = 2.f, "y"_id = 'x'}),
    (record{"a"_id = 1, "c"_id = 3}));
  TTS_CONSTEXPR_EQUAL(
    left_difference(record{"a"_id = 1, "b"_id = 2.f}, record{"x"_id = 1}, record{"y"_id = 1, "z"_id = 1}),
    (record{"b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'},
                                      record{"x"_id = 1, "y"_id = 2.f}, record{"u"_id = 3, "v"_id = 4.0}),
                      (record{"d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(left_difference(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0},
                                      record{"x"_id = 1, "y"_id = 4.0}),
                      (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(left_difference(std::move(r), record{"x"_id = 1, "y"_id = 'x'}),
                      (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));
};
