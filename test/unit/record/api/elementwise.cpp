//==================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/operator/binop.hpp>
#include <kumi/operator/unop.hpp>
#include <kumi/operator/compound.hpp>
#include <tts/tts.hpp>
#include "test.hpp"
#include <string>

TTS_CASE("Check that element-wise unary operations on records preserve field names")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};

  auto up = +a;
  TTS_TYPE_IS(decltype(up), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>));
  TTS_EQUAL(get<"x">(up), 1);
  TTS_EQUAL(get<"y">(up), 2);

  auto n = -a;
  TTS_TYPE_IS(decltype(n), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>));
  TTS_EQUAL(get<"x">(n), -1);
  TTS_EQUAL(get<"y">(n), -2);
  TTS_CONSTEXPR_EXPECT(noexcept(-a));

  auto bn = ~a;
  TTS_EQUAL(get<"x">(bn), ~1);
  TTS_EQUAL(get<"y">(bn), ~2);

  auto l = kumi::record{"x"_id = true, "y"_id = false};
  auto ln = !l;
  TTS_EQUAL(get<"x">(ln), false);
  TTS_EQUAL(get<"y">(ln), true);

  auto r = kumi::record{"x"_id = static_cast<unsigned char>(3), "y"_id = static_cast<unsigned char>(5)};
  // `~` promotes small integral types to int, exactly as on the underlying elements.
  TTS_TYPE_IS(decltype(~r), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>));
  TTS_EQUAL(get<"x">(~r), -4);
  TTS_EQUAL(get<"y">(~r), -6);
};

TTS_CASE("Element-wise binary arithmetic operators on records keep field names")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  auto b = kumi::record{"x"_id = 10, "y"_id = 20};

  auto s = a + b;

  TTS_TYPE_IS(decltype(s), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>));
  TTS_EQUAL(get<"x">(s), 11);
  TTS_EQUAL(get<"y">(s), 22);

  auto d = a - b;
  TTS_EQUAL(get<"x">(d), -9);
  TTS_EQUAL(get<"y">(d), -18);

  auto m = a * b;
  TTS_EQUAL(get<"x">(m), 10);
  TTS_EQUAL(get<"y">(m), 40);

  auto dd = b / a;
  TTS_EQUAL(get<"x">(dd), 10);
  TTS_EQUAL(get<"y">(dd), 10);

  auto mo = kumi::record{"x"_id = 11, "y"_id = 29} % kumi::record{"x"_id = 3, "y"_id = 7};
  TTS_EQUAL(get<"x">(mo), 2);
  TTS_EQUAL(get<"y">(mo), 1);
};

TTS_CASE("Element-wise binary bitwise, shift and logical operators on records")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  auto b = kumi::record{"x"_id = 8, "y"_id = 16};

  auto sl = a << b;
  TTS_EQUAL(get<"x">(sl), 256);
  TTS_EQUAL(get<"y">(sl), 131072);

  auto sr = b >> a;
  TTS_EQUAL(get<"x">(sr), 4);
  TTS_EQUAL(get<"y">(sr), 4);

  // Overlapping bits so that `&`, `|` and `^` all yield distinct results.
  auto c = kumi::record{"x"_id = 9, "y"_id = 6};

  auto ba = a & c;
  TTS_EQUAL(get<"x">(ba), 1);
  TTS_EQUAL(get<"y">(ba), 2);

  auto bo = a | c;
  TTS_EQUAL(get<"x">(bo), 9);
  TTS_EQUAL(get<"y">(bo), 6);

  auto bx = a ^ c;
  TTS_EQUAL(get<"x">(bx), 8);
  TTS_EQUAL(get<"y">(bx), 4);

  auto l = kumi::record{"x"_id = false, "y"_id = true};
  auto r = kumi::record{"x"_id = false, "y"_id = false};

  auto la = l && r;
  TTS_EQUAL(get<"x">(la), false);
  TTS_EQUAL(get<"y">(la), false);

  auto lo = l || r;
  TTS_EQUAL(get<"x">(lo), false);
  TTS_EQUAL(get<"y">(lo), true);
};

