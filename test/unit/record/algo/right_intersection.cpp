//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/intersection.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

using RI_T1U1 = kumi::record<>;
using RI_T2U1 = kumi::record<>;
using RI_R1 = kumi::result::right_intersection_t<RI_T1U1, RI_T2U1>;

using RI_T1U2 = kumi::record<kumi::field<kumi::name<"x">, int>>;
using RI_T2U2 = kumi::
  record<kumi::field<kumi::name<"a">, char>, kumi::field<kumi::name<"b">, int>, kumi::field<kumi::name<"c">, double>>;
using RI_R2 = kumi::result::right_intersection_t<RI_T1U2, RI_T2U2>;

using RI_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RI_T2U3 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using RI_R3 = kumi::result::right_intersection_t<RI_T1U3, RI_T2U3>;

using RI_T1U4 = kumi::
  record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>, kumi::field<kumi::name<"z">, double>>;
using RI_T2U4 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using RI_R4 = kumi::result::right_intersection_t<RI_T1U4, RI_T2U4>;

using RI_T1U5 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RI_T2U5 = kumi::record<>;
using RI_R5 = kumi::result::right_intersection_t<RI_T1U5, RI_T2U5>;

using RI_R6 = kumi::result::right_intersection_t<RI_T1U5>;

TTS_CASE("Check result::right_intersection_t behavior on records")
{
  TTS_TYPE_IS((RI_R1), (kumi::record<>));
  TTS_TYPE_IS((RI_R2), (kumi::record<kumi::field<kumi::name<"b">, int>>));
  TTS_TYPE_IS((RI_R3), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
  TTS_TYPE_IS((RI_R4), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>,
                                     kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((RI_R5), (kumi::record<>));
  TTS_TYPE_IS((kumi::result::right_intersection_t<>), (kumi::tuple<>));
  TTS_TYPE_IS((RI_R6), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
};

TTS_CASE("Check runtime kumi::right_intersection behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(right_intersection(), tuple{});
  TTS_EQUAL(right_intersection(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(right_intersection(record{}, record{}), record{});
  TTS_EQUAL(right_intersection(record{"x"_id = 1}, record{}), record{});
  TTS_EQUAL(
    right_intersection(record{"x"_id = 2.f, "y"_id = 'x'}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_EQUAL(right_intersection(record{"x"_id = 1, "y"_id = 4.0},
                               record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
  TTS_EQUAL(right_intersection(record{"x"_id = int{}, "y"_id = char{}},
                               record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
            (record{"a"_id = 1, "c"_id = 3, "d"_id = 'x'}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { right_intersection(record{"x"_id = moveonly{}}, std::move(t)); });
};

TTS_CASE("Check constexpr kumi::right_intersection behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(right_intersection(), tuple{});
  TTS_CONSTEXPR_EQUAL(right_intersection(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(right_intersection(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(right_intersection(record{"x"_id = 1}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(
    right_intersection(record{"x"_id = 2.f, "y"_id = 'x'}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(right_intersection(record{"x"_id = 1, "y"_id = 4.0},
                                         record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
                      (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
  TTS_CONSTEXPR_EQUAL(right_intersection(record{"x"_id = int{}, "y"_id = char{}},
                                         record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
                      (record{"a"_id = 1, "c"_id = 3, "d"_id = 'x'}));
};
