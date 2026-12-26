//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/map.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

template<typename T> constexpr auto fun(T const& tuple)
{
  return kumi::map([](auto&& e) { return sizeof(KUMI_FWD(e)); }, tuple);
}

TTS_CASE("Check result::map<F,Tuple...> behavior")
{
  [[maybe_unused]] auto func = [](auto const& m) { return &m; };
  using func_t = decltype(func);

  TTS_TYPE_IS((kumi::result::map_t<func_t, kumi::tuple<char, short, int, double>>),
              (kumi::tuple<char const*, short const*, int const*, double const*>));

  [[maybe_unused]] auto add = [](auto a, auto b) { return a + b; };
  using add_t = decltype(add);

  TTS_TYPE_IS((kumi::result::map_t<add_t, kumi::tuple<char, short, int, double>, kumi::tuple<char, short, int, float>>),
              (kumi::tuple<int, int, int, double>));

  [[maybe_unused]] auto to = [](auto) { return kumi::make_tuple(1); };
  using to_t = decltype(to);
  TTS_TYPE_IS((kumi::result::map_t<to_t, kumi::tuple<int>>), (kumi::tuple<kumi::tuple<int>>));
};

TTS_CASE("Check map(f, {}) behavior")
{
  bool was_run = false;
  [[maybe_unused]] auto s = kumi::map(
    [&](auto m) {
      was_run = true;
      return sizeof(m);
    },
    kumi::tuple{});
  TTS_EQUAL(s.size(), 0ULL);
  TTS_EXPECT_NOT(was_run);
};

TTS_CASE("Check map(f, tuple) behavior")
{{auto t = kumi::tuple{1, 2., 3.4f, '5'};

{
  auto s = kumi::map([](auto m) { return sizeof(m); }, t);

  auto [s0, s1, s2, s3] = s;
  auto m0 = s0;
  auto m1 = s1;
  auto m2 = s2;
  auto m3 = s3;
  TTS_EQUAL(m0, sizeof(int));
  TTS_EQUAL(m1, sizeof(double));
  TTS_EQUAL(m2, sizeof(float));
  TTS_EQUAL(m3, sizeof(char));

  TTS_EQUAL(fun(t), (kumi::tuple{4ull, 8ull, 4ull, 1ull}));
}

{
  auto u = kumi::tuple{2, 3, 4, 5};
  auto s = kumi::map([](auto m, auto n) { return n * sizeof(m); }, t, u);

  auto [s0, s1, s2, s3] = s;
  auto m0 = s0;
  auto m1 = s1;
  auto m2 = s2;
  auto m3 = s3;
  TTS_EQUAL(m0, 2 * sizeof(int));
  TTS_EQUAL(m1, 3 * sizeof(double));
  TTS_EQUAL(m2, 4 * sizeof(float));
  TTS_EQUAL(m3, 5 * sizeof(char));
}
{
  auto t2 = kumi::tuple{1, 2., 3.4f, '5', moveonly{}};
  auto u = kumi::tuple{2, 3, 4, 5, 6};
  auto s = kumi::map([](auto m, auto n) { return n * sizeof(m); }, std::move(t2), std::move(u));

  auto [s0, s1, s2, s3, s4] = s;
  auto m0 = s0;
  auto m1 = s1;
  auto m2 = s2;
  auto m3 = s3;
  auto m4 = s4;
  TTS_EQUAL(m0, 2 * sizeof(int));
  TTS_EQUAL(m1, 3 * sizeof(double));
  TTS_EQUAL(m2, 4 * sizeof(float));
  TTS_EQUAL(m3, 5 * sizeof(char));
  TTS_EQUAL(m4, 6 * sizeof(moveonly));
}
{
  auto tpl = kumi::tuple{1, 2, 3};
  auto tpl2 = kumi::tuple{'x', moveonly{}, 5};
  auto lbd = [](auto&& m0, auto&& ms) { return kumi::make_tuple(KUMI_FWD(m0), KUMI_FWD(ms)); };

  TTS_EXPECT_COMPILES(tpl, tpl2, lbd, { kumi::map(lbd, std::move(tpl2), tpl); });
}
}
}
;

TTS_CASE("Check map(f, tuple) constexpr behavior")
{{constexpr auto t = kumi::tuple{1, 2., 3.4f, '5'};

{
  constexpr auto s = kumi::map([](auto m) { return sizeof(m); }, t);

  TTS_CONSTEXPR_EQUAL(get<0>(s), sizeof(int));
  TTS_CONSTEXPR_EQUAL(get<1>(s), sizeof(double));
  TTS_CONSTEXPR_EQUAL(get<2>(s), sizeof(float));
  TTS_CONSTEXPR_EQUAL(get<3>(s), sizeof(char));

  TTS_EQUAL(fun(t), (kumi::tuple{4ull, 8ull, 4ull, 1ull}));
}

{
  constexpr auto u = kumi::tuple{2, 3, 4, 5};
  constexpr auto s = kumi::map([](auto m, auto n) { return n * sizeof(m); }, t, u);

  TTS_CONSTEXPR_EQUAL(get<0>(s), 2 * sizeof(int));
  TTS_CONSTEXPR_EQUAL(get<1>(s), 3 * sizeof(double));
  TTS_CONSTEXPR_EQUAL(get<2>(s), 4 * sizeof(float));
  TTS_CONSTEXPR_EQUAL(get<3>(s), 5 * sizeof(char));
}
}
}
;
