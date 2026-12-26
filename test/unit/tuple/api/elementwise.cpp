//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/record.hpp>
#include <kumi/operator/binop.hpp>
#include <kumi/operator/unop.hpp>
#include <kumi/operator/compound.hpp>
#include <tts/tts.hpp>
#include "test.hpp"
#include <string>

TTS_CASE("Check element-wise unary operators on tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{1, 2, 3};

  TTS_CONSTEXPR_EQUAL(+a, (kumi::tuple{1, 2, 3}));
  TTS_CONSTEXPR_EQUAL(-a, (kumi::tuple{-1, -2, -3}));
  TTS_CONSTEXPR_EQUAL(~a, (kumi::tuple{~1, ~2, ~3}));
  TTS_CONSTEXPR_EXPECT(noexcept(-a));

  constexpr auto b = kumi::tuple{true, false};
  TTS_CONSTEXPR_EQUAL((!b), (kumi::tuple{false, true}));

  constexpr auto c = kumi::tuple<unsigned char, unsigned char>{3, 5};
  // `~` promotes small integral types to int, exactly as on the underlying elements.
  TTS_TYPE_IS(decltype(~c), (kumi::tuple<int, int>));
  TTS_CONSTEXPR_EQUAL(~c, (kumi::tuple{-4, -6}));
};

TTS_CASE("Element-wise binary arithmetic operators on tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{1, 2, 3};
  constexpr auto b = kumi::tuple{10, 20, 30};

  TTS_CONSTEXPR_EQUAL((a + b), (kumi::tuple{11, 22, 33}));
  TTS_CONSTEXPR_EQUAL((a - b), (kumi::tuple{-9, -18, -27}));
  TTS_CONSTEXPR_EQUAL((a * b), (kumi::tuple{10, 40, 90}));
  TTS_CONSTEXPR_EQUAL((b / a), (kumi::tuple{10, 10, 10}));
  TTS_CONSTEXPR_EQUAL((kumi::tuple{10, 20, 30} % kumi::tuple{3, 7, 11}), (kumi::tuple{1, 6, 8}));
};

TTS_CASE("Element-wise binary bitwise and shift operators on tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{1, 2, 3};
  constexpr auto b = kumi::tuple{8, 16, 24};

  TTS_CONSTEXPR_EQUAL((a << b), (kumi::tuple{256, 131072, 50331648}));
  TTS_CONSTEXPR_EQUAL((b >> a), (kumi::tuple{4, 4, 3}));

  // Overlapping bits so that `&`, `|` and `^` all yield distinct results.
  constexpr auto c = kumi::tuple{3, 6, 5};
  TTS_CONSTEXPR_EQUAL((a & c), (kumi::tuple{1, 2, 1}));
  TTS_CONSTEXPR_EQUAL((a | c), (kumi::tuple{3, 6, 7}));
  TTS_CONSTEXPR_EQUAL((a ^ c), (kumi::tuple{2, 4, 6}));
};

TTS_CASE("Element-wise binary logical operators on tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{true, false, false};
  constexpr auto b = kumi::tuple{true, true, false};

  TTS_CONSTEXPR_EQUAL((a && b), (kumi::tuple{true, false, false}));
  TTS_CONSTEXPR_EQUAL((a || b), (kumi::tuple{true, true, false}));
};

TTS_CASE("Element-wise operators promote element types on tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{1, 2.5f};
  constexpr auto b = kumi::tuple{2, 1.f};

  TTS_TYPE_IS(decltype(a + b), (kumi::tuple<int, float>));
  TTS_CONSTEXPR_EQUAL((a + b), (kumi::tuple{3, 3.5f}));
  TTS_TYPE_IS(decltype(-a), (kumi::tuple<int, float>));
  TTS_TYPE_IS(decltype(+a), (kumi::tuple<int, float>));
  TTS_TYPE_IS(decltype(a * b), (kumi::tuple<int, float>));

  constexpr auto s = kumi::tuple{short{3}, char{4}};
  constexpr auto d = kumi::tuple{1, 2};
  TTS_TYPE_IS(decltype(s + d), (kumi::tuple<int, int>));
  TTS_TYPE_IS(decltype(+s), (kumi::tuple<int, int>));
};

