//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm/scan.hpp>
#include <tts/tts.hpp>

enum Direction
{
  left,
  right
};

template<Direction d> struct sizeof_monoid
{
  template<typename T1, typename T2> constexpr auto operator()([[maybe_unused]] T1&& a, [[maybe_unused]] T2&& b)
  {
    if constexpr (d == Direction::left) return sizeof(b);
    else return sizeof(a);
  }

  static constexpr std::size_t identity = 0;
};

template<Direction d> struct acc_monoid
{
  template<typename T1, typename T2> constexpr auto operator()(T1&& a, T2&& b)
  {
    if constexpr (d == Direction::left) return a + sizeof(b);
    else return b + sizeof(a);
  }

  static constexpr std::size_t identity = 0;
};

TTS_CASE("Check result::inclusive_scan_right/inclusive_scan_left<...> behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;

  using right_func_t = acc_monoid<Direction::right>;
  using left_func_t = acc_monoid<Direction::left>;

  TTS_TYPE_IS((kumi::result::inclusive_scan_right_t<right_func_t, kumi::tuple<char, short, int, double>, int>),
              res_tuple);
  TTS_TYPE_IS((kumi::result::inclusive_scan_left_t<left_func_t, kumi::tuple<char, short, int, double>, int>),
              res_tuple);

  TTS_TYPE_IS((kumi::result::inclusive_scan_right_t<right_func_t, kumi::tuple<char, short, int, double>>), res_tuple);
  TTS_TYPE_IS((kumi::result::inclusive_scan_left_t<left_func_t, kumi::tuple<char, short, int, double>>), res_tuple);

  TTS_TYPE_IS((kumi::result::exclusive_scan_right_t<right_func_t, kumi::tuple<char, short, int, double>, std::size_t>),
              res_tuple);
  TTS_TYPE_IS((kumi::result::exclusive_scan_left_t<left_func_t, kumi::tuple<char, short, int, double>, std::size_t>),
              res_tuple);

  TTS_TYPE_IS((kumi::result::exclusive_scan_right_t<right_func_t, kumi::tuple<char, short, int, double>>), res_tuple);
  TTS_TYPE_IS((kumi::result::exclusive_scan_left_t<left_func_t, kumi::tuple<char, short, int, double>>), res_tuple);
};

TTS_CASE("Check kumi::inclusive_scan_right behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  auto empty = kumi::inclusive_scan_right([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, kumi::tuple{});

  auto sizeof_init = kumi::inclusive_scan_right([](auto m, auto) { return sizeof(m); }, t, 0);

  auto sizeof_raw = kumi::inclusive_scan_right(sizeof_monoid<Direction::right>{}, t);

  auto accumulated_init = kumi::inclusive_scan_right([](auto m, auto acc) { return acc + sizeof(m); }, t, 0);

  auto accumulated_raw = kumi::inclusive_scan_right(acc_monoid<Direction::right>{}, t);

  TTS_EQUAL(sizeof_init, (res_tuple{8, 4, 2, 1}));
  TTS_EQUAL(sizeof_raw, (res_tuple{8, 4, 2, 1}));

  TTS_EQUAL(accumulated_init, (res_tuple{15, 7, 3, 1}));
  TTS_EQUAL(accumulated_raw, (res_tuple{15, 7, 3, 1}));
};

