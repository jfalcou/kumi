//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/extract.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check result::extract<Record, I...> behavior on records")
{
  using int_f = kumi::field<kumi::name<"a">, int>;
  using float_f = kumi::field<kumi::name<"b">, float>;
  using double_f = kumi::field<kumi::name<"c">, double>;
  using char_f = kumi::field<kumi::name<"d">, char>;
  using R = kumi::record<int_f, float_f, double_f, char_f>;

  TTS_TYPE_IS((kumi::result::extract_t<R, 0>), R);
  TTS_TYPE_IS((kumi::result::extract_t<R, 1>), (kumi::record<float_f, double_f, char_f>));
  TTS_TYPE_IS((kumi::result::extract_t<R, 1, 3>), (kumi::record<float_f, double_f>));
  TTS_TYPE_IS((kumi::result::extract_t<R, 0, 4>), R);
  TTS_TYPE_IS((kumi::result::extract_t<R, 0, 4, 2>), (kumi::record<int_f, double_f>));
  TTS_TYPE_IS((kumi::result::extract_t<R, 1, 4, 2>), (kumi::record<float_f, char_f>));
};

TTS_CASE("Check kumi::extract behavior on records")
{
  using namespace kumi::literals;

  kumi::record t = {"a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4};

  TTS_EQUAL((kumi::extract(t, 0_c)), (kumi::record{"a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 4_c)), (kumi::record{"a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::record{"a"_id = '1', "b"_id = 2., "c"_id = 3.f}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::record{"a"_id = '1', "b"_id = 2.}));
  TTS_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::record{"a"_id = '1'});
  TTS_EQUAL((kumi::extract(t, 0_c, 0_c)), kumi::record{});
  TTS_EQUAL((kumi::extract(t, 1_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f}));
  TTS_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::record{"b"_id = 2.});
  TTS_EQUAL((kumi::extract(t, 1_c, 1_c)), kumi::record{});
  TTS_EQUAL((kumi::extract(t, 2_c)), (kumi::record{"c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 4_c)), (kumi::record{"c"_id = 3.f, "d"_id = 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::record{"c"_id = 3.f}));
  TTS_EQUAL((kumi::extract(t, 2_c, 2_c)), kumi::record{});
  TTS_EQUAL((kumi::extract(t, 3_c)), kumi::record{"d"_id = 4});
  TTS_EQUAL((kumi::extract(t, 3_c, 4_c)), kumi::record{"d"_id = 4});
  TTS_EQUAL((kumi::extract(t, 3_c, 3_c)), kumi::record{});
  TTS_EQUAL((kumi::extract(t, 4_c)), kumi::record{});
  TTS_EQUAL((kumi::extract(t, 4_c, 4_c)), kumi::record{});

  TTS_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::record{"a"_id = '1', "c"_id = 3.f}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c, 3_c)), (kumi::record{"a"_id = '1'}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::record{"a"_id = '1', "b"_id = 2.}));
};

TTS_CASE("Check kumi::extract constexpr behavior on records")
{
  using namespace kumi::literals;

  constexpr kumi::record t = {"a"_id = '1', "b"_id = 2., "c"_id = 3.f, "d"_id = 4};

  TTS_CONSTEXPR_EQUAL(kumi::extract(t, 0_c), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 4_c)), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::record{"a"_id = '1', "b"_id = 2., "c"_id = 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::record{"a"_id = '1', "b"_id = 2.}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::record{"a"_id = '1'});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 0_c)), kumi::record{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f, "d"_id = 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::record{"b"_id = 2., "c"_id = 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::record{"b"_id = 2.});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 1_c)), kumi::record{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c)), (kumi::record{"c"_id = 3.f, "d"_id = 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 4_c)), (kumi::record{"c"_id = 3.f, "d"_id = 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::record{"c"_id = 3.f}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 2_c)), kumi::record{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c)), kumi::record{"d"_id = 4});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c, 4_c)), kumi::record{"d"_id = 4});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c, 3_c)), kumi::record{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 4_c)), kumi::record{});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 4_c, 4_c)), kumi::record{});

  TTS_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::record{"a"_id = '1', "c"_id = 3.f}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c, 3_c)), (kumi::record{"a"_id = '1'}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::record{"a"_id = '1', "b"_id = 2.}));
};