TTS_CASE("Element-wise operators promote element types per field on records")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2.f};
  auto b = kumi::record{"x"_id = 2, "y"_id = 1};

  auto s = a + b;

  TTS_TYPE_IS(decltype(s), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, float>>));
  TTS_EQUAL(get<"x">(s), 3);
  TTS_EQUAL(get<"y">(s), 3.f);
};

TTS_CASE("Element-wise operators pair record elements by label, keeping the first record's field order")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  auto b = kumi::record{"y"_id = 3, "x"_id = 4};

  auto s = a + b;
  auto d = b - a;

  TTS_TYPE_IS(decltype(s), (kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>));
  TTS_EQUAL(get<"x">(s), 5);
  TTS_EQUAL(get<"y">(s), 5);

  TTS_TYPE_IS(decltype(d), (kumi::record<kumi::field<kumi::name<"y">, int>, kumi::field<kumi::name<"x">, int>>));
  TTS_EQUAL(get<"y">(d), 1);
  TTS_EQUAL(get<"x">(d), 3);

  a += b;
  TTS_EQUAL(get<"x">(a), 5);
  TTS_EQUAL(get<"y">(a), 5);

  auto n = kumi::record{"name"_id = std::string{"a"}, "count"_id = 1};
  auto m = kumi::record{"count"_id = 2, "name"_id = std::string{"b"}};

  TTS_EQUAL((n + m), (kumi::record{"name"_id = std::string{"ab"}, "count"_id = 3}));

  n += m;
  TTS_EQUAL(get<"name">(n), std::string{"ab"});
  TTS_EQUAL(get<"count">(n), 3);
};

TTS_CASE("Element-wise operators accept const references and rvalues on records")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  auto const& ca = a;

  TTS_EQUAL((ca + kumi::record{"x"_id = 1, "y"_id = 1}), (kumi::record{"x"_id = 2, "y"_id = 3}));
  TTS_EQUAL(-ca, (kumi::record{"x"_id = -1, "y"_id = -2}));
};

TTS_CASE("Element-wise binary operators on empty records")
{
  using namespace kumi::elementwise;
  constexpr auto a = kumi::record<>{};
  constexpr auto b = kumi::record<>{};

  TTS_TYPE_IS(decltype(a + b), (kumi::record<>));
  TTS_CONSTEXPR_EXPECT((a + b) == kumi::record<>{});
  TTS_CONSTEXPR_EXPECT(-a == kumi::record<>{});
};

TTS_CASE("Element-wise binary operators on records are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  [[maybe_unused]] auto b = kumi::record{"x"_id = 3, "y"_id = 4};

  TTS_CONSTEXPR_EXPECT(noexcept(a + b));
  TTS_CONSTEXPR_EXPECT(noexcept(-a));
  TTS_CONSTEXPR_EXPECT(noexcept(+a));
};

TTS_CASE("Element-wise binary operators on records are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::record{"x"_id = std::string{"a"}, "y"_id = std::string{"b"}};
  [[maybe_unused]] auto b = kumi::record{"x"_id = std::string{"c"}, "y"_id = std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a + b));
};