TTS_CASE("Element-wise operators accept const references and rvalues on tuples")
{
  using namespace kumi::elementwise;
  auto a = kumi::tuple{1, 2};
  auto const& ca = a;
  auto const& cb = a;

  TTS_EQUAL((ca + cb), (kumi::tuple{2, 4}));
  TTS_EQUAL(-ca, (kumi::tuple{-1, -2}));

  TTS_EQUAL((kumi::tuple{1, 2} + kumi::tuple{3, 4}), (kumi::tuple{4, 6}));
};

TTS_CASE("Element-wise binary operators on empty tuples")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple<>{};
  constexpr auto b = kumi::tuple<>{};

  TTS_TYPE_IS(decltype(a + b), (kumi::tuple<>));
  TTS_CONSTEXPR_EXPECT((a + b) == kumi::tuple<>{});
  TTS_CONSTEXPR_EXPECT(-a == kumi::tuple<>{});
};

TTS_CASE("Element-wise binary operators on tuples are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::tuple{1, 2};
  [[maybe_unused]] auto b = kumi::tuple{3, 4};

  TTS_CONSTEXPR_EXPECT(noexcept(a + b));
  TTS_CONSTEXPR_EXPECT(noexcept(-a));
  TTS_CONSTEXPR_EXPECT(noexcept(+a));
};

TTS_CASE("Element-wise binary operators on tuples are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::tuple{std::string{"a"}, std::string{"b"}};
  [[maybe_unused]] auto b = kumi::tuple{std::string{"c"}, std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a + b));
};

TTS_CASE("Element-wise binary operators on tuples follow unsigned wrap-around in constexpr")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::tuple{0x80000000u, 1u};
  constexpr auto b = kumi::tuple{2u, 3u};

  TTS_CONSTEXPR_EQUAL((a * b), (kumi::tuple{0u, 3u}));
};

TTS_CASE("Element-wise compound operators on tuples return a reference to the first operand")
{
  using namespace kumi::elementwise;
  auto a = kumi::tuple{1, 2, 3};
  auto b = kumi::tuple{10, 20, 30};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(a, (kumi::tuple{11, 22, 33}));

  a -= b;
  TTS_EQUAL(a, (kumi::tuple{1, 2, 3}));

  a *= b;
  TTS_EQUAL(a, (kumi::tuple{10, 40, 90}));

  a /= kumi::tuple{10, 10, 10};
  TTS_EQUAL(a, (kumi::tuple{1, 4, 9}));

  a %= kumi::tuple{2, 3, 4};
  TTS_EQUAL(a, (kumi::tuple{1, 1, 1}));

  a <<= kumi::tuple{1, 2, 3};
  TTS_EQUAL(a, (kumi::tuple{2, 4, 8}));

  a >>= kumi::tuple{1, 1, 1};
  TTS_EQUAL(a, (kumi::tuple{1, 2, 4}));

  a |= kumi::tuple{8, 8, 8};
  TTS_EQUAL(a, (kumi::tuple{9, 10, 12}));

  a &= kumi::tuple{9, 10, 12};
  TTS_EQUAL(a, (kumi::tuple{9, 10, 12}));

  a ^= kumi::tuple{9, 0, 0};
  TTS_EQUAL(a, (kumi::tuple{0, 10, 12}));

  // The first operand is updated in place, element by element, so aliasing is safe.
  auto s = kumi::tuple{1, 2, 3};
  s += s;
  TTS_EQUAL(s, (kumi::tuple{2, 4, 6}));
};

TTS_CASE("Element-wise compound operators on tuples write through tied references")
{
  using namespace kumi::elementwise;
  int x = 1;
  int y = 2;
  auto w = kumi::tie(x, y);

  w += kumi::tuple{3, 4};

  TTS_EQUAL(x, 4);
  TTS_EQUAL(y, 6);
};

TTS_CASE("Element-wise compound operators on tuples truncate mixed element types")
{
  using namespace kumi::elementwise;
  // The compound element operation converts back to the first operand type, exactly as on the underlying types.
  auto m = kumi::tuple{1, 2};
#if defined(_MSC_VER)
// The double-to-int narrowing is the point of this case; C4244 would be fatal under /WX.
#pragma warning(push)
#pragma warning(disable : 4244)
#endif
  m += kumi::tuple{2.9, 3.9};
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

  TTS_TYPE_IS(decltype(m), (kumi::tuple<int, int>));
  TTS_EQUAL(m, (kumi::tuple{3, 5}));
};

