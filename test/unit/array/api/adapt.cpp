//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/array.hpp>
#include <kumi/algorithm.hpp>
#include <kumi/operator.hpp>
#include <tts/tts.hpp>
#include <array>
#include <concepts>
#include "test.hpp"

struct point
{
  float x;
  float y;
  using value_type = float;
};

template<> struct std::tuple_size<point> : std::integral_constant<std::size_t, 2>
{
};

template<std::size_t I> struct std::tuple_element<I, point>
{
  using type = float;
};

template<std::size_t I> constexpr float& get(point& p) noexcept
{
  if constexpr (I == 0) return p.x;
  else return p.y;
}

template<std::size_t I> constexpr float const& get(point const& p) noexcept
{
  if constexpr (I == 0) return p.x;
  else return p.y;
}

template<std::size_t I> constexpr float&& get(point&& p) noexcept
{
  if constexpr (I == 0) return KUMI_MOVE(p).x;
  else return KUMI_MOVE(p).y;
}

template<std::size_t I> constexpr float const&& get(point const&& p) noexcept
{
  if constexpr (I == 0) return KUMI_MOVE(p).x;
  else return KUMI_MOVE(p).y;
}

template<> struct kumi::builder<point>
{
  using type = point;

  template<std::floating_point... Us>
  requires(sizeof...(Us) == 2)
  using to = point;

  static constexpr auto make(float x, float y) { return point{x, y}; }

  static constexpr auto build(float x, float y) { return point{x, y}; }
};

template<> struct kumi::builder<std::array<float, 2>>
{
  using type = std::array<float, 2>;

  template<typename... Us> using to = std::array<float, 2>;

  static constexpr auto make(float x, float y) { return std::array<float, 2>{x, y}; }

  static constexpr auto build(float x, float y) { return std::array<float, 2>{x, y}; }
};

TTS_CASE("Check arrays model kumi::concepts::product_type concept")
{
  TTS_EXPECT((kumi::concepts::product_type<kumi::array<int, 4>>));
  TTS_EXPECT((kumi::concepts::product_type<std::array<int, 4>>));
  TTS_EXPECT((kumi::concepts::homogeneous_product_type<kumi::array<float, 3>>));
};

TTS_CASE("Check arrays behave like a product_type")
{
  auto r = kumi::apply([](auto... x) { return (x + ...); }, kumi::array{1, 2, 5, 4});
  TTS_EQUAL(r, 12);

  auto zz = kumi::zip(kumi::array{1, 2, 3}, kumi::array{4, 5, 6});
  auto zz_expected = kumi::tuple{kumi::array{1, 4}, kumi::array{2, 5}, kumi::array{3, 6}};
  TTS_EQUAL(zz, zz_expected);

  auto cc = kumi::cat(kumi::array{1, 2, 3}, kumi::array{4, 5, 6});
  TTS_EQUAL(cc, (kumi::array{1, 2, 3, 4, 5, 6}));
};

TTS_CASE("Check adapted external type behave like a product_type")
{
  auto r = kumi::apply([](auto... x) { return (x + ...); }, std::array{1, 2, 5, 4});
  TTS_EQUAL(r, 12);

  auto zz = kumi::zip(std::array{1, 2, 3}, std::array{4, 5, 6});
  auto zz_expected = kumi::tuple{kumi::array{1, 4}, kumi::array{2, 5}, kumi::array{3, 6}};
  TTS_EQUAL(zz, zz_expected);

  auto cc = kumi::cat(std::array{1, 2, 3}, std::array{4, 5, 6});
  TTS_EQUAL(cc, (kumi::array{1, 2, 3, 4, 5, 6}));
};

