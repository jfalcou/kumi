//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <tts/tts.hpp>
#include <kumi/kumi.hpp>
#include <string_view>

TTS_CASE("kumi::version_type compares the major numbers, then the minor numbers")
{
  TTS_CONSTEXPR_EXPECT((kumi::version_type{4, 9} < kumi::version_type{5, 0}));
  TTS_CONSTEXPR_EXPECT((kumi::version_type{5, 0} < kumi::version_type{5, 1}));
  TTS_CONSTEXPR_EXPECT((kumi::version_type{5, 2} == kumi::version_type{5, 2}));
};

TTS_CASE("kumi::version is at least 5.0 and kumi::codename is not empty")
{
  TTS_CONSTEXPR_EXPECT((kumi::version >= kumi::version_type{5, 0}));
  TTS_EXPECT_NOT(std::string_view{kumi::codename}.empty());
};
