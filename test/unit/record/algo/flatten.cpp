//==================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//==================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <kumi/algorithm/flatten.hpp>
#include <tts/tts.hpp>
#include <memory>
#include <string>
#include "test.hpp"

using namespace kumi::literals;

struct lvalue_get_box
{
  using is_record_type = void;

  int n;
  std::string s;

  template<std::size_t I>
  requires(I < 2)
  friend decltype(auto) get(lvalue_get_box const& b) noexcept
  {
    if constexpr (I == 0) return kumi::capture_field<"n"_id>(b.n);
    else return kumi::capture_field<"s"_id>(b.s);
  }

  template<std::size_t I>
  requires(I < 2)
  friend decltype(auto) get(lvalue_get_box& b) noexcept
  {
    if constexpr (I == 0) return kumi::capture_field<"n"_id>(b.n);
    else return kumi::capture_field<"s"_id>(b.s);
  }
};

template<> struct std::tuple_size<lvalue_get_box> : std::integral_constant<std::size_t, 2>
{
};

template<> struct std::tuple_element<0, lvalue_get_box>
{
  using type = kumi::field<kumi::name<"n">, int>;
};

template<> struct std::tuple_element<1, lvalue_get_box>
{
  using type = kumi::field<kumi::name<"s">, std::string>;
};

struct value_get_box
{
  using is_record_type = void;

  int n;
  std::string s;

  template<std::size_t I>
  requires(I < 2)
  friend auto get(value_get_box const& b) noexcept
  {
    if constexpr (I == 0) return kumi::field<kumi::name<"n">, int>{b.n};
    else return kumi::field<kumi::name<"s">, std::string>{b.s};
  }
};

template<> struct std::tuple_size<value_get_box> : std::integral_constant<std::size_t, 2>
{
};

template<std::size_t I> struct std::tuple_element<I, value_get_box> : std::tuple_element<I, lvalue_get_box>
{
};

struct bare_get_box
{
  using is_record_type = void;

  int n;
  std::string s;

  template<std::size_t I>
  requires(I < 2)
  friend auto get(bare_get_box const& b) noexcept
  {
    if constexpr (I == 0) return b.n;
    else return b.s;
  }
};

template<> struct std::tuple_size<bare_get_box> : std::integral_constant<std::size_t, 2>
{
};

template<std::size_t I> struct std::tuple_element<I, bare_get_box> : std::tuple_element<I, lvalue_get_box>
{
};

struct plain_tag
{
};

TTS_CASE("Check result::flatten/flatten_all<record> behavior")
{
  using char_f = kumi::field<kumi::name<"a">, char>;
  using short_f = kumi::field<kumi::name<"b">, short>;
  using int_f = kumi::field<kumi::name<"c">, int>;
  using double_f = kumi::field<kumi::name<"d">, double>;

  TTS_TYPE_IS((kumi::result::flatten_t<kumi::record<>>), (kumi::record<>));

  TTS_TYPE_IS((kumi::result::flatten_t<kumi::record<char_f, short_f, int_f, double_f>>),
              (kumi::record<char_f, short_f, int_f, double_f>));

  TTS_TYPE_IS(
    (kumi::result::flatten_t<kumi::record<
       char_f, kumi::field<kumi::name<"e">,
                           kumi::record<short_f, int_f, kumi::field<kumi::name<"f">, kumi::record<double_f>>>>>>)

      ,
    (kumi::record<char_f, kumi::field<kumi::name<"e.b">, short>, kumi::field<kumi::name<"e.c">, int>,
                  kumi::field<kumi::name<"e.f">, kumi::record<double_f>>>));

  [[maybe_unused]] auto func = [](auto& m) { return &m; };
  [[maybe_unused]] auto cfunc = [](auto const& m) { return &m; };
  using func_t = decltype(func);
  using cfunc_t = decltype(cfunc);

  TTS_TYPE_IS(
    (kumi::result::flatten_all_t<
      kumi::record<
        kumi::field<kumi::name<"e">, kumi::record<char_f, short_f>>,
        kumi::field<kumi::name<"f">, kumi::record<int_f, kumi::field<kumi::name<"g">, kumi::record<double_f>>>>>&,
      func_t>),
    (kumi::record<kumi::field<kumi::name<"e.a">, char*>, kumi::field<kumi::name<"e.b">, short*>,
                  kumi::field<kumi::name<"f.c">, int*>, kumi::field<kumi::name<"f.g.d">, double*>>));

  TTS_TYPE_IS(
    (kumi::result::flatten_all_t<
      kumi::record<
        kumi::field<kumi::name<"e">, kumi::record<char_f, short_f>>,
        kumi::field<kumi::name<"g">, kumi::record<int_f, kumi::field<kumi::name<"f">, kumi::record<double_f>>>>>,
      cfunc_t>),
    (kumi::record<kumi::field<kumi::name<"e.a">, char const*>, kumi::field<kumi::name<"e.b">, short const*>,
                  kumi::field<kumi::name<"g.c">, int const*>, kumi::field<kumi::name<"g.f.d">, double const*>>));
};

