//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/fold.hpp>
#include <tts/tts.hpp>

#include <array>
#include <vector>

TTS_CASE("Check result::fold_right/fold_left<...> behavior")
{
  [[maybe_unused]] auto func = [](auto a, auto m) { return a + sizeof(m); };
  using func_t = decltype(func);

  TTS_TYPE_IS((kumi::result::fold_right_t<func_t, kumi::tuple<char, short, int, double>, int>), std::size_t);
  TTS_TYPE_IS((kumi::result::fold_left_t<func_t, kumi::tuple<char, short, int, double>, int>), std::size_t);

  TTS_TYPE_IS((kumi::result::fold_right_t<func_t, kumi::tuple<char, short, int, double>>), std::size_t);
  TTS_TYPE_IS((kumi::result::fold_left_t<func_t, kumi::tuple<char, short, int, double>>), std::size_t);
};

TTS_CASE("Check tuple::fold_right behavior")
{
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  std::vector<int> output;

  auto empty = kumi::fold_right([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, 42);

  auto accumulated = kumi::fold_right(
    [](auto m, auto acc) {
      acc.push_back(sizeof(m));
      return acc;
    },
    t, output);

  TTS_EQUAL(accumulated, (std::vector<int>{1, 2, 4, 8}));
};

TTS_CASE("Check tuple::fold_right constexpr behavior")
{
  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::fold_right([](auto, auto acc) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, 42);

  constexpr auto accumulated = kumi::fold_right(
    []<std::size_t N>(auto m, std::array<int, N> acc) {
      if constexpr (N == 0)
      {
        std::array<int, 1> res{sizeof(m)};
        return res;
      }
      else
      {
        std::array<int, N + 1> res;
        for (std::size_t i = 0; i < N; ++i) res[i] = acc[i];
        res[N] = sizeof(m);
        return res;
      }
    },
    t, std::array<int, 0>{});

  TTS_CONSTEXPR_EQUAL(accumulated, (std::array<int, 4>{1, 2, 4, 8}));
};

TTS_CASE("Check tuple::fold_left behavior")
{
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  auto empty = kumi::fold_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, 42);

  std::vector<int> output;

  auto accumulated = kumi::fold_left(
    [](auto acc, auto m) {
      acc.push_back(sizeof(m));
      return acc;
    },
    t, output);

  TTS_EQUAL(accumulated, (std::vector<int>{8, 4, 2, 1}));
};

TTS_CASE("Check tuple::fold_left constexpr behavior")
{
  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::fold_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, 42);

  constexpr auto accumulated = kumi::fold_left(
    []<std::size_t N>(std::array<int, N> acc, auto m) {
      if constexpr (N == 0)
      {
        std::array<int, 1> res{sizeof(m)};
        return res;
      }
      else
      {
        std::array<int, N + 1> res;
        for (std::size_t i = 0; i < N; ++i) res[i] = acc[i];
        res[N] = sizeof(m);
        return res;
      }
    },
    t, std::array<int, 0>{});

  TTS_CONSTEXPR_EQUAL(accumulated, (std::array<int, 4>{8, 4, 2, 1}));
};

struct pinned
{
  constexpr explicit pinned(int v) : value{v} {}

  pinned(pinned const&) = delete;
  pinned& operator=(pinned const&) = delete;

  int value;
};

TTS_CASE("Check folds of elements without a copy constructor")
{
  auto t = kumi::tuple<pinned, pinned, pinned>{pinned{1}, pinned{2}, pinned{3}};

  TTS_EQUAL(kumi::fold_left([](int acc, pinned const& p) { return 10 * acc + p.value; }, t, 0), 123);
  TTS_EQUAL(kumi::fold_right([](pinned const& p, int acc) { return 10 * acc + p.value; }, t, 0), 321);
};

struct shifter
{
  template<typename T> constexpr shifter operator<<(T&&) const { return {0}; }

  template<typename T> friend constexpr shifter operator>>(T&&, shifter const&) { return {0}; }

  int value;
};

TTS_CASE("Check folds of elements with their own shift operators")
{
  auto const t = kumi::tuple{shifter{1}, shifter{2}, shifter{3}};

  TTS_EQUAL(kumi::fold_left([](int acc, shifter const& s) { return 10 * acc + s.value; }, t, 0), 123);
  TTS_EQUAL(kumi::fold_right([](shifter const& s, int acc) { return 10 * acc + s.value; }, t, 0), 321);
};

TTS_CASE("Check tuple::fold_right without an initial value starts from the last element")
{
  constexpr auto minus = [](auto e, auto acc) { return e - acc; };

  TTS_CONSTEXPR_EQUAL(kumi::fold_right(minus, kumi::tuple{1, 2, 3}), 1 - (2 - 3));
  TTS_CONSTEXPR_EQUAL(kumi::fold_right(minus, kumi::tuple{10, 4, 3, 2}), 10 - (4 - (3 - 2)));
  TTS_CONSTEXPR_EQUAL(kumi::fold_right(minus, kumi::tuple{1, 2}, 3), kumi::fold_right(minus, kumi::tuple{1, 2, 3}));
};
