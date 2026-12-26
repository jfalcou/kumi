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

using RS_T1U1 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using RS_T2U1 = kumi::record<kumi::field<kumi::name<"a">, int>>;
using RS_R1 = kumi::result::right_symmetric_difference_t<RS_T1U1, RS_T2U1>;

using RS_T1U2 = kumi::record<kumi::field<kumi::name<"x">, char>, kumi::field<kumi::name<"y">, double>>;
using RS_T2U2 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RS_R2 = kumi::result::right_symmetric_difference_t<RS_T1U2, RS_T2U2>;

using RS_T1U3 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RS_T2U3 = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>>;
using RS_R3 = kumi::result::right_symmetric_difference_t<RS_T1U3, RS_T2U3>;

using RS_T1U4 = kumi::
  record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, char>, kumi::field<kumi::name<"c">, double>>;
using RS_T2U4 = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, char>>;
using RS_R4 = kumi::result::right_symmetric_difference_t<RS_T1U4, RS_T2U4>;

using RS_T1U5 = kumi::record<>;
using RS_T2U5 = kumi::record<>;
using RS_R5 = kumi::result::right_symmetric_difference_t<RS_T1U5, RS_T2U5>;

TTS_CASE("Check result::right_symmetric_difference_t behavior on records")
{
  // RS_T1U1: t={char,double}, u={int} → all in exactly one → {int,char,double}
  TTS_TYPE_IS((RS_R1), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"x">, char>,
                                     kumi::field<kumi::name<"y">, double>>));

  // RS_T1U2: t={char,double}, u={int,char} → char in both → t\u={double}, u\t={int}
  TTS_TYPE_IS((RS_R2), (kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"y">, double>>));

  // RS_T1U3: t={int,char}, u={int,char} → all in both → empty
  TTS_TYPE_IS((RS_R3), (kumi::record<>));

  // RS_T1U4: t={int,char,double}, u={int,char} → int,char in both → t\u={double}, u\t={}
  TTS_TYPE_IS((RS_R4), (kumi::record<kumi::field<kumi::name<"c">, double>>));

  TTS_TYPE_IS((RS_R5), (kumi::record<>));
};

TTS_CASE("Check runtime kumi::right_symmetric_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;
  int a = 1;

  TTS_EQUAL(right_symmetric_difference(record{}, record{}), record{});
  TTS_EQUAL(right_symmetric_difference(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_EQUAL(right_symmetric_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}), (record{"a"_id = 1, "b"_id = 2.f}));
  // rSD({x:int}, {a:int, b:float, c:int, d:char})
  // int in both → skip; float/char only in u → u\t={b:float, d:char}; t\u={}
  TTS_EQUAL(right_symmetric_difference(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
            (record{"b"_id = 2.f, "d"_id = 'x'}));
  // rSD({x:float, y:char}, {a:int, b:float, c:int, d:char, e:double})
  // float/char in both → skip; int/double only in u → u\t={a:int, c:int, e:double}; t\u={}
  TTS_EQUAL(right_symmetric_difference(record{"x"_id = 2.f, "y"_id = 'x'},
                                       record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
            (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));

  auto t = record{"a"_id = moveonly{}, "b"_id = 1, "c"_id = &a};
  TTS_EXPECT_COMPILES(t, { right_symmetric_difference(std::move(t), record{"x"_id = moveonly{}}); });
};

TTS_CASE("Check constexpr kumi::right_symmetric_difference behavior on records")
{
  using namespace kumi;
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(right_symmetric_difference(record{}, record{}), record{});
  TTS_CONSTEXPR_EQUAL(right_symmetric_difference(record{"x"_id = 1}, record{}), (record{"x"_id = 1}));
  TTS_CONSTEXPR_EQUAL(right_symmetric_difference(record{}, record{"a"_id = 1, "b"_id = 2.f}),
                      (record{"a"_id = 1, "b"_id = 2.f}));
  // rSD({x:int}, {a:int, b:float, c:int, d:char}) = {b:float, d:char}
  TTS_CONSTEXPR_EQUAL(
    right_symmetric_difference(record{"x"_id = 1}, record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'}),
    (record{"b"_id = 2.f, "d"_id = 'x'}));
  // rSD({x:float, y:char}, {a:int, b:float, c:int, d:char, e:double}) = {a:int, c:int, e:double}
  TTS_CONSTEXPR_EQUAL(
    right_symmetric_difference(record{"x"_id = 2.f, "y"_id = 'x'},
                               record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0}),
    (record{"a"_id = 1, "c"_id = 3, "e"_id = 4.0}));
};
