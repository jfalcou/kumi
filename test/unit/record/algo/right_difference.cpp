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

// Fully qualified type aliases at file scope to avoid namespace/parsing issues
using RD_T1U1 = kumi::record<kumi::field<kumi::name<"x">, int>>;
using RD_T2U1 = kumi::
  record<kumi::field<kumi::name<"a">, char>, kumi::field<kumi::name<"b">, int>, kumi::field<kumi::name<"c">, double>>;
using RD_R1 = kumi::result::right_difference_t<RD_T1U1, RD_T2U1>;

using RD_T1U2 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RD_T2U2 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using RD_R2 = kumi::result::right_difference_t<RD_T1U2, RD_T2U2>;

using RD_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RD_T2U3 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RD_R3 = kumi::result::right_difference_t<RD_T1U3, RD_T2U3>;

using RD_T1U4 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RD_T2U4 = kumi::record<>;
using RD_R4 = kumi::result::right_difference_t<RD_T1U4, RD_T2U4>;

using RD_T1U5 = kumi::record<>;
using RD_T2U5 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RD_R5 = kumi::result::right_difference_t<RD_T1U5, RD_T2U5>;

using RD_T1U6 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RD_R6 = kumi::result::right_difference_t<RD_T1U6>;

// A type present in two different remaining sources is still discarded.
using RD_T1U7 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, double>>;
using RD_T2U7 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, double>, kumi::field<kumi::name<"c">, char>>;
using RD_T3U7 = kumi::record<kumi::field<kumi::name<"u">, int>, kumi::field<kumi::name<"v">, char>>;
using RD_R7 = kumi::result::right_difference_t<RD_T1U7, RD_T2U7, RD_T3U7>;

using RD_T1U8 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, double>>;
using RD_T2U8 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, double>, kumi::field<kumi::name<"c">, float>>;
using RD_T3U8 = kumi::record<kumi::field<kumi::name<"u">, int>, kumi::field<kumi::name<"v">, char>>;
using RD_R8 = kumi::result::right_difference_t<RD_T1U8, RD_T2U8, RD_T3U8>;

TTS_CASE("Check result::right_difference_t behavior on records")
{
  TTS_TYPE_IS((RD_R1), (kumi::record<kumi::field<kumi::name<"a">, char>, kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((RD_R2), (kumi::record<kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((RD_R3), (kumi::record<>));
  TTS_TYPE_IS((RD_R4), (kumi::record<>));
  TTS_TYPE_IS((RD_R5), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
  TTS_TYPE_IS((kumi::result::right_difference_t<>), (kumi::tuple<>));
  TTS_TYPE_IS((RD_R6), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
  TTS_TYPE_IS((RD_R7), (kumi::record<>));
  TTS_TYPE_IS((RD_R8), (kumi::record<kumi::field<kumi::name<"c">, float>>));
};

TTS_CASE("Check runtime kumi::right_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  auto r = record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}};
  int a = 1;

  TTS_EQUAL(right_difference(), tuple{});
  TTS_EQUAL(right_difference(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(right_difference(record{}, record{}), record{});
  TTS_EQUAL(right_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(
    right_difference(record{"x"_id = 2.f, "y"_id = 'x'}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"a"_id = 1, "c"_id = 3}));
  TTS_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 4.0},
                             record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 'x'}, r),
            (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));
  TTS_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 2.f}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 'x'},
                             record{"u"_id = 1, "v"_id = 'x'}),
            record{});
  TTS_EQUAL(
    right_difference(record{"x"_id = 1},
                     record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}},
                     record{"u"_id = 1, "v"_id = 'x'}),
    (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { right_difference(record{"x"_id = moveonly{}}, std::move(t)); });
};

TTS_CASE("Check constexpr kumi::right_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  constexpr auto r = record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}};

  TTS_CONSTEXPR_EQUAL(right_difference(), tuple{});
  TTS_CONSTEXPR_EQUAL(right_difference(record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(right_difference(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(right_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(
    right_difference(record{"x"_id = 2.f, "y"_id = 'x'}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"a"_id = 1, "c"_id = 3}));
  TTS_CONSTEXPR_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 4.0},
                                       record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
                      (record{"b"_id = 2.f, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 'x'}, r),
                      (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));
  TTS_CONSTEXPR_EQUAL(right_difference(record{"x"_id = 1, "y"_id = 2.f}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 'x'},
                                       record{"u"_id = 1, "v"_id = 'x'}),
                      record{});
  TTS_CONSTEXPR_EQUAL(
    right_difference(record{"x"_id = 1},
                     record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0, "f"_id = short{55}},
                     record{"u"_id = 1, "v"_id = 'x'}),
    (record{"b"_id = 2.f, "e"_id = 4.0, "f"_id = short{55}}));
};