TTS_CASE("Check tuple::inclusive_scan_right constexpr behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;

  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::inclusive_scan_right([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::tuple{});

  constexpr auto accumulated = kumi::inclusive_scan_right([](auto m, auto) { return sizeof(m); }, t, 0);

  TTS_CONSTEXPR_EQUAL(accumulated, (res_tuple{8, 4, 2, 1}));
};

TTS_CASE("Check kumi::exclusive_scan_right behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  auto empty = kumi::exclusive_scan_right([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, kumi::tuple{});

  auto sizeof_init = kumi::exclusive_scan_right([](auto m, auto) { return sizeof(m); }, t, std::size_t{0});

  auto sizeof_raw = kumi::exclusive_scan_right(sizeof_monoid<Direction::right>{}, t);

  auto accumulated_init =
    kumi::exclusive_scan_right([](auto m, auto acc) { return acc + sizeof(m); }, t, std::size_t{0});

  auto accumulated_raw = kumi::exclusive_scan_right(acc_monoid<Direction::right>{}, t);

  TTS_EQUAL(sizeof_init, (res_tuple{4, 2, 1, 0}));
  TTS_EQUAL(sizeof_raw, (res_tuple{4, 2, 1, 0}));

  TTS_EQUAL(accumulated_init, (res_tuple{7, 3, 1, 0}));
  TTS_EQUAL(accumulated_raw, (res_tuple{7, 3, 1, 0}));
};

TTS_CASE("Check tuple::exclusive_scan_right constexpr behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;

  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::exclusive_scan_right([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::tuple{});

  constexpr auto accumulated = kumi::exclusive_scan_right([](auto m, auto) { return sizeof(m); }, t, std::size_t{0});

  TTS_CONSTEXPR_EQUAL(accumulated, (res_tuple{4, 2, 1, 0}));
};

TTS_CASE("Check kumi::inclusive_scan_left behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  auto empty = kumi::inclusive_scan_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, kumi::tuple{});

  auto sizeof_init = kumi::inclusive_scan_left([](auto, auto m) { return sizeof(m); }, t, 0);

  auto sizeof_raw = kumi::inclusive_scan_left(sizeof_monoid<Direction::left>{}, t);

  auto accumulated_init = kumi::inclusive_scan_left([](auto acc, auto m) { return acc + sizeof(m); }, t, 0);

  auto accumulated_raw = kumi::inclusive_scan_left(acc_monoid<Direction::left>{}, t);

  TTS_EQUAL(sizeof_init, (res_tuple{8, 4, 2, 1}));
  TTS_EQUAL(sizeof_raw, (res_tuple{8, 4, 2, 1}));

  TTS_EQUAL(accumulated_init, (res_tuple{8, 12, 14, 15}));
  TTS_EQUAL(accumulated_raw, (res_tuple{8, 12, 14, 15}));
};

TTS_CASE("Check tuple::inclusive_scan_left constexpr behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;

  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::inclusive_scan_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::tuple{});

  constexpr auto accumulated = kumi::inclusive_scan_left([](auto, auto m) { return sizeof(m); }, t, 0);

  TTS_CONSTEXPR_EQUAL(accumulated, (res_tuple{8, 4, 2, 1}));
};

TTS_CASE("Check kumi::exclusive_scan_left behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;
  auto t = kumi::tuple{2., 1, short{55}, 'z'};

  auto empty = kumi::exclusive_scan_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_EQUAL(empty, kumi::tuple{});

  auto sizeof_init = kumi::exclusive_scan_left([](auto, auto m) { return sizeof(m); }, t, std::size_t{0});

  auto sizeof_raw = kumi::exclusive_scan_left(sizeof_monoid<Direction::left>{}, t);

  auto accumulated_init =
    kumi::exclusive_scan_left([](auto acc, auto m) { return acc + sizeof(m); }, t, std::size_t{0});

  auto accumulated_raw = kumi::exclusive_scan_left(acc_monoid<Direction::left>{}, t);

  TTS_EQUAL(sizeof_init, (res_tuple{0, 8, 4, 2}));
  TTS_EQUAL(sizeof_raw, (res_tuple{0, 8, 4, 2}));

  TTS_EQUAL(accumulated_init, (res_tuple{0, 8, 12, 14}));
  TTS_EQUAL(accumulated_raw, (res_tuple{0, 8, 12, 14}));
};

TTS_CASE("Check tuple::exclusive_scan_left constexpr behavior")
{
  using res_tuple = kumi::tuple<std::size_t, std::size_t, std::size_t, std::size_t>;

  constexpr auto t = kumi::tuple{2., 1, short{55}, 'z'};

  constexpr auto empty = kumi::exclusive_scan_left([](auto acc, auto) { return acc; }, kumi::tuple{}, 42);
  TTS_CONSTEXPR_EQUAL(empty, kumi::tuple{});

  constexpr auto accumulated = kumi::exclusive_scan_left([](auto, auto m) { return sizeof(m); }, t, std::size_t{0});

  TTS_CONSTEXPR_EQUAL(accumulated, (res_tuple{0, 8, 4, 2}));
};

TTS_CASE("Check scans of one element with a kumi::tuple as initial value")
{
  auto first = [](auto acc, auto) { return acc; };
  auto last = [](auto, auto acc) { return acc; };
  auto init = kumi::tuple{0, 0};

  TTS_TYPE_IS(decltype(kumi::inclusive_scan_left(first, kumi::tuple{1}, init)), (kumi::tuple<kumi::tuple<int, int>>));
  TTS_TYPE_IS(decltype(kumi::exclusive_scan_left(first, kumi::tuple{1}, init)), (kumi::tuple<kumi::tuple<int, int>>));
  TTS_TYPE_IS(decltype(kumi::inclusive_scan_right(last, kumi::tuple{1}, init)), (kumi::tuple<kumi::tuple<int, int>>));
  TTS_TYPE_IS(decltype(kumi::exclusive_scan_right(last, kumi::tuple{1}, init)), (kumi::tuple<kumi::tuple<int, int>>));
  TTS_EQUAL(kumi::inclusive_scan_left(first, kumi::tuple{1}, init), (kumi::tuple<kumi::tuple<int, int>>{init}));
  TTS_EQUAL(kumi::inclusive_scan_right(last, kumi::tuple{1}, init), (kumi::tuple<kumi::tuple<int, int>>{init}));
};

TTS_CASE("Check scans whose accumulation changes type along the elements")
{
  auto add = [](auto a, auto b) { return a + b; };
  auto t = kumi::tuple{1, 2.f, 3.};
  auto u = kumi::tuple{3., 2.f, 1};

  auto inclusive_left = kumi::inclusive_scan_left(add, t, 0);
  auto exclusive_left = kumi::exclusive_scan_left(add, t, 0);
  auto inclusive_right = kumi::inclusive_scan_right(add, u, 0);
  auto exclusive_right = kumi::exclusive_scan_right(add, u, 0);

  TTS_TYPE_IS(decltype(inclusive_left), (kumi::tuple<int, float, double>));
  TTS_TYPE_IS(decltype(exclusive_left), (kumi::tuple<int, int, float>));
  TTS_TYPE_IS(decltype(inclusive_right), (kumi::tuple<double, float, int>));
  TTS_TYPE_IS(decltype(exclusive_right), (kumi::tuple<float, int, int>));

  TTS_EQUAL(inclusive_left, (kumi::tuple{1, 3.f, 6.}));
  TTS_EQUAL(exclusive_left, (kumi::tuple{0, 1, 3.f}));
  TTS_EQUAL(inclusive_right, (kumi::tuple{6., 3.f, 1}));
  TTS_EQUAL(exclusive_right, (kumi::tuple{3.f, 1, 0}));
};

struct pinned
{
  constexpr explicit pinned(int v) : value{v} {}

  pinned(pinned const&) = delete;
  pinned& operator=(pinned const&) = delete;

  int value;
};

TTS_CASE("Check scans of elements without a copy constructor")
{
  auto left = [](int acc, pinned const& p) { return acc + p.value; };
  auto right = [](pinned const& p, int acc) { return acc + p.value; };
  auto t = kumi::tuple<pinned, pinned, pinned>{pinned{1}, pinned{2}, pinned{3}};

  TTS_EQUAL(kumi::inclusive_scan_left(left, t, 0), (kumi::tuple{1, 3, 6}));
  TTS_EQUAL(kumi::exclusive_scan_left(left, t, 0), (kumi::tuple{0, 1, 3}));
  TTS_EQUAL(kumi::inclusive_scan_right(right, t, 0), (kumi::tuple{6, 5, 3}));
  TTS_EQUAL(kumi::exclusive_scan_right(right, t, 0), (kumi::tuple{5, 3, 0}));
};

TTS_CASE("Check scans with kumi::function::bit_and on integers")
{
  constexpr auto t = kumi::tuple{6, 3UL, short{7}};

  TTS_CONSTEXPR_EQUAL(kumi::inclusive_scan_left(kumi::function::bit_and, t), (kumi::tuple{6, 2UL, 2UL}));
  TTS_CONSTEXPR_EQUAL(kumi::inclusive_scan_right(kumi::function::bit_and, t), (kumi::tuple{2UL, 3UL, 7}));
};