TTS_CASE("Element-wise compound operators on tuples are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::tuple{1, 2};
  [[maybe_unused]] auto b = kumi::tuple{3, 4};

  TTS_CONSTEXPR_EXPECT(noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on tuples are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::tuple{std::string{"a"}, std::string{"b"}};
  [[maybe_unused]] auto b = kumi::tuple{std::string{"c"}, std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on empty tuples")
{
  using namespace kumi::elementwise;
  auto a = kumi::tuple<>{};
  auto b = kumi::tuple<>{};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(a, (kumi::tuple<>{}));
};

TTS_CASE("Element-wise operators are not viable on incompatible tuples")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] kumi::tuple<double, double> fd = {1.5, 2.5};
  [[maybe_unused]] kumi::tuple<int, int> ti = {1, 2};
  [[maybe_unused]] kumi::tuple<int, int, int> t3 = {1, 2, 3};
  [[maybe_unused]] kumi::tuple<std::string> ts = {std::string{"a"}};
  [[maybe_unused]] kumi::record r = {"x"_id = 1, "y"_id = 2};

  TTS_EXPECT_NOT_COMPILES(fd, { fd % fd; });
  TTS_EXPECT_NOT_COMPILES(fd, { fd %= fd; });
  TTS_EXPECT_NOT_COMPILES(ti, t3, { ti + t3; });
  TTS_EXPECT_NOT_COMPILES(ti, t3, { ti += t3; });
  TTS_EXPECT_NOT_COMPILES(ti, r, { ti + r; });
  TTS_EXPECT_NOT_COMPILES(ts, { +ts; });
  TTS_EXPECT_NOT_COMPILES(ts, { ts&& ts; });
  TTS_EXPECT_NOT_COMPILES(ts, { ts || ts; });
};

namespace
{
  // Element types with ref-qualified operators, to pin that the viability and noexcept folds mirror the
  // engine expressions exactly: only the operand categories the engine actually evaluates are admitted,
  // and noexcept reports the overload selected for those categories.
  struct S
  {
    friend S operator+(S&&, S&&) noexcept { return {}; }

    friend S operator+(S const&, S const&) { return {}; } // may throw
  };

  struct R
  {
    friend R operator+(R&&, R&&) { return {}; }
  };

  // Not named 'N': MSVC would resolve the EBO binder's 'std::size_t N' to this type (C2275).
  struct neg
  {
    friend neg operator-(neg&&) { return {}; }
  };
}

TTS_CASE("Element-wise operators probe the operand value category, not just the element type")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] kumi::tuple<S> a{}, b{};
  [[maybe_unused]] kumi::tuple<S> const& ca = a;
  [[maybe_unused]] kumi::tuple<S> const& cb = b;

  // lvalue operands select the throwing const& overload, so the engine can throw there.
  TTS_CONSTEXPR_EXPECT(!noexcept(a + b));
  TTS_CONSTEXPR_EXPECT(!noexcept(ca + cb));

  // rvalue operands select the noexcept rvalue-only overload.
  TTS_CONSTEXPR_EXPECT(noexcept(kumi::tuple<S>{} + kumi::tuple<S>{}));

  // An element operation restricted to rvalues makes the operator SFINAE-away for lvalue operands
  // instead of hard-erroring inside the engine body.
  [[maybe_unused]] kumi::tuple<R> ra{}, rb{};
  TTS_EXPECT_NOT_COMPILES(ra, rb, { ra + rb; });
  TTS_EXPECT_NOT_COMPILES(ra, rb, { ra += rb; });

  [[maybe_unused]] kumi::tuple<neg> na{};
  TTS_EXPECT_NOT_COMPILES(na, { -na; });
  TTS_EXPECT_NOT_COMPILES(na, { +na; });

  // The rvalue overloads are only probed in unevaluated contexts above; use them directly so they
  // stay live for compilers that warn on unused functions (clang -Wunused-function).
  (void)(R{} + R{});
  (void)(-neg{});
};
