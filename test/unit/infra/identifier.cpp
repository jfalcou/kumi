//==================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <kumi/kumi.hpp>
#include <tts/tts.hpp>
#include "test.hpp"
#include <functional>
#include <memory>
#include <string>

struct key
{
};

template<typename T> struct flag : kumi::identifier<T>
{
  using kumi::identifier<T>::operator=;
};

struct weird_equality : kumi::identifier<weird_equality>
{
  using kumi::identifier<weird_equality>::operator=;

  friend constexpr auto operator==(weird_equality const&, int) { return true; }
};

TTS_CASE("Check equality of identifiers")
{
  using namespace kumi::literals;

  TTS_EXPECT_NOT((flag<int>{} == "any"_id));
  TTS_EXPECT_NOT(("any"_id == flag<float>{}));
  TTS_EXPECT_NOT((flag<float>{} == flag<int>{}));
  TTS_EXPECT_NOT((flag<int>{} == flag<float>{}));

  TTS_EXPECT((flag<int>{} == flag<int>{}));
  TTS_EXPECT(("any"_id == "any"_id));

  TTS_EXPECT((weird_equality{} == weird_equality{}));
  TTS_EXPECT((weird_equality{} == 12));
  TTS_EXPECT_NOT((weird_equality{} == flag<float>{}));
};

TTS_CASE("Check kumi::concepts::identifier concept")
{
  using namespace kumi::literals;

  // Direct type
  TTS_EXPECT(kumi::concepts::identifier<flag<key>>);
  TTS_EXPECT(kumi::concepts::identifier<kumi::identifier<key>>);
  TTS_EXPECT((kumi::concepts::identifier<kumi::identifier<key, kumi::only_t<double>>>));
  TTS_EXPECT((kumi::concepts::identifier<kumi::identifier<key, kumi::traits_check<small_type>>>));

  // Predefined identifier object
  TTS_EXPECT(kumi::concepts::identifier<decltype(custom_)>);
  TTS_EXPECT(kumi::concepts::identifier<decltype(coord_)>);

  // Type from polymorphic constructor
  TTS_EXPECT(kumi::concepts::identifier<decltype(kumi::identifier("any"_id))>);
  TTS_EXPECT(kumi::concepts::identifier<decltype(kumi::identifier("small"_id, kumi::if_<small_type>))>);
  TTS_EXPECT(kumi::concepts::identifier<decltype(kumi::identifier("real_value"_id, kumi::only<float>))>);
  TTS_EXPECT(kumi::concepts::identifier<decltype(kumi::identifier("modal"_id))>);

  // Type from literals
  TTS_EXPECT(kumi::concepts::identifier<decltype("any"_id)>);
  TTS_EXPECT(kumi::concepts::identifier<decltype("modal"_id)>);

  // Obviously wrong type
  TTS_EXPECT_NOT(kumi::concepts::identifier<float**>);
};

struct my_little_identifier : kumi::identifier<struct key, kumi::traits_check<small_type>>
{
  using parent = kumi::identifier<struct key, kumi::traits_check<small_type>>;
  using parent::operator=;
};

TTS_CASE("Check kumi::concepts::field concept")
{
  TTS_EXPECT((kumi::concepts::field<kumi::field<kumi::identifier<struct key>, int>>));
  TTS_EXPECT((kumi::concepts::field<kumi::field<my_little_identifier, int>>));
  TTS_EXPECT((kumi::concepts::field<decltype(flag<struct key>{} = std::bool_constant<true>{})>));
  TTS_EXPECT_NOT(kumi::concepts::field<float**>);
};

struct test : kumi::identifier<test>
{
  using kumi::identifier<test>::operator=;

  friend auto to_str(test) { return kumi::str{"test"}; }
};

struct wrong_ret_type : kumi::identifier<wrong_ret_type>
{
  using kumi::identifier<wrong_ret_type>::operator=;

  friend constexpr auto to_str(wrong_ret_type) { return 12.5; }
};

TTS_CASE("Check _::make_str() behavior")
{
  constexpr my_little_identifier mli{};
  constexpr test t{};
  constexpr wrong_ret_type wrt{};

  TTS_EXPECT_COMPILES(mli, { kumi::_::make_str(mli); });
  TTS_EXPECT_NOT_COMPILES(t, { kumi::_::make_str(t); });
  TTS_EXPECT_NOT_COMPILES(wrt, { kumi::_::make_str(wrt); });

  TTS_EXPECT_COMPILES(mli, { mli = short{12}; });
};

TTS_CASE("kumi::only and kumi::if_ restrict the type stored in the field")
{
  using namespace kumi::literals;

  constexpr auto real = kumi::identifier("real"_id, kumi::only<double>);
  constexpr auto real_ref = kumi::identifier("real_ref"_id, kumi::only<double&>);
  constexpr auto text = kumi::identifier("text"_id, kumi::only<std::string>);
  constexpr auto literal = kumi::identifier("literal"_id, kumi::only<char const*>);
  constexpr auto owner = kumi::identifier("owner"_id, kumi::only<std::unique_ptr<int>>);
  constexpr auto floating = kumi::identifier("floating"_id, kumi::if_<std::is_floating_point>);

  double value = 1.5;
  double const constant = 2.5;
  int integer = 3;
  std::string word = "word";
  std::unique_ptr<int> pointer;

  TTS_EXPECT_COMPILES(real, { real = 1.5; });
  TTS_EXPECT_COMPILES(real, value, { real = value; });
  TTS_EXPECT_COMPILES(real, constant, { real = constant; });
  TTS_EXPECT_COMPILES(real_ref, value, { real_ref = std::ref(value); });
  TTS_EXPECT_COMPILES(text, word, { text = word; });
  TTS_EXPECT_COMPILES(literal, { literal = "word"; });
  TTS_EXPECT_COMPILES(owner, pointer, { owner = std::move(pointer); });
  TTS_EXPECT_COMPILES(floating, value, { floating = value; });
  TTS_EXPECT_COMPILES(floating, constant, { floating = constant; });

  TTS_EXPECT_NOT_COMPILES(real, integer, { real = integer; });
  TTS_EXPECT_NOT_COMPILES(real, value, { real = std::ref(value); });
  TTS_EXPECT_NOT_COMPILES(real_ref, value, { real_ref = value; });
  TTS_EXPECT_NOT_COMPILES(text, { text = "word"; });
  TTS_EXPECT_NOT_COMPILES(owner, pointer, { owner = pointer; });
  TTS_EXPECT_NOT_COMPILES(floating, integer, { floating = integer; });

  TTS_EQUAL((real = value).value, 1.5);
};
