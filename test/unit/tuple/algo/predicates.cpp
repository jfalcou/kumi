//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/predicates.hpp>
#include <tts/tts.hpp>

TTS_CASE("kumi predicates runtime behavior on tuples")
{
  auto yay_values = kumi::make_tuple(1, 2.5, -3.6f, 4ULL);
  auto nay_values = kumi::make_tuple(1, 12.5, 3.6f, 4ULL);

  auto yay_types = kumi::make_tuple(1, 8.5, 3.6f, 4ULL);
  auto nay_types = kumi::make_tuple(1, (int*)(nullptr), 3.6f, 4ULL);

  TTS_EXPECT(kumi::all_of(yay_values));
  TTS_EXPECT(kumi::any_of(yay_values));
  TTS_EXPECT_NOT(kumi::none_of(yay_values));

  TTS_EXPECT(kumi::all_of(yay_values, [](auto e) { return e < 5; }));
  TTS_EXPECT(kumi::any_of(yay_values, [](auto e) { return e < 0; }));
  TTS_EXPECT(kumi::none_of(yay_values, [](auto e) { return e > 12; }));
  TTS_EQUAL(kumi::count_if(yay_values, [](auto e) { return e < 0; }), 1ULL);
  TTS_EQUAL(kumi::count(yay_values), yay_values.size());

  TTS_EXPECT_NOT(kumi::all_of(nay_values, [](auto e) { return e < 5; }));
  TTS_EXPECT_NOT(kumi::any_of(nay_values, [](auto e) { return e < 0; }));
  TTS_EXPECT_NOT(kumi::none_of(nay_values, [](auto e) { return e > 12; }));

  TTS_EXPECT(kumi::all_of(yay_types, kumi::predicate<std::is_arithmetic>()));
  TTS_EXPECT(kumi::any_of(nay_types, kumi::predicate<std::is_arithmetic>()));
  TTS_EXPECT(kumi::none_of(yay_types, kumi::predicate<std::is_pointer>()));
  TTS_EQUAL(kumi::count_if(yay_types, kumi::predicate<std::is_integral>()), 2ULL);

  TTS_EXPECT_NOT(kumi::all_of(nay_types, kumi::predicate<std::is_arithmetic>()));
  TTS_EXPECT_NOT(kumi::any_of(nay_types, kumi::predicate<std::is_lvalue_reference>()));
  TTS_EXPECT_NOT(kumi::none_of(yay_types, kumi::predicate<std::is_arithmetic>()));

  TTS_EXPECT(kumi::all_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 5; }));
  TTS_EXPECT(kumi::any_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 0; }));
  TTS_EXPECT(kumi::none_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e > 12; }));
  TTS_EQUAL(kumi::count_if(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 0; }), 1ULL);
  TTS_EQUAL(kumi::count(kumi::make_tuple(1, 2.5, -3.6f, 4ULL)), yay_values.size());
};

TTS_CASE("kumi predicates constexpr behavior on tuples")
{
  TTS_CONSTEXPR_EXPECT(kumi::all_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 5; }));
  TTS_CONSTEXPR_EXPECT(kumi::any_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 0; }));
  TTS_CONSTEXPR_EXPECT(kumi::none_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e > 12; }));
  TTS_CONSTEXPR_EQUAL(kumi::count_if(kumi::make_tuple(1, 2.5, -3.6f, 4ULL), [](auto e) { return e < 0; }), 1ULL);
  TTS_CONSTEXPR_EQUAL(kumi::count(kumi::make_tuple(1, 2.5, -3.6f, 4ULL)), 4ULL);

  TTS_CONSTEXPR_EXPECT(kumi::all_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL)));
  TTS_CONSTEXPR_EXPECT(kumi::any_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL)));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::none_of(kumi::make_tuple(1, 2.5, -3.6f, 4ULL)));

  TTS_CONSTEXPR_EXPECT_NOT(kumi::all_of(kumi::make_tuple(1, 12.5, 3.6f, 4ULL), [](auto e) { return e < 5; }));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::any_of(kumi::make_tuple(1, 12.5, 3.6f, 4ULL), [](auto e) { return e < 0; }));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::none_of(kumi::make_tuple(1, 12.5, 3.6f, 4ULL), [](auto e) { return e > 12; }));

  TTS_CONSTEXPR_EXPECT(kumi::all_of(kumi::make_tuple(1, 8.5, 3.6f, 4ULL), kumi::predicate<std::is_arithmetic>()));
  TTS_CONSTEXPR_EXPECT(
    kumi::any_of(kumi::make_tuple(1, (int*)(nullptr), 3.6f, 4ULL), kumi::predicate<std::is_arithmetic>()));
  TTS_CONSTEXPR_EXPECT(kumi::none_of(kumi::make_tuple(1, 8.5, 3.6f, 4ULL), kumi::predicate<std::is_pointer>()));
  TTS_CONSTEXPR_EQUAL(kumi::count_if(kumi::make_tuple(1, 8.5, 3.6f, 4ULL), kumi::predicate<std::is_integral>()), 2ULL);

  TTS_CONSTEXPR_EXPECT_NOT(
    kumi::all_of(kumi::make_tuple(1, (int*)(nullptr), 3.6f, 4ULL), kumi::predicate<std::is_arithmetic>()));
  TTS_CONSTEXPR_EXPECT_NOT(
    kumi::any_of(kumi::make_tuple(1, (int*)(nullptr), 3.6f, 4ULL), kumi::predicate<std::is_lvalue_reference>()));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::none_of(kumi::make_tuple(1, 8.5, 3.6f, 4ULL), kumi::predicate<std::is_arithmetic>()));
};

TTS_CASE("kumi predicates on an empty tuple")
{
  constexpr auto negative = [](auto e) { return e < 0; };

  TTS_CONSTEXPR_EXPECT(kumi::all_of(kumi::tuple{}, negative));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::any_of(kumi::tuple{}, negative));
  TTS_CONSTEXPR_EXPECT(kumi::none_of(kumi::tuple{}, negative));

  TTS_CONSTEXPR_EXPECT(kumi::all_of(kumi::tuple{}));
  TTS_CONSTEXPR_EXPECT_NOT(kumi::any_of(kumi::tuple{}));
  TTS_CONSTEXPR_EXPECT(kumi::none_of(kumi::tuple{}));
};
