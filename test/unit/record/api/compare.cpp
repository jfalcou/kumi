//==================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <tts/tts.hpp>

TTS_CASE("== and != compare the fields of two records by identifier")
{
  using namespace kumi::literals;

  constexpr auto r = kumi::record{"a"_id = 1, "b"_id = 2.5};

  TTS_CONSTEXPR_EXPECT((r == kumi::record{"b"_id = 2.5, "a"_id = 1}));
  TTS_CONSTEXPR_EXPECT((r != kumi::record{"b"_id = 2.5, "a"_id = 2}));
};

TTS_CASE("== and != are not defined on two records with different identifiers")
{
  using namespace kumi::literals;

  constexpr auto empty = kumi::record{};
  constexpr auto ab = kumi::record{"a"_id = 1, "b"_id = 2};
  constexpr auto ac = kumi::record{"a"_id = 1, "c"_id = 2};
  constexpr auto abc = kumi::record{"a"_id = 1, "b"_id = 2, "c"_id = 3};
  constexpr auto nested_ab = kumi::record{"r"_id = ab};
  constexpr auto nested_abc = kumi::record{"r"_id = abc};

  TTS_EXPECT_NOT_COMPILES(abc, ab, { abc == ab; });
  TTS_EXPECT_NOT_COMPILES(ab, abc, { ab == abc; });
  TTS_EXPECT_NOT_COMPILES(ab, ac, { ab == ac; });
  TTS_EXPECT_NOT_COMPILES(ab, empty, { ab == empty; });
  TTS_EXPECT_NOT_COMPILES(empty, ab, { empty == ab; });
  TTS_EXPECT_NOT_COMPILES(nested_abc, nested_ab, { nested_abc == nested_ab; });

  TTS_EXPECT_NOT_COMPILES(abc, ab, { abc != ab; });
  TTS_EXPECT_NOT_COMPILES(ab, abc, { ab != abc; });
  TTS_EXPECT_NOT_COMPILES(ab, ac, { ab != ac; });
  TTS_EXPECT_NOT_COMPILES(ab, empty, { ab != empty; });
};