TTS_CASE("Check record::flatten behavior")
{
  TTS_EQUAL(kumi::flatten(kumi::record{}), kumi::record{});
  TTS_EQUAL((kumi::flatten(kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}})),
            (kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}}));
  TTS_EQUAL((kumi::flatten(kumi::record{
              "a"_id = 3.25f, "b"_id = kumi::record{"c"_id = 2., "d"_id = 1, "e"_id = short{55}}, "f"_id = 'z'})),
            (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d"_id = 1, "b.e"_id = short{55}, "f"_id = 'z'}));
  TTS_EQUAL(
    (kumi::flatten(kumi::record{
      "a"_id = 3.25f,
      "b"_id = kumi::record{"c"_id = 2., "d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                            "h"_id = short{55}},
      "i"_id = 'z'})),
    (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                  "b.h"_id = short{55}, "i"_id = 'z'}));
};

TTS_CASE("Check record::flatten constexpr behavior")
{
  constexpr auto t0 = kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}};
  constexpr auto t1 =
    kumi::record{"a"_id = 3.25f, "b"_id = kumi::record{"c"_id = 2., "d"_id = 1, "e"_id = short{55}}, "f"_id = 'z'};
  constexpr auto t2 =
    kumi::record{"a"_id = 3.25f,
                 "b"_id = kumi::record{"c"_id = 2., "d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                                       "h"_id = short{55}},
                 "i"_id = 'z'};

  TTS_CONSTEXPR_EQUAL(kumi::flatten(kumi::record{}), kumi::record{});
  TTS_CONSTEXPR_EQUAL(kumi::flatten(t0), (kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten(t1),
                      (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d"_id = 1, "b.e"_id = short{55}, "f"_id = 'z'}));
  TTS_CONSTEXPR_EQUAL(
    kumi::flatten(t2),
    (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                  "b.h"_id = short{55}, "i"_id = 'z'}));
};

TTS_CASE("Check record::flatten_all behavior")
{
  using namespace kumi::literals;

  TTS_EQUAL(kumi::flatten_all(kumi::record{}), kumi::record{});
  TTS_EQUAL(
    (kumi::flatten_all(kumi::record{"a"_id = kumi::record{}, "b"_id = kumi::record{}, "c"_id = kumi::record{}})),
    kumi::record{});
  TTS_EQUAL((kumi::flatten_all(kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}})),
            (kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}}));
  TTS_EQUAL((kumi::flatten_all(kumi::record{
              "a"_id = 3.25f, "b"_id = kumi::record{"c"_id = 2., "d"_id = 1, "e"_id = short{55}}, "f"_id = 'z'})),
            (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d"_id = 1, "b.e"_id = short{55}, "f"_id = 'z'}));
  TTS_EQUAL((kumi::flatten_all(kumi::record{
              "a"_id = 3.25f,
              "b"_id = kumi::record{"c"_id = 2., "d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                                    "h"_id = short{55}},
              "i"_id = 'z'})),
            (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.d.e"_id = 2., "b.d.f"_id = 1, "b.d.g"_id = short{55},
                          "b.h"_id = short{55}, "i"_id = 'z'}));
  TTS_EQUAL(
    (kumi::flatten_all(kumi::record{
      "a"_id = 3.25f, "b"_id = kumi::record{"c"_id = 2., "d"_id = kumi::record{}, "e"_id = short{55}}, "f"_id = 'z'})),
    (kumi::record{"a"_id = 3.25f, "b.c"_id = 2., "b.e"_id = short{55}, "f"_id = 'z'}));
};

TTS_CASE("Check record::flatten_all constexpr behavior")
{
  using namespace kumi::literals;

  constexpr auto t0 = kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}};
  constexpr auto t1 =
    kumi::record{"d"_id = 3.25f, "e"_id = kumi::record{"f"_id = 2., "g"_id = 1, "h"_id = short{55}}, "i"_id = 'z'};
  constexpr auto t2 = kumi::record{"j"_id = 3.25f, "k"_id = t0, "l"_id = t1, "m"_id = 'z'};
  constexpr auto te = kumi::record{"a"_id = 3.25f, "b"_id = kumi::record{}, "c"_id = 'z'};

  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(kumi::record{}), kumi::record{});
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(t0), (kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(t1),
                      (kumi::record{"d"_id = 3.25f, "e.f"_id = 2., "e.g"_id = 1, "e.h"_id = short{55}, "i"_id = 'z'}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(te), (kumi::record{"a"_id = 3.25f, "c"_id = 'z'}));
  TTS_CONSTEXPR_EQUAL(
    kumi::flatten_all(t2),
    (kumi::record{"j"_id = 3.25f, "k.a"_id = 2., "k.b"_id = 1, "k.c"_id = short{55}, "l.d"_id = 3.25f, "l.e.f"_id = 2.,
                  "l.e.g"_id = 1, "l.e.h"_id = short{55}, "l.i"_id = 'z', "m"_id = 'z'}));
};

