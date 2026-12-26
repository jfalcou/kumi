//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/array.hpp>
#include <kumi/tuple.hpp>
#include <kumi/record.hpp>
#include <kumi/operator/binop.hpp>
#include <kumi/operator/unop.hpp>
#include <kumi/operator/compound.hpp>
#include <tts/tts.hpp>
#include "test.hpp"
#include <string>

TTS_CASE("Check element-wise unary operators on arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::array<int, 3>{1, 2, 3};

  TTS_CONSTEXPR_EQUAL(+a, (kumi::array<int, 3>{1, 2, 3}));
  TTS_CONSTEXPR_EQUAL(-a, (kumi::array<int, 3>{-1, -2, -3}));
  TTS_CONSTEXPR_EQUAL(~a, (kumi::array<int, 3>{~1, ~2, ~3}));
  TTS_CONSTEXPR_EXPECT(noexcept(-a));

  constexpr auto b = kumi::array<bool, 2>{true, false};
  TTS_CONSTEXPR_EQUAL((!b), (kumi::array<bool, 2>{false, true}));

  constexpr auto c = kumi::array<unsigned char, 2>{3, 5};
  // `~` promotes small integral types to int, exactly as on the underlying elements.
  TTS_TYPE_IS(decltype(~c), (kumi::array<int, 2>));
  TTS_CONSTEXPR_EQUAL(~c, (kumi::array<int, 2>{-4, -6}));
};

TTS_CASE("Element-wise binary arithmetic operators on arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::make_array(1, 2, 3);
  constexpr auto b = kumi::make_array(10, 20, 30);

  TTS_TYPE_IS(decltype(a + b), (kumi::array<int, 3>));
  TTS_CONSTEXPR_EQUAL((a + b), (kumi::array<int, 3>{11, 22, 33}));
  TTS_CONSTEXPR_EQUAL((a - b), (kumi::array<int, 3>{-9, -18, -27}));
  TTS_CONSTEXPR_EQUAL((a * b), (kumi::array<int, 3>{10, 40, 90}));
  TTS_CONSTEXPR_EQUAL((b / a), (kumi::array<int, 3>{10, 10, 10}));
  TTS_CONSTEXPR_EQUAL((kumi::array<int, 3>{10, 20, 30} % kumi::array<int, 3>{3, 7, 11}),
                      (kumi::array<int, 3>{1, 6, 8}));
};

TTS_CASE("Element-wise binary bitwise and shift operators on arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::array<int, 3>{1, 2, 3};
  constexpr auto b = kumi::array<int, 3>{8, 16, 24};

  TTS_CONSTEXPR_EQUAL((a << b), (kumi::array<int, 3>{256, 131072, 50331648}));
  TTS_CONSTEXPR_EQUAL((b >> a), (kumi::array<int, 3>{4, 4, 3}));

  // Overlapping bits so that `&`, `|` and `^` all yield distinct results.
  constexpr auto c = kumi::array<int, 3>{3, 6, 5};
  TTS_CONSTEXPR_EQUAL((a & c), (kumi::array<int, 3>{1, 2, 1}));
  TTS_CONSTEXPR_EQUAL((a | c), (kumi::array<int, 3>{3, 6, 7}));
  TTS_CONSTEXPR_EQUAL((a ^ c), (kumi::array<int, 3>{2, 4, 6}));
};

TTS_CASE("Element-wise binary logical operators on arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::array<bool, 3>{true, false, false};
  constexpr auto b = kumi::array<bool, 3>{true, true, false};

  TTS_CONSTEXPR_EQUAL((a && b), (kumi::array<bool, 3>{true, false, false}));
  TTS_CONSTEXPR_EQUAL((a || b), (kumi::array<bool, 3>{true, true, false}));
};

TTS_CASE("Element-wise operators promote element types on arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::array<int, 3>{1, 2, 3};
  constexpr auto b = kumi::array<short, 3>{10, 20, 30};

  TTS_TYPE_IS(decltype(a + b), (kumi::array<int, 3>));
  TTS_CONSTEXPR_EQUAL((a + b), (kumi::array<int, 3>{11, 22, 33}));

  constexpr auto f = kumi::array<int, 3>{1, 2, 3};
  constexpr auto d = kumi::array<double, 3>{1.5, 2.5, 3.5};
  TTS_TYPE_IS(decltype(f + d), (kumi::array<double, 3>));
};

TTS_CASE("Element-wise operators on empty arrays")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::array<int, 0>{};
  constexpr auto b = kumi::array<int, 0>{};

  TTS_TYPE_IS(decltype(a + b), (kumi::array<>));
  TTS_CONSTEXPR_EXPECT((a + b) == kumi::array<>{});
  TTS_CONSTEXPR_EXPECT(-a == kumi::array<>{});
};

