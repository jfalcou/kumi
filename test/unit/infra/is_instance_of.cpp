//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <tts/tts.hpp>
#include <kumi/kumi.hpp>
#include <array>

TTS_CASE("Check kumi::is_instance_of_v on templates of a type and a value")
{
  TTS_CONSTEXPR_EXPECT((kumi::is_instance_of_v<kumi::array<int, 3>, kumi::array<double, 4>>));
  TTS_CONSTEXPR_EXPECT((kumi::is_instance_of_v<std::array<int, 3>, std::array<double, 4>>));
  TTS_CONSTEXPR_EXPECT_NOT((kumi::is_instance_of_v<std::array<int, 3>, kumi::array<int, 3>>));
  TTS_CONSTEXPR_EXPECT_NOT((kumi::is_instance_of_v<kumi::array<int, 3>, kumi::tuple<int, int, int>>));
  TTS_CONSTEXPR_EXPECT((kumi::is_instance_of_v<kumi::tuple<int>, kumi::tuple<double, char>>));
};

TTS_CASE("Check kumi::common_product_type on instances of one template of a type and a value")
{
  TTS_TYPE_IS((kumi::common_product_type_t<kumi::array<int, 3>, kumi::array<double, 3>>), (kumi::array<int, 3>));
  TTS_TYPE_IS((kumi::common_product_type_t<std::array<int, 3>, std::array<double, 3>>), (std::array<int, 3>));
  TTS_TYPE_IS((kumi::common_product_type_t<kumi::tuple<int>, kumi::tuple<double>>), (kumi::tuple<int>));
};