TTS_CASE("Check record::flatten_all + function behavior")
{
  auto inc = [](auto m) { return m + 1; };

  TTS_EQUAL(kumi::flatten_all(kumi::record{}, inc), kumi::record{});

  TTS_EQUAL(
    (kumi::flatten_all(kumi::record{"a"_id = kumi::record{}, "b"_id = kumi::record{}, "c"_id = kumi::record{}}, inc)),
    kumi::record{});

  TTS_EQUAL((kumi::flatten_all(kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}}, inc)),
            (kumi::record{"a"_id = 3., "b"_id = 2, "c"_id = short{56}}));

  TTS_EQUAL(
    (kumi::flatten_all(
      kumi::record{"a"_id = 3.25f, "b"_id = kumi::record{"c"_id = 2., "d"_id = 1, "e"_id = short{55}}, "f"_id = 'a'},
      inc)),
    (kumi::record{"a"_id = 4.25f, "b.c"_id = 3., "b.d"_id = 2, "b.e"_id = short{56}, "f"_id = 'b'}));

  TTS_EQUAL((kumi::flatten_all(
              kumi::record{"a"_id = 3.25f,
                           "b"_id = kumi::record{"c"_id = 2.,
                                                 "d"_id = kumi::record{"e"_id = 2., "f"_id = 1, "g"_id = short{55}},
                                                 "h"_id = short{55}},
                           "i"_id = 'a'},
              inc)),
            (kumi::record{"a"_id = 4.25f, "b.c"_id = 3., "b.d.e"_id = 3., "b.d.f"_id = 2, "b.d.g"_id = short{56},
                          "b.h"_id = short{56}, "i"_id = 'b'}));

  TTS_EQUAL(
    (kumi::flatten_all(kumi::record{"a"_id = 3.25f,
                                    "b"_id = kumi::record{"c"_id = 2., "d"_id = kumi::record{}, "e"_id = short{55}},
                                    "f"_id = 'a'},
                       inc)),
    (kumi::record{"a"_id = 4.25f, "b.c"_id = 3., "b.e"_id = short{56}, "f"_id = 'b'}));
};

