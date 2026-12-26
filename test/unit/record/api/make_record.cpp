//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check tuple_element of kumi::record")
{
  using namespace kumi::literals;

  using made = decltype(kumi::make_record("a"_id = '1', "b"_id = 2., "c"_id = 3.f));

  TTS_TYPE_IS((std::tuple_element_t<0, made>), (kumi::field<kumi::name<"a">, char>));
  TTS_TYPE_IS((std::tuple_element_t<1, made>), (kumi::field<kumi::name<"b">, double>));
  TTS_TYPE_IS((std::tuple_element_t<2, made>), (kumi::field<kumi::name<"c">, float>));
};

TTS_CASE("Check construction of kumi::record via make_record")
{
  using namespace kumi::literals;

  auto t0 = kumi::make_record();
  auto t1 = kumi::make_record("a"_id = 1);
  auto t2 = kumi::make_record("a"_id = 1.f, "b"_id = 2);
  auto t3 = kumi::make_record("a"_id = 1., "b"_id = 2.f, "c"_id = 3);
  auto t4 = kumi::make_record("a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t0), 0>));
  TTS_EQUAL(t0.size(), 0ULL);
  TTS_EXPECT_NOT_COMPILES(t0, { kumi::get<1>(t0); });

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t1), 1>));
  TTS_EQUAL(t1.size(), 1ULL);
  TTS_EQUAL(get<"a"_id>(t1), 1);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t2), 2>));
  TTS_EQUAL(t2.size(), 2ULL);
  TTS_EQUAL(get<"a"_id>(t2), 1.f);
  TTS_EQUAL(get<"b"_id>(t2), 2);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t3), 3>));
  TTS_EQUAL(t3.size(), 3ULL);
  TTS_EQUAL(get<"a"_id>(t3), 1.);
  TTS_EQUAL(get<"b"_id>(t3), 2.f);
  TTS_EQUAL(get<"c"_id>(t3), 3);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t4), 4>));
  TTS_EQUAL(t4.size(), 4ULL);
  TTS_EQUAL(get<"a"_id>(t4), '1');
  TTS_EQUAL(get<"b"_id>(t4), 2.);
  TTS_EQUAL(get<"c"_id>(t4), 3.f);
  TTS_EQUAL(get<"d"_id>(t4), 4);
};

TTS_CASE("Check construction of kumi::record via constexpr make_record")
{
  using namespace kumi::literals;

  constexpr auto t0 = kumi::make_record();
  constexpr auto t1 = kumi::make_record("a"_id = 1);
  constexpr auto t2 = kumi::make_record("a"_id = 1.f, "b"_id = 2);
  constexpr auto t3 = kumi::make_record("a"_id = 1., "b"_id = 2.f, "c"_id = 3);
  constexpr auto t4 = kumi::make_record("a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t0), 0>));
  TTS_CONSTEXPR_EQUAL(t0.size(), 0ULL);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t1), 1>));
  TTS_CONSTEXPR_EQUAL(t1.size(), 1ULL);
  TTS_CONSTEXPR_EQUAL(get<"a"_id>(t1), 1);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t2), 2>));
  TTS_CONSTEXPR_EQUAL(t2.size(), 2ULL);
  TTS_CONSTEXPR_EQUAL(get<"a"_id>(t2), 1.f);
  TTS_CONSTEXPR_EQUAL(get<"b"_id>(t2), 2);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t3), 3>));
  TTS_CONSTEXPR_EQUAL(t3.size(), 3ULL);
  TTS_CONSTEXPR_EQUAL(get<"a"_id>(t3), 1.);
  TTS_CONSTEXPR_EQUAL(get<"b"_id>(t3), 2.f);
  TTS_CONSTEXPR_EQUAL(get<"c"_id>(t3), 3);

  TTS_CONSTEXPR_EXPECT((kumi::concepts::sized_product_type<decltype(t4), 4>));
  TTS_CONSTEXPR_EQUAL(t4.size(), 4ULL);
  TTS_CONSTEXPR_EQUAL(get<"a"_id>(t4), '1');
  TTS_CONSTEXPR_EQUAL(get<"b"_id>(t4), 2.);
  TTS_CONSTEXPR_EQUAL(get<"c"_id>(t4), 3.f);
  TTS_CONSTEXPR_EQUAL(get<"d"_id>(t4), 4);
};
