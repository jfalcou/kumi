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

using U_T1U1 = kumi::record<>;
using U_T2U1 = kumi::record<>;
using U_R1 = kumi::result::left_union_t<U_T1U1, U_T2U1>;

using U_T1U2 = kumi::record<kumi::field<kumi::name<"x">, int>>;
using U_T2U2 = kumi::
  record<kumi::field<kumi::name<"a">, char>, kumi::field<kumi::name<"b">, int>, kumi::field<kumi::name<"c">, double>>;
using U_R2 = kumi::result::left_union_t<U_T1U2, U_T2U2>;

using U_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using U_T2U3 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using U_R3 = kumi::result::left_union_t<U_T1U3, U_T2U3>;

using U_T1U4 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using U_T2U4 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using U_R4 = kumi::result::left_union_t<U_T1U4, U_T2U4>;

using U_T1U5 = kumi::record<>;
using U_T2U5 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using U_R5 = kumi::result::left_union_t<U_T1U5, U_T2U5>;

TTS_CASE("Check result::left_union_t behavior on records")
{
  TTS_TYPE_IS((U_R1), (kumi::record<>));
  TTS_TYPE_IS((U_R2), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"a">, char>,
                                    kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((U_R3), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>,
                                    kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((U_R4), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>,
                                    kumi::field<kumi::name<"c">, double>>));
  TTS_TYPE_IS((U_R5), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>));
};

TTS_CASE("Check runtime kumi::left_union behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(left_union(record{}, record{}), record{});
  TTS_EQUAL(left_union(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_EQUAL(left_union(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_EQUAL(left_union(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
            (record{"x"_id = 1, "b"_id = 2.f, "d"_id = 'x'}));
  TTS_EQUAL(left_union(record{"x"_id = 2.f, "y"_id = 'x'},
                       record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"x"_id = 2.f, "y"_id = 'x', "a"_id = 1, "c"_id = 3, "e"_id = 4.0}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { left_union(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::left_union behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(left_union(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(left_union(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_CONSTEXPR_EQUAL(left_union(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  TTS_CONSTEXPR_EQUAL(left_union(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
                      (record{"x"_id = 1, "b"_id = 2.f, "d"_id = 'x'}));
  TTS_CONSTEXPR_EQUAL(left_union(record{"x"_id = 2.f, "y"_id = 'x'},
                                 record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
                      (record{"x"_id = 2.f, "y"_id = 'x', "a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
};
