//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/functional/bind.hpp>
#include <type_traits>
#include <tts/tts.hpp>

struct concat
{
  constexpr int operator()(auto... vs) const
  {
    int digits = 0;
    ((digits = 10 * digits + vs()), ...);
    return digits;
  }
};

template<int N> using digit = std::integral_constant<int, N>;

TTS_CASE("Check kumi::bind_front and kumi::bind_back order of the arguments")
{
  TTS_EQUAL(kumi::bind_front(concat{}, digit<1>{}, digit<2>{})(digit<3>{}), 123);
  TTS_EQUAL(kumi::bind_back(concat{}, digit<1>{}, digit<2>{})(digit<3>{}), 312);
};

TTS_CASE("Check a binding bound to the callable it already binds")
{
  auto front = kumi::bind_front(concat{}, digit<1>{});
  auto back = kumi::bind_back(concat{}, digit<2>{});

  TTS_EQUAL(kumi::bind_front(concat{}, front, digit<3>{})(), 13);
  TTS_EQUAL(kumi::bind_back(concat{}, back, digit<3>{})(), 23);
};

TTS_CASE("Check a binding bound again with the arguments it already binds")
{
  auto front = kumi::bind_front(concat{}, digit<1>{});
  auto back = kumi::bind_back(concat{}, digit<2>{});

  TTS_EQUAL(kumi::bind_front(front, digit<1>{})(digit<4>{}), 114);
  TTS_EQUAL(kumi::bind_back(back, digit<2>{})(digit<4>{}), 422);
};
