//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/kumi.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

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