TTS_CASE("Check algorithms build a kumi::array from arrays of references or of const elements")
{
  auto values = kumi::array{1, 2, 3};
  auto refs = kumi::to_ref(values);
  kumi::array<int const, 3> constants = {1, 2, 3};
  auto id = [](auto x) { return x; };

  TTS_TYPE_IS(decltype(kumi::map(id, refs)), (kumi::array<int, 3>));
  TTS_TYPE_IS(decltype(kumi::map(id, constants)), (kumi::array<int, 3>));
  TTS_TYPE_IS(decltype(kumi::windows<2>(refs)), (kumi::array<kumi::array<int&, 2>, 2>));
  TTS_TYPE_IS(decltype(kumi::reverse(refs)), (kumi::array<int&, 3>));
  TTS_EQUAL(kumi::map(id, refs), values);
  TTS_EQUAL(kumi::map(id, constants), values);
};

TTS_CASE("Check algorithms on a power type with its own builder")
{
  auto zipped = kumi::zip(point{1, 2}, point{3, 4});
  auto scanned = kumi::inclusive_scan_left(kumi::function::plus, point{1, 2});
  auto filled = kumi::fill<2>(1.f, kumi::as<point>{});

  TTS_TYPE_IS(decltype(zipped), (kumi::tuple<point, point>));
  TTS_TYPE_IS(decltype(kumi::map([](auto x) { return x; }, get<0>(zipped))), point);
  TTS_TYPE_IS(decltype(scanned), point);
  TTS_TYPE_IS(decltype(filled), point);
  TTS_EQUAL(get<0>(zipped).x, 1.f);
  TTS_EQUAL(get<0>(zipped).y, 3.f);
  TTS_EQUAL(get<1>(zipped).x, 2.f);
  TTS_EQUAL(get<1>(zipped).y, 4.f);
  TTS_EQUAL(scanned.x, 1.f);
  TTS_EQUAL(scanned.y, 3.f);
  TTS_EQUAL(filled.y, 1.f);
};

TTS_CASE("Check algorithms on a power type whose builder refuses the result")
{
  auto pushed = kumi::push_back(point{1, 2}, 3.f);
  auto popped = kumi::pop_front(point{1, 2});
  auto widened = kumi::member_cast<double>(point{1, 2});
  auto windowed = kumi::windows<2>(point{1, 2});
  auto extended = kumi::fill<3>(1.f, kumi::as<point>{});

  TTS_TYPE_IS(decltype(pushed), (kumi::array<float, 3>));
  TTS_TYPE_IS(decltype(popped), (kumi::array<float, 1>));
  TTS_TYPE_IS(decltype(widened), (kumi::array<double, 2>));
  TTS_TYPE_IS(decltype(windowed), (kumi::array<point, 1>));
  TTS_TYPE_IS(decltype(extended), (kumi::array<float, 3>));
  TTS_EQUAL(pushed, (kumi::array{1.f, 2.f, 3.f}));
  TTS_EQUAL(popped, (kumi::array{2.f}));
  TTS_EQUAL(widened, (kumi::array{1., 2.}));
  TTS_EQUAL(get<0>(windowed).y, 2.f);
  TTS_EQUAL(extended, (kumi::array{1.f, 1.f, 1.f}));
};

TTS_CASE("Check algorithms on a power type whose builder takes any components")
{
  auto popped = kumi::pop_front(std::array<float, 2>{1, 2});
  auto reversed = kumi::reverse(std::array<float, 2>{1, 2});

  TTS_TYPE_IS(decltype(popped), (kumi::array<float, 1>));
  TTS_TYPE_IS(decltype(reversed), (std::array<float, 2>));
  TTS_EQUAL(popped, (kumi::array{2.f}));
  TTS_EQUAL(reversed, (std::array{2.f, 1.f}));
};

TTS_CASE("Check element-wise operators on lvalues of a power type with its own builder")
{
  using namespace kumi::elementwise;
  point p{1, 2};
  point const q{3, 4};

  TTS_TYPE_IS(decltype(-point{1, 2}), point);
  TTS_TYPE_IS(decltype(-p), point);
  TTS_TYPE_IS(decltype(-q), point);
  TTS_TYPE_IS(decltype(p + q), point);
  TTS_TYPE_IS(decltype(q - p), point);
  TTS_EQUAL((p + q).x, 4.f);
  TTS_EQUAL((-q).y, -4.f);
};