TTS_CASE("Element-wise operators accept const references and rvalues on arrays")
{
  using namespace kumi::elementwise;
  auto a = kumi::make_array(1, 2);
  auto const& ca = a;

  TTS_EQUAL((ca + kumi::make_array(3, 4)), (kumi::array<int, 2>{4, 6}));
  TTS_EQUAL(-ca, (kumi::array<int, 2>{-1, -2}));
};

TTS_CASE("Element-wise binary operators on arrays are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::array<int, 3>{1, 2, 3};
  [[maybe_unused]] auto b = kumi::array<int, 3>{3, 4, 5};

  TTS_CONSTEXPR_EXPECT(noexcept(a + b));
  TTS_CONSTEXPR_EXPECT(noexcept(-a));
  TTS_CONSTEXPR_EXPECT(noexcept(+a));
};

TTS_CASE("Element-wise binary operators on arrays are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::array{std::string{"a"}, std::string{"b"}};
  [[maybe_unused]] auto b = kumi::array{std::string{"c"}, std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a + b));
};

TTS_CASE("Element-wise compound operators on arrays return a reference to the first operand")
{
  using namespace kumi::elementwise;
  auto a = kumi::array<int, 3>{1, 2, 3};
  auto b = kumi::array<int, 3>{10, 20, 30};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(a, (kumi::array<int, 3>{11, 22, 33}));

  a -= b;
  TTS_EQUAL(a, (kumi::array<int, 3>{1, 2, 3}));

  a *= b;
  TTS_EQUAL(a, (kumi::array<int, 3>{10, 40, 90}));

  a /= kumi::array<int, 3>{10, 10, 10};
  TTS_EQUAL(a, (kumi::array<int, 3>{1, 4, 9}));

  a %= kumi::array<int, 3>{2, 3, 4};
  TTS_EQUAL(a, (kumi::array<int, 3>{1, 1, 1}));

  a <<= kumi::array<int, 3>{1, 2, 3};
  TTS_EQUAL(a, (kumi::array<int, 3>{2, 4, 8}));

  a >>= kumi::array<int, 3>{1, 1, 1};
  TTS_EQUAL(a, (kumi::array<int, 3>{1, 2, 4}));

  a |= kumi::array<int, 3>{8, 8, 8};
  TTS_EQUAL(a, (kumi::array<int, 3>{9, 10, 12}));

  a &= kumi::array<int, 3>{9, 10, 12};
  TTS_EQUAL(a, (kumi::array<int, 3>{9, 10, 12}));

  a ^= kumi::array<int, 3>{9, 0, 0};
  TTS_EQUAL(a, (kumi::array<int, 3>{0, 10, 12}));

  // The first operand is updated in place, element by element, so aliasing is safe.
  auto s = kumi::array<int, 3>{1, 2, 3};
  s += s;
  TTS_EQUAL(s, (kumi::array<int, 3>{2, 4, 6}));
};

