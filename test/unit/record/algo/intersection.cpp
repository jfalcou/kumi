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

// Type aliases to avoid macro parsing issues with nested template args
using IN_T1U1 = kumi::
  record<kumi::field<kumi::name<"a">, char>, kumi::field<kumi::name<"b">, int>, kumi::field<kumi::name<"c">, double>>;
using IN_T2U1 = kumi::record<kumi::field<kumi::name<"x">, int>>;
using IN_R1 = kumi::result::left_intersection_t<IN_T1U1, IN_T2U1>;

using IN_T1U2 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using IN_T2U2 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using IN_R2 = kumi::result::left_intersection_t<IN_T1U2, IN_T2U2>;

using IN_T1U3 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using IN_T2U3 = kumi::
  record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>, kumi::field<kumi::name<"z">, double>>;
using IN_R3 = kumi::result::left_intersection_t<IN_T1U3, IN_T2U3>;

using IN_T1U4 = kumi::record<>;
using IN_T2U4 = kumi::record<>;
using IN_R4 = kumi::result::left_intersection_t<IN_T1U4, IN_T2U4>;

using IN_T1U5 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using IN_T2U5 = kumi::record<>;
using IN_R5 = kumi::result::left_intersection_t<IN_T1U5, IN_T2U5>;

TTS_CASE("Check result::left_intersection_t behavior on records")
{
  using IN_R0 = kumi::result::left_intersection_t<IN_T1U5>;
  TTS_TYPE_IS((kumi::result::left_intersection_t<>), (kumi::tuple<>));
  TTS_TYPE_IS((IN_R0), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
  TTS_TYPE_IS((IN_R1), (kumi::record<kumi::field<kumi::name<"b">, int>>));
  TTS_TYPE_IS((IN_R2), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
  TTS_TYPE_IS((IN_R3), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>,
                                     kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((IN_R4), (kumi::record<>));
  TTS_TYPE_IS((IN_R5), (kumi::record<>));
};

TTS_CASE("Check runtime kumi::left_intersection behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(left_intersection(), tuple{});
  TTS_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(left_intersection(record{}, record{}), record{});
  TTS_EQUAL(left_intersection(record{}, record{"a"_id = 1}), record{});
  TTS_EQUAL(
    left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}, record{"x"_id = 2.f, "y"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0},
                              record{"x"_id = 1, "y"_id = 4.0}),
            (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
  TTS_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'},
                              record{"x"_id = int{}, "y"_id = char{}}),
            (record{"a"_id = 1, "c"_id = 3, "d"_id = 'x'}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { left_intersection(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::left_intersection behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  TTS_CONSTEXPR_EQUAL(left_intersection(), tuple{});
  TTS_CONSTEXPR_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(left_intersection(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(left_intersection(record{}, record{"a"_id = 1}), record{});
  TTS_CONSTEXPR_EQUAL(
    left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}, record{"x"_id = 2.f, "y"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0},
                                        record{"x"_id = 1, "y"_id = 4.0}),
                      (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
  TTS_CONSTEXPR_EQUAL(left_intersection(record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'},
                                        record{"x"_id = int{}, "y"_id = char{}}),
                      (record{"a"_id = 1, "c"_id = 3, "d"_id = 'x'}));
};
