//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/symmetric_difference.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

using SD_T1U1 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using SD_T2U1 = kumi::record<kumi::field<kumi::name<"a">, int>>;
using SD_R1 = kumi::result::left_symmetric_difference_t<SD_T1U1, SD_T2U1>;

using SD_T1U2 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using SD_T2U2 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using SD_R2 = kumi::result::left_symmetric_difference_t<SD_T1U2, SD_T2U2>;

using SD_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using SD_T2U3 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using SD_R3 = kumi::result::left_symmetric_difference_t<SD_T1U3, SD_T2U3>;

using SD_T1U4 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using SD_T2U4 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using SD_R4 = kumi::result::left_symmetric_difference_t<SD_T1U4, SD_T2U4>;

using SD_T1U5 = kumi::record<>;
using SD_T2U5 = kumi::record<>;
using SD_R5 = kumi::result::left_symmetric_difference_t<SD_T1U5, SD_T2U5>;

TTS_CASE("Check result::left_symmetric_difference_t behavior on records")
{
  // Symmetric difference = types in exactly one of t or u (not both)
  // SD_T1U1: t={char,double}, u={int} → all types in exactly one → {char,double,int}
  TTS_TYPE_IS((SD_R1), (kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>,
                                     kumi::field<kumi::name<"a">, int>>));

  // SD_T1U2: t={char,double}, u={int,char} → char in both → {double,int}
  TTS_TYPE_IS((SD_R2), (kumi::record<kumi::field<kumi::name<"y">, double>, kumi::field<kumi::name<"a">, int>>));

  // SD_T1U3: t={int,char}, u={int,char} → all in both → empty
  TTS_TYPE_IS((SD_R3), (kumi::record<>));

  // SD_T1U4: t={int,char,double}, u={int,char} → int,char in both → {double}
  TTS_TYPE_IS((SD_R4), (kumi::record<kumi::field<kumi::name<"c">, double>>));

  TTS_TYPE_IS((SD_R5), (kumi::record<>));
};

TTS_CASE("Check runtime kumi::left_symmetric_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(left_symmetric_difference(record{}, record{}), record{});
  TTS_EQUAL(left_symmetric_difference(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_EQUAL(left_symmetric_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  // sym_diff({x:int}, {a:int, b:float, c:int, d:char})
  // int in both → skip; float/char only in u → keep
  // t\u={}, u\t={b:float, d:char}
  TTS_EQUAL(left_symmetric_difference(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
            (record{"b"_id = 2.f, "d"_id = 'x'}));
  // sym_diff({x:float, y:char}, {a:int, b:float, c:int, d:char, e:double})
  // float/char in both → skip; int/double only in u → keep
  // t\u={}, u\t={a:int, c:int, e:double}
  TTS_EQUAL(left_symmetric_difference(record{"x"_id = 2.f, "y"_id = 'x'},
                                      record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { left_symmetric_difference(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::left_symmetric_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(left_symmetric_difference(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(left_symmetric_difference(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_CONSTEXPR_EQUAL(left_symmetric_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}),
                      (record{"a"_id = 1, "b"_id = 2.f}));
  // sym_diff({x:int}, {a:int, b:float, c:int, d:char}) = {b:float, d:char}
  TTS_CONSTEXPR_EQUAL(
    left_symmetric_difference(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  // sym_diff({x:float, y:char}, {a:int, b:float, c:int, d:char, e:double}) = {a:int, c:int, e:double}
  TTS_CONSTEXPR_EQUAL(
    left_symmetric_difference(record{"x"_id = 2.f, "y"_id = 'x'},
                              record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
    (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
};
