//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/tuple.hpp>
#include <kumi/algorithm.hpp>
#include <tts/tts.hpp>

TTS_CASE("Check field type coherence")
{
  int x = 1;

  auto a = kumi::field<kumi::name<"x">, int>{x};
  auto b = kumi::field<kumi::name<"x">, int const>{x};

  // nvc++ consider these to be unused as we only go through the reference
  [[maybe_unused]] auto c = kumi::field<kumi::name<"x">, int&>{x};
  [[maybe_unused]] auto d = kumi::field<kumi::name<"x">, int const&>{x};

  auto e = kumi::field<kumi::name<"x">, int&&>{std::move(x)};

  TTS_TYPE_IS((decltype(a.value)), int);
  TTS_TYPE_IS((decltype(b.value)), int const);
  TTS_TYPE_IS((decltype(c.value)), int&);
  TTS_TYPE_IS((decltype(d.value)), int const&);
  TTS_TYPE_IS((decltype(e.value)), int&&);

  c.value++;
  TTS_EQUAL(a.value, 1);
  TTS_EQUAL(b.value, 1);
  TTS_EQUAL(c.value, 2);
  TTS_EQUAL(d.value, 2);
  TTS_EQUAL(e.value, 2);
  TTS_EQUAL(x, 2);
};

TTS_CASE("Check field type coherence through field_name")
{
  using namespace kumi::literals;

  int x = 1;
  int const y = 1;

  auto a = "x"_id = x;
  auto b = "x"_id = y;
  auto c = "x"_id = std::move(x);

  TTS_TYPE_IS((decltype(a.value)), int);
  TTS_TYPE_IS((decltype(b.value)), int);
  TTS_TYPE_IS((decltype(c.value)), int);

  TTS_EQUAL(a.value, 1);
  TTS_EQUAL(b.value, 1);
  TTS_EQUAL(c.value, 1);
};

struct custom_id : kumi::identifier<custom_id>
{
  using parent = kumi::identifier<custom_id>;
  using parent::operator=;

  friend constexpr auto to_str(custom_id) { return kumi::str{"Identifier name"}; }
};

// A custom field whose identifier displays "Identifier name" but which carries its own label
struct custom_field
{
  using type = int;
  using identifier_type = custom_id;

  static constexpr auto label() { return kumi::str{"Custom label"}; }

  int value{};

  constexpr int& operator()(identifier_type) & noexcept { return value; }

  constexpr int const& operator()(identifier_type) const& noexcept { return value; }
};

TTS_CASE("Check kumi::label_of agrees with string lookup for custom fields")
{
  using namespace kumi::literals;

  using kf = kumi::field<kumi::name<"x">, int>;
  using cf = custom_field;

  // kumi::field displays its identifier; a field with a label() displays the label
  TTS_CONSTEXPR_EQUAL((kumi::label_of<kf>() == kumi::str{"x"}), true);
  TTS_CONSTEXPR_EQUAL((kumi::label_of<cf>() == kumi::str{"Custom label"}), true);

  kumi::tuple<cf> t{cf{42}};
  TTS_EQUAL(kumi::field_value_of(kumi::get<"Custom label">(t)), 42);
};
