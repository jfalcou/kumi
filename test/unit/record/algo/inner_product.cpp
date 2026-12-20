//==================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <string>
#include <kumi/algorithm/inner_product.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check result::inner_product_t behavior")
{
  using namespace kumi::literals;

  [[maybe_unused]] auto sfunc = [](auto a, auto b) { return sizeof(a) + sizeof(b); };
  [[maybe_unused]] auto pfunc = [](auto a, auto b) { return a * b; };
  using sfunc_t = decltype(sfunc);
  using pfunc_t = decltype(pfunc);

  using int_f = kumi::field<kumi::name<"a">, int>;
  using double_f = kumi::field<kumi::name<"b">, double>;
  using char_f = kumi::field<kumi::name<"a">, char>;
  using short_f = kumi::field<kumi::name<"b">, short>;

  TTS_TYPE_IS((kumi::result::inner_product_t<kumi::record<int_f, double_f>, kumi::record<char_f, short_f>, int>),
              double);

  TTS_TYPE_IS((kumi::result::inner_product_t<kumi::record<int_f, double_f>, kumi::record<char_f, short_f>, int, sfunc_t,
                                             pfunc_t>),
              std::size_t);
};

TTS_CASE("Check tuple::inner_product behavior")
{
  using namespace kumi::literals;

  auto t1 = kumi::record{"a"_id = 2, "b"_id = 4, "c"_id = 8};
  auto t2 = kumi::record{"a"_id = 2.5, "b"_id = 4.5, "c"_id = 7.5};

  TTS_EQUAL(kumi::inner_product(t1, t2, 0.f), 83);
  TTS_EQUAL(kumi::inner_product(
              t1, t2, 1ULL, [](auto a, auto b) { return a * b; }, [](auto a, auto b) { return a + b; }),
            592.875);
};

TTS_CASE("Check tuple::inner_product constexpr behavior")
{
  using namespace kumi::literals;

  TTS_CONSTEXPR_EQUAL(kumi::inner_product(kumi::record{"a"_id = 2, "b"_id = 4, "c"_id = 8},
                                          kumi::record{"a"_id = 2.5, "b"_id = 4.5, "c"_id = 7.5}, 0.f),
                      83);
  TTS_CONSTEXPR_EQUAL(kumi::inner_product(
                        kumi::record{"a"_id = 2, "b"_id = 4, "c"_id = 8},
                        kumi::record{"a"_id = 2.5, "b"_id = 4.5, "c"_id = 7.5}, 1ULL,
                        [](auto a, auto b) { return a * b; }, [](auto a, auto b) { return a + b; }),
                      592.875);
};

TTS_CASE("Check kumi::inner_product pairs the fields of records by label")
{
  using namespace kumi::literals;
  constexpr auto bits = kumi::record{"a"_id = 1, "b"_id = 0, "c"_id = 1, "d"_id = 0, "e"_id = 0, "f"_id = 1};
  constexpr auto base = kumi::record{"f"_id = 32, "e"_id = 16, "d"_id = 8, "c"_id = 4, "b"_id = 2, "a"_id = 1};

  TTS_CONSTEXPR_EQUAL(kumi::inner_product(bits, base, 0), 37);
  TTS_CONSTEXPR_EQUAL(kumi::inner_product(base, bits, 0), 37);
  TTS_CONSTEXPR_EQUAL(
    kumi::inner_product(bits, base, 0, [](auto a, auto b) { return a + b; }, [](auto a, auto b) { return a * b; }), 37);
};
