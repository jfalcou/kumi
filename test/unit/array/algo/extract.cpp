//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/array.hpp>
#include <kumi/algorithm/extract.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

TTS_CASE("Check result::extract<Array, I...> behavior on arrays")
{
  using T = kumi::array<int, 4>;
  TTS_TYPE_IS((kumi::result::extract_t<T, 0>), T);
  TTS_TYPE_IS((kumi::result::extract_t<T, 1>), (kumi::array<int, 3>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 1, 3>), (kumi::array<int, 2>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 0, 4>), T);
  TTS_TYPE_IS((kumi::result::extract_t<T, 0, 4, 2>), (kumi::array<int, 2>));
  TTS_TYPE_IS((kumi::result::extract_t<T, 1, 4, 2>), (kumi::array<int, 2>));
};

TTS_CASE("Check array::extract behavior")
{
  using namespace kumi::literals;
  kumi::array t = {1, 2, 3, 4};
  TTS_EQUAL((kumi::extract(t, 0_c)), (kumi::array{1, 2, 3, 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 4_c)), (kumi::array{1, 2, 3, 4}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::array{1, 2, 3}));
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::array{1, 2}));
  TTS_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::array{1});
  TTS_EQUAL((kumi::extract(t, 0_c, 0_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 1_c)), (kumi::array{2, 3, 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::array{2, 3, 4}));
  TTS_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::array{2, 3}));
  TTS_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::array{2});
  TTS_EQUAL((kumi::extract(t, 1_c, 1_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 2_c)), (kumi::array{3, 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 4_c)), (kumi::array{3, 4}));
  TTS_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::array{3}));
  TTS_EQUAL((kumi::extract(t, 2_c, 2_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 3_c)), kumi::array{4});
  TTS_EQUAL((kumi::extract(t, 3_c, 4_c)), kumi::array{4});
  TTS_EQUAL((kumi::extract(t, 3_c, 3_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 4_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 4_c, 4_c)), (kumi::array<int, 0>{}));
  TTS_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::array{1, 3}));
  TTS_EQUAL((kumi::extract(t, 0_c, 3_c, 3_c)), kumi::array{1});
  TTS_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::array{1, 2}));
  TTS_EQUAL((kumi::extract(std::move(t), 0_c)), (kumi::array{1, 2, 3, 4}));
  kumi::array t2 = {3, 4, 5};
  TTS_EXPECT_COMPILES(t2, { kumi::extract(std::move(t2), 0_c); });
};

TTS_CASE("Check array::extract constexpr behavior")
{
  using namespace kumi::literals;
  constexpr kumi::array t = {1, 2, 3, 4};
  TTS_CONSTEXPR_EQUAL(kumi::extract(t, 0_c), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 4_c)), t);
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 3_c)), (kumi::array{1, 2, 3}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 2_c)), (kumi::array{1, 2}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 1_c)), kumi::array{1});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 0_c)), (kumi::array<int, 0>{}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c)), (kumi::array{2, 3, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 4_c)), (kumi::array{2, 3, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 3_c)), (kumi::array{2, 3}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 1_c, 2_c)), kumi::array{2});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c)), (kumi::array{3, 4}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 2_c, 3_c)), (kumi::array{3}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 3_c)), kumi::array{4});
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 4_c)), (kumi::array<int, 0>{}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 4_c, 2_c)), (kumi::array{1, 3}));
  TTS_CONSTEXPR_EQUAL((kumi::extract(t, 0_c, 2_c, 1_c)), (kumi::array{1, 2}));
};
