//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/functional/functors.hpp>
#include <kumi/functional/monoid.hpp>
#include <kumi/algorithm/map.hpp>
#include <tts/tts.hpp>
#include "test.hpp"
#include <type_traits>

TTS_CASE("kumi::function::minus applies the subtraction operator")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::minus(10, 3), 7);
  TTS_CONSTEXPR_EQUAL(kumi::function::minus(2.5, 1.), 1.5);
  TTS_EQUAL(kumi::function::minus(1, 2.5f), -1.5f);
};

TTS_CASE("kumi::function::divides applies the division operator")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::divides(10, 4), 2);
  TTS_CONSTEXPR_EQUAL(kumi::function::divides(10., 4.), 2.5);
};

TTS_CASE("kumi::function::modulus applies the modulo operator")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::modulus(10, 4), 2);
  TTS_CONSTEXPR_EQUAL(kumi::function::modulus(10, 3), 1);
};

TTS_CASE("kumi::function::shift_left and shift_right apply the shift operators")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::shift_left(1, 4), 16);
  TTS_CONSTEXPR_EQUAL(kumi::function::shift_right(16, 2), 4);
};

TTS_CASE("kumi::function::negate applies the unary minus")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::negate(3), -3);
  TTS_CONSTEXPR_EQUAL(kumi::function::negate(-2.), 2.);
};

TTS_CASE("kumi::function::unary_plus applies the unary plus")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::unary_plus(3), 3);
  // Unary plus promotes to int, unlike kumi::function::identity.
  TTS_TYPE_IS(decltype(kumi::function::unary_plus(short{2})), int);
  TTS_CONSTEXPR_EQUAL(kumi::function::unary_plus(short{2}), 2);
  TTS_CONSTEXPR_EQUAL(kumi::function::unary_plus(-2.), -2.);
};

TTS_CASE("kumi::function::logical_not applies the unary logical not")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_not(true), false);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_not(false), true);
};

TTS_CASE("kumi::function::bit_not applies the unary bitwise not")
{
  TTS_CONSTEXPR_EQUAL(kumi::function::bit_not(0x0F), ~0x0F);
};

TTS_CASE("kumi::function functors are usable with kumi::map")
{
  constexpr auto a = kumi::tuple{1, 2, 3};
  constexpr auto b = kumi::tuple{10, 20, 30};

  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::minus, a, b), (kumi::tuple{-9, -18, -27}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::divides, b, a), (kumi::tuple{10, 10, 10}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::modulus, b, a), (kumi::tuple{0, 0, 0}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::shift_left, a, kumi::tuple{1, 1, 1}), (kumi::tuple{2, 4, 6}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::negate, a), (kumi::tuple{-1, -2, -3}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::unary_plus, a), (kumi::tuple{1, 2, 3}));

  constexpr auto l = kumi::tuple{true, false};
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::logical_not, l), (kumi::tuple{false, true}));
  TTS_CONSTEXPR_EQUAL(kumi::map(kumi::function::bit_not, kumi::tuple{0x0F, 0x00}), (kumi::tuple{~0x0F, ~0x00}));
};

TTS_CASE("logical_and and logical_or monoids expose true and false identity")
{
  static_assert(kumi::function::logical_and.identity == true);
  static_assert(kumi::function::logical_or.identity == false);

  TTS_CONSTEXPR_EQUAL(kumi::function::logical_and(true, true), true);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_and(true, false), false);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_and(false, true), false);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_or(false, false), false);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_or(false, true), true);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_or(true, false), true);
  TTS_CONSTEXPR_EQUAL(kumi::function::logical_or(true, true), true);
};
