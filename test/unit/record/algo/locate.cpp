//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/find.hpp>
#include <tts/tts.hpp>

TTS_CASE("kumi locate runtime behavior")
{
  using namespace kumi::literals;

  auto values = kumi::make_record("a"_id = 1, "b"_id = 2.5, "c"_id = -3.6f, "d"_id = 4ULL);

  TTS_EQUAL(kumi::locate(values, kumi::predicate<std::is_pointer>()), 4ULL);
  TTS_EQUAL(kumi::locate(values, [](auto e) { return e < 0; }), 2ULL);
  TTS_EQUAL(kumi::locate(values, kumi::predicate<std::is_unsigned>()), 3ULL);
  TTS_EQUAL(kumi::locate(std::move(values), kumi::predicate<std::is_unsigned>()), 3ULL);
};

TTS_CASE("kumi locate constexpr behavior")
{
  using namespace kumi::literals;
  constexpr auto values = kumi::make_record("a"_id = 1, "b"_id = 2.5, "c"_id = -3.6f, "d"_id = 4ULL);

  TTS_CONSTEXPR_EQUAL(kumi::locate(values, kumi::predicate<std::is_pointer>()), 4ULL);
  TTS_CONSTEXPR_EQUAL(kumi::locate(values, [](auto e) { return e < 0; }), 2ULL);
  TTS_CONSTEXPR_EQUAL(kumi::locate(values, kumi::predicate<std::is_unsigned>()), 3ULL);
};