TTS_CASE("Element-wise compound operators on records return a reference to the first operand")
{
  using namespace kumi::elementwise;
  auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  auto b = kumi::record{"x"_id = 10, "y"_id = 20};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(get<"x">(a), 11);
  TTS_EQUAL(get<"y">(a), 22);

  a -= b;
  TTS_EQUAL(get<"x">(a), 1);
  TTS_EQUAL(get<"y">(a), 2);

  a *= b;
  TTS_EQUAL(get<"x">(a), 10);
  TTS_EQUAL(get<"y">(a), 40);

  a /= kumi::record{"x"_id = 10, "y"_id = 10};
  TTS_EQUAL(get<"x">(a), 1);
  TTS_EQUAL(get<"y">(a), 4);

  a %= kumi::record{"x"_id = 2, "y"_id = 3};
  TTS_EQUAL(get<"x">(a), 1);
  TTS_EQUAL(get<"y">(a), 1);

  a <<= kumi::record{"x"_id = 1, "y"_id = 2};
  TTS_EQUAL(get<"x">(a), 2);
  TTS_EQUAL(get<"y">(a), 4);

  a >>= kumi::record{"x"_id = 1, "y"_id = 1};
  TTS_EQUAL(get<"x">(a), 1);
  TTS_EQUAL(get<"y">(a), 2);

  a |= kumi::record{"x"_id = 8, "y"_id = 8};
  TTS_EQUAL(get<"x">(a), 9);
  TTS_EQUAL(get<"y">(a), 10);

  a &= kumi::record{"x"_id = 9, "y"_id = 10};
  TTS_EQUAL(get<"x">(a), 9);
  TTS_EQUAL(get<"y">(a), 10);

  a ^= kumi::record{"x"_id = 9, "y"_id = 0};
  TTS_EQUAL(get<"x">(a), 0);
  TTS_EQUAL(get<"y">(a), 10);

  // The first operand is updated in place, field by field, so aliasing is safe.
  auto s = kumi::record{"x"_id = 1, "y"_id = 2};
  s += s;
  TTS_EQUAL(get<"x">(s), 2);
  TTS_EQUAL(get<"y">(s), 4);
};

TTS_CASE("Element-wise compound operators on records are noexcept when the element operation is")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::record{"x"_id = 1, "y"_id = 2};
  [[maybe_unused]] auto b = kumi::record{"x"_id = 3, "y"_id = 4};

  TTS_CONSTEXPR_EXPECT(noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on records are not noexcept when the element operation can throw")
{
  using namespace kumi::elementwise;
  [[maybe_unused]] auto a = kumi::record{"x"_id = std::string{"a"}, "y"_id = std::string{"b"}};
  [[maybe_unused]] auto b = kumi::record{"x"_id = std::string{"c"}, "y"_id = std::string{"d"}};

  TTS_CONSTEXPR_EXPECT(!noexcept(a += b));
};

TTS_CASE("Element-wise compound operators on empty records")
{
  using namespace kumi::elementwise;
  auto a = kumi::record<>{};
  auto b = kumi::record<>{};

  TTS_EXPECT(&(a += b) == &a);
  TTS_EQUAL(a, (kumi::record<>{}));
};

TTS_CASE("Element-wise operators are not viable on incompatible records")
{
  using namespace kumi::elementwise;
  using fd_t = kumi::record<kumi::field<kumi::name<"x">, double>, kumi::field<kumi::name<"y">, double>>;
  using ti_t = kumi::record<kumi::field<kumi::name<"x">, int>, kumi::field<kumi::name<"y">, int>>;

  [[maybe_unused]] fd_t fd = {"x"_id = 1.5, "y"_id = 2.5};
  [[maybe_unused]] ti_t ti = {"x"_id = 1, "y"_id = 2};

  // Records with different field names are not compatible (kumi::concepts::compatible_product_types).
  [[maybe_unused]]
  kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b">, int>> other = {"a"_id = 1, "b"_id = 2};

  // A record of a different size has no compatible field pairing either.
  [[maybe_unused]] kumi::record<kumi::field<kumi::name<"x">, int>> small = {"x"_id = 1};

  TTS_EXPECT_NOT_COMPILES(fd, { fd % fd; });
  TTS_EXPECT_NOT_COMPILES(fd, { fd %= fd; });
  TTS_EXPECT_NOT_COMPILES(ti, other, { ti + other; });
  TTS_EXPECT_NOT_COMPILES(ti, other, { ti += other; });
  TTS_EXPECT_NOT_COMPILES(ti, small, { ti + small; });
  TTS_EXPECT_NOT_COMPILES(ti, small, { ti += small; });
};