TTS_CASE("Element-wise compound operators on arrays are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::array<int, 3>{1, 2, 3};
  [[maybe_unused]] auto b = kumi::array<int, 3>{3, 4, 5};

  TTS_CONSTEXPR_EXPECT(noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on arrays are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::array{std::string{"a"}, std::string{"b"}};
  [[maybe_unused]] auto b = kumi::array{std::string{"c"}, std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on empty arrays")
{
  using namespace kumi::elementwise;
  auto a = kumi::array<int, 0>{};
  auto b = kumi::array<int, 0>{};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(a, (kumi::array<int, 0>{}));
};

TTS_CASE("Element-wise operators mix tuples and arrays")
{
  using namespace kumi::elementwise;
  constexpr auto t3 = kumi::tuple{1, 2, 3};
  constexpr auto a3 = kumi::array<int, 3>{1, 2, 3};

  // The result type follows the kumi::builder of the first operand, exactly as in kumi::map.
  TTS_TYPE_IS(decltype(t3 + a3), (kumi::tuple<int, int, int>));
  TTS_CONSTEXPR_EQUAL((t3 + a3), (kumi::tuple{2, 4, 6}));
  TTS_TYPE_IS(decltype(a3 + t3), (kumi::array<int, 3>));
  TTS_CONSTEXPR_EQUAL((a3 + t3), (kumi::array<int, 3>{2, 4, 6}));

  // Element promotion applies across kinds.
  constexpr auto ad = kumi::array<double, 3>{1.5, 2.5, 3.5};
  TTS_TYPE_IS(decltype(ad + t3), (kumi::array<double, 3>));
  TTS_CONSTEXPR_EQUAL((ad + t3), (kumi::array<double, 3>{2.5, 4.5, 6.5}));

  // A kumi::array first operand with heterogeneous element results falls back to a kumi::tuple.
  constexpr auto ht = kumi::tuple{1, 2.5f, 3.0};
  TTS_TYPE_IS(decltype(a3 + ht), (kumi::tuple<int, float, double>));
  TTS_CONSTEXPR_EQUAL((a3 + ht), (kumi::tuple{2, 4.5f, 6.0}));
  TTS_TYPE_IS(decltype(ht + a3), (kumi::tuple<int, float, double>));

  // Shift operators mix the kinds just the same.
  TTS_CONSTEXPR_EQUAL((a3 << kumi::tuple{1, 1, 1}), (kumi::array<int, 3>{2, 4, 6}));
  TTS_CONSTEXPR_EQUAL((kumi::tuple{1, 1, 1} >> a3), (kumi::tuple{0, 0, 0}));

  // The compound forms operate in place on the first operand, whatever its kind.
  auto t = kumi::tuple{1, 2, 3};
  TTS_EXPECT(&(t += a3) == &t);
  TTS_EQUAL(t, (kumi::tuple{2, 4, 6}));
  auto a = kumi::array<int, 3>{1, 2, 3};
  TTS_EXPECT(&(a -= kumi::tuple{1, 1, 1}) == &a);
  TTS_EQUAL(a, (kumi::array<int, 3>{0, 1, 2}));

  // noexcept propagates across kinds exactly as for same-kind operands.
  TTS_CONSTEXPR_EXPECT(noexcept(t3 + a3));
  TTS_CONSTEXPR_EXPECT(noexcept(a3 + t3));
  [[maybe_unused]] auto ts = kumi::tuple{std::string{"a"}};
  [[maybe_unused]] auto as = kumi::array<std::string, 1>{std::string{"b"}};
  TTS_CONSTEXPR_EXPECT(!noexcept(ts + as));
  TTS_CONSTEXPR_EXPECT(!noexcept(as + ts));
  TTS_CONSTEXPR_EXPECT(!noexcept(ts += as));

  // Empty product types mix as well.
  TTS_TYPE_IS(decltype(kumi::tuple<>{} + kumi::array<int, 0>{}), (kumi::tuple<>));
  TTS_TYPE_IS(decltype(kumi::array<int, 0>{} + kumi::tuple<>{}), (kumi::array<>));
};

TTS_CASE("Element-wise operators are not viable on incompatible arrays")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto fd = kumi::array<double, 2>{1.5, 2.5};
  [[maybe_unused]] auto ti = kumi::array<int, 2>{1, 2};
  [[maybe_unused]] auto t3 = kumi::array<int, 3>{1, 2, 3};

  TTS_EXPECT_NOT_COMPILES(fd, { fd % fd; });
  TTS_EXPECT_NOT_COMPILES(fd, { fd %= fd; });
  TTS_EXPECT_NOT_COMPILES(ti, t3, { ti + t3; });
  TTS_EXPECT_NOT_COMPILES(ti, t3, { ti += t3; });

  // Size mismatches are not viable, across kinds as well.
  [[maybe_unused]] auto tu2 = kumi::tuple{1, 2};
  [[maybe_unused]] auto tu4 = kumi::tuple{1, 2, 3, 4};
  TTS_EXPECT_NOT_COMPILES(tu2, tu4, { tu2 + tu4; });
  TTS_EXPECT_NOT_COMPILES(tu2, tu4, { tu2 += tu4; });
  TTS_EXPECT_NOT_COMPILES(ti, tu4, { ti + tu4; });
  TTS_EXPECT_NOT_COMPILES(ti, tu4, { ti += tu4; });
  TTS_EXPECT_NOT_COMPILES(tu4, ti, { tu4 + ti; });

  // An element operation unsupported on a pair is not viable across kinds either.
  [[maybe_unused]] auto tufd = kumi::tuple{1.5, 2.5};
  TTS_EXPECT_NOT_COMPILES(tufd, ti, { tufd % ti; });

  // Arrays and records follow a different semantic: not compatible either.
  [[maybe_unused]] auto r2 = kumi::record{"x"_id = 1, "y"_id = 2};
  TTS_EXPECT_NOT_COMPILES(ti, r2, { ti + r2; });
  TTS_EXPECT_NOT_COMPILES(ti, r2, { ti += r2; });
  TTS_EXPECT_NOT_COMPILES(r2, ti, { r2 + ti; });
};
