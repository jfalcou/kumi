//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/union.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

using RU_T1U1 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using RU_T2U1 = kumi::record<kumi::field<kumi::name<"a">, int>>;
using RU_R1 = kumi::result::right_union_t<RU_T1U1, RU_T2U1>;

using RU_T1U2 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using RU_T2U2 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RU_R2 = kumi::result::right_union_t<RU_T1U2, RU_T2U2>;

using RU_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RU_T2U3 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RU_R3 = kumi::result::right_union_t<RU_T1U3, RU_T2U3>;

using RU_T1U4 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using RU_T2U4 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RU_R4 = kumi::result::right_union_t<RU_T1U4, RU_T2U4>;

using RU_T1U5 = kumi::record<kumi::field<kumi::name<"a">, int>>;
using RU_T2U5 = kumi::record<>;
using RU_R5 = kumi::result::right_union_t<RU_T1U5, RU_T2U5>;

TTS_CASE("Check result::right_union_t behavior on records")
{
  TTS_TYPE_IS((RU_R1), (kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>,
                                     kumi::field<kumi::name<"a">, int>>));

  TTS_TYPE_IS((RU_R2), (kumi::record<kumi::field<kumi::name<"y">, double>, kumi::field<kumi::name<"a">, int>,
                                     kumi::field<kumi::name<"b">, char>>));

  TTS_TYPE_IS((RU_R3), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));

  TTS_TYPE_IS((RU_R4), (kumi::record<kumi::field<kumi::name<"y">, double>, kumi::field<kumi::name<"a">, int>,
                                     kumi::field<kumi::name<"b">, char>>));

  TTS_TYPE_IS((RU_R5), (kumi::record<kumi::field<kumi::name<"a">, int>>));
};

TTS_CASE("Check runtime kumi::right_union behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(right_union(record{}, record{}), record{});
  TTS_EQUAL(right_union(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_EQUAL(right_union(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(right_union(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
            (record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}));
  TTS_EQUAL(right_union(record{"x"_id = 2.f, "y"_id = 'x'},
                        record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { right_union(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::right_union behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(right_union(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(right_union(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_CONSTEXPR_EQUAL(right_union(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(right_union(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
                      (record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(right_union(record{"x"_id = 2.f, "y"_id = 'x'},
                                  record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
                      (record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}));
};