TTS_CASE("Check record::flatten_all + function constexpr behavior")
{
  constexpr auto t0 = kumi::record{"a"_id = 2., "b"_id = 1, "c"_id = short{55}};
  constexpr auto t1 =
    kumi::record{"d"_id = 3.25f, "e"_id = kumi::record{"f"_id = 2., "g"_id = 1, "h"_id = short{55}}, "i"_id = 'a'};
  constexpr auto t2 = kumi::record{"j"_id = 3.25f, "k"_id = t0, "l"_id = t1, "m"_id = 'a'};
  constexpr auto te = kumi::record{"n"_id = 3.25f, "o"_id = kumi::record{}, "p"_id = 'a'};

  auto inc = [](auto m) { return m + 1; };

  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(kumi::record{}, inc), kumi::record{});
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(t0, inc), (kumi::record{"a"_id = 3., "b"_id = 2, "c"_id = short{56}}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(t1, inc),
                      (kumi::record{"d"_id = 4.25f, "e.f"_id = 3., "e.g"_id = 2, "e.h"_id = short{56}, "i"_id = 'b'}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(te, inc), (kumi::record{"n"_id = 4.25f, "p"_id = 'b'}));
  TTS_CONSTEXPR_EQUAL(
    kumi::flatten_all(t2, inc),
    (kumi::record{"j"_id = 4.25f, "k.a"_id = 3., "k.b"_id = 2, "k.c"_id = short{56}, "l.d"_id = 4.25f, "l.e.f"_id = 3.,
                  "l.e.g"_id = 2, "l.e.h"_id = short{56}, "l.i"_id = 'b', "m"_id = 'b'}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all keep a tuple or an array nested in a record as a field value")
{
  auto with_array = kumi::record{"a"_id = 1, "b"_id = kumi::array{2, 3}};
  auto with_tuple = kumi::record{"a"_id = kumi::tuple{2., 'x', short{55}}, "b"_id = 1};
  auto with_empty = kumi::record{"a"_id = kumi::tuple{}, "b"_id = 1};

  TTS_TYPE_IS(kumi::result::flatten_t<decltype(with_array)>, decltype(with_array));
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(with_tuple)&>, decltype(with_tuple));
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(with_array)&>, decltype(with_array));
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(with_tuple)>, decltype(with_tuple));

  TTS_EQUAL(kumi::flatten(with_array), with_array);
  TTS_EQUAL(kumi::flatten(with_tuple), with_tuple);
  TTS_EQUAL(kumi::flatten_all(with_array), with_array);
  TTS_EQUAL(kumi::flatten_all(with_tuple), with_tuple);
  TTS_EQUAL(kumi::flatten(with_empty), with_empty);
  TTS_EQUAL(kumi::flatten_all(with_empty), with_empty);
  TTS_EQUAL((kumi::flatten(kumi::record{"a"_id = 1, "b"_id = kumi::array{2, 3}})), with_array);
  TTS_EQUAL((kumi::flatten_all(kumi::record{"a"_id = 1, "b"_id = kumi::array{2, 3}})), with_array);

  constexpr auto fixed = kumi::record{"a"_id = 1, "b"_id = kumi::record{"c"_id = kumi::array{2, 3}, "d"_id = 4.}};
  TTS_CONSTEXPR_EQUAL(kumi::flatten(fixed), (kumi::record{"a"_id = 1, "b.c"_id = kumi::array{2, 3}, "b.d"_id = 4.}));
  TTS_CONSTEXPR_EQUAL(kumi::flatten_all(fixed),
                      (kumi::record{"a"_id = 1, "b.c"_id = kumi::array{2, 3}, "b.d"_id = 4.}));

  auto size = [](auto const& m) { return sizeof(m); };
  TTS_EQUAL(kumi::flatten_all(with_array, size),
            (kumi::record{"a"_id = sizeof(int), "b"_id = sizeof(kumi::array<int, 2>)}));
  TTS_EQUAL(kumi::as_flat_ptr(with_array), (kumi::record{"a"_id = &with_array["a"_id], "b"_id = &with_array["b"_id]}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all keep a record nested in a tuple or an array as an element")
{
  auto in_tuple = kumi::tuple{1, kumi::record{"a"_id = 2., "b"_id = 'x'}, kumi::record{}};
  auto in_array = kumi::array{kumi::record{"a"_id = 1, "b"_id = 2}, kumi::record{"a"_id = 3, "b"_id = 4}};

  TTS_TYPE_IS(kumi::result::flatten_t<decltype(in_tuple)>, decltype(in_tuple));
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(in_array)&>, decltype(in_array));
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(in_tuple)&>, decltype(in_tuple));
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(in_array)>, decltype(in_array));

  TTS_EQUAL(kumi::flatten(in_tuple), in_tuple);
  TTS_EQUAL(kumi::flatten(in_array), in_array);
  TTS_EQUAL(kumi::flatten_all(in_tuple), in_tuple);
  TTS_EQUAL(kumi::flatten_all(in_array), in_array);
  TTS_EQUAL((kumi::flatten(kumi::tuple{1, kumi::tuple{2, kumi::record{"a"_id = 3}}})),
            (kumi::tuple{1, 2, kumi::record{"a"_id = 3}}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all copy an lvalue record's values")
{
  using flat_t = kumi::record<kumi::field<kumi::name<"a">, int>, kumi::field<kumi::name<"b.c">, double>,
                              kumi::field<kumi::name<"b.d">, short>>;
  using box_t = kumi::record<kumi::field<kumi::name<"i">, int>, kumi::field<kumi::name<"f">, float>,
                             kumi::field<kumi::name<"c">, char>>;

  auto r = kumi::record{"a"_id = 1, "b"_id = kumi::record{"c"_id = 2., "d"_id = short{55}}};

  TTS_TYPE_IS(kumi::result::flatten_t<decltype(r)&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(r) const&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(r)&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(r) const&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(r) const>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(r) const>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<record_box&>, box_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<record_box&>, box_t);

  auto flat = kumi::flatten(r);
  auto flat_all = kumi::flatten_all(r);
  flat["a"_id] = 10;
  flat["b.c"_id] = 20.;
  flat_all["a"_id] = 30;
  flat_all["b.d"_id] = short{40};

  TTS_EQUAL(r, (kumi::record{"a"_id = 1, "b"_id = kumi::record{"c"_id = 2., "d"_id = short{55}}}));

  auto text = kumi::record{"a"_id = std::string{"first"}, "b"_id = kumi::record{"c"_id = std::string{"second"}}};
  auto const flat_text = kumi::record{"a"_id = std::string{"first"}, "b.c"_id = std::string{"second"}};
  TTS_EQUAL(kumi::flatten(text), flat_text);
  TTS_EQUAL(kumi::flatten_all(text), flat_text);
  TTS_EQUAL(text["a"_id], "first");
  TTS_EQUAL(text["b"_id]["c"_id], "second");
};

TTS_CASE("kumi::flatten and kumi::flatten_all copy the values of an adapted record whose get takes only lvalues")
{
  using flat_t = kumi::record<kumi::field<kumi::name<"n">, int>, kumi::field<kumi::name<"s">, std::string>>;
  using nested_t = kumi::record<kumi::field<kumi::name<"b.n">, int>, kumi::field<kumi::name<"b.s">, std::string>>;
  using moved_t = kumi::record<kumi::field<kumi::name<"b">, lvalue_get_box&&>>;

  auto box = lvalue_get_box{1, "text"};
  auto nested = kumi::record{"b"_id = box};

  TTS_TYPE_IS(kumi::result::flatten_t<lvalue_get_box&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<lvalue_get_box>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<lvalue_get_box&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<lvalue_get_box>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(nested)&>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(nested)>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(nested)&>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(nested)>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_t<moved_t>, nested_t);

  TTS_EQUAL(kumi::flatten(box), (kumi::record{"n"_id = 1, "s"_id = std::string{"text"}}));
  TTS_EQUAL(kumi::flatten_all(nested), (kumi::record{"b.n"_id = 1, "b.s"_id = std::string{"text"}}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all return values from an adapted record whose get returns by value")
{
  using nested_t = kumi::record<kumi::field<kumi::name<"b.n">, int>, kumi::field<kumi::name<"b.s">, std::string>>;

  auto nested = kumi::record{"b"_id = value_get_box{1, "text"}};
  using refs_t = decltype(kumi::to_ref(nested));

  TTS_TYPE_IS(kumi::result::flatten_t<decltype(nested)&>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(nested)&>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_t<refs_t>, nested_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<refs_t>, nested_t);
  TTS_EQUAL(kumi::flatten(kumi::to_ref(nested)), (kumi::record{"b.n"_id = 1, "b.s"_id = std::string{"text"}}));

  auto bare = bare_get_box{1, "text"};
  TTS_EQUAL(kumi::flatten(bare), (kumi::tuple{1, std::string{"text"}}));
  TTS_EQUAL(kumi::flatten_all(bare), (kumi::tuple{1, std::string{"text"}}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all keep a record's C array fields and field identifiers")
{
  using array_t = kumi::record<kumi::field<kumi::name<"a">, int[3]>, kumi::field<kumi::name<"b">, int>>;

  auto r = array_t{kumi::field<kumi::name<"a">, int[3]>{{1, 2, 3}}, kumi::field<kumi::name<"b">, int>{4}};
  TTS_TYPE_IS(kumi::result::flatten_t<array_t&>, array_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<array_t&>, array_t);
  TTS_EQUAL(kumi::flatten(r)["a"_id][2], 3);
  TTS_EQUAL(kumi::flatten_all(r)["a"_id][2], 3);

  auto tagged = kumi::record{kumi::identifier(plain_tag{}) = 5, "b"_id = 2};
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(tagged)&>, decltype(tagged));
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(tagged)&>, decltype(tagged));
  TTS_EQUAL(kumi::get<1>(kumi::flatten(tagged)), kumi::get<1>(tagged));
};

TTS_CASE("kumi::flatten and kumi::flatten_all keep a record's reference fields as references")
{
  using flat_t = kumi::record<kumi::field<kumi::name<"a">, int&>, kumi::field<kumi::name<"b.c">, double&>,
                              kumi::field<kumi::name<"b.d">, short&>>;

  auto r = kumi::record{"a"_id = 1, "b"_id = kumi::record{"c"_id = 2., "d"_id = short{55}}};
  auto refs = kumi::to_ref(r);

  TTS_TYPE_IS(kumi::result::flatten_t<decltype(refs)>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_t<decltype(refs)&>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(refs)>, flat_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<decltype(refs)&>, flat_t);

  using rvalue_refs_t = kumi::record<kumi::field<kumi::name<"a">, int&&>>;
  TTS_TYPE_IS(kumi::result::flatten_t<rvalue_refs_t&>, rvalue_refs_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<rvalue_refs_t&>, rvalue_refs_t);

  using moved_refs_t = decltype(kumi::to_ref(std::move(r)));
  using flat_moved_t = kumi::record<kumi::field<kumi::name<"a">, int&&>, kumi::field<kumi::name<"b.c">, double>,
                                    kumi::field<kumi::name<"b.d">, short>>;
  TTS_TYPE_IS(kumi::result::flatten_t<moved_refs_t&>, flat_moved_t);
  TTS_TYPE_IS(kumi::result::flatten_all_t<moved_refs_t&>, flat_moved_t);

  auto flat = kumi::flatten(refs);
  auto flat_all = kumi::flatten_all(kumi::to_ref(r));
  flat["a"_id] = 10;
  flat["b.c"_id] = 20.;
  flat_all["b.d"_id] = short{40};

  TTS_EQUAL(r, (kumi::record{"a"_id = 10, "b"_id = kumi::record{"c"_id = 20., "d"_id = short{40}}}));
};

TTS_CASE("kumi::flatten and kumi::flatten_all move an rvalue record's values")
{
  auto r = kumi::record{"a"_id = 1.f, "b"_id = kumi::record{"c"_id = moveonly{}}};

  TTS_EXPECT_COMPILES(r, { kumi::flatten(std::move(r)); });
  TTS_EXPECT_COMPILES(r, { kumi::flatten_all(std::move(r)); });

  auto p = std::make_shared<int>(1);
  auto shared = kumi::record{"a"_id = p, "b"_id = kumi::record{"c"_id = p}};
  auto flat = kumi::flatten(std::move(shared));
  TTS_EQUAL(p.use_count(), 3);
  auto flat_all = kumi::flatten_all(std::move(flat));
  TTS_EQUAL(p.use_count(), 3);
  TTS_EQUAL(flat_all["b.c"_id], p);
};
