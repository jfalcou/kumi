//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <kumi/record.hpp>
#include <tts/tts.hpp>
#include "test.hpp"

template<int I> auto f(auto& t) -> decltype(get<I>(t))
{
  return get<I>(t);
}

template<kumi::str S> auto g(auto& t) -> decltype(get<S>(t))
{
  return get<S>(t);
}

using namespace kumi::literals;

TTS_CASE("Check access to kumi::record via indexing")
{
  kumi::record t1 = {"x"_id = 1};
  kumi::record t2 = {"x"_id = 1.f, "y"_id = 2};
  kumi::record t3 = {"x"_id = 1., "y"_id = 2.f, "z"_id = 3};
  kumi::record t4 = {"x"_id = '1', "y"_id = 2., "z"_id = 3.f, "t"_id = 4};
  kumi::record t5 = {custom_ = 1.0f, coord_ = kumi::none, is_transparent_, is_modal_, unroll<8>};

  kumi::field_value_of(t1[0_c]) = 42;
  TTS_EQUAL(kumi::field_value_of(t1[0_c]), 42);
  TTS_EQUAL(kumi::field_value_of(t1[0_c]), 42);

  kumi::field_value_of(t2[0_c]) = 4.2f;
  kumi::field_value_of(t2[1_c]) = 69;
  TTS_EQUAL(kumi::field_value_of(t2[0_c]), 4.2f);
  TTS_EQUAL(kumi::field_value_of(t2[1_c]), 69);

  kumi::field_value_of(t3[0_c]) = 13.37;
  kumi::field_value_of(t3[1_c]) = 4.2f;
  kumi::field_value_of(t3[2_c]) = 40;

  TTS_EQUAL(kumi::field_value_of(t3[0_c]), 13.37);
  TTS_EQUAL(kumi::field_value_of(t3[1_c]), 4.2f);
  TTS_EQUAL(kumi::field_value_of(t3[2_c]), 40);

  kumi::field_value_of(t4[0_c]) = 'z';
  kumi::field_value_of(t4[1_c]) = 6.9;
  kumi::field_value_of(t4[2_c]) = 4.2f;
  kumi::field_value_of(t4[3_c]) = 1337;

  TTS_EQUAL(kumi::field_value_of(t4[0_c]), 'z');
  TTS_EQUAL(kumi::field_value_of(t4[1_c]), 6.9);
  TTS_EQUAL(kumi::field_value_of(t4[2_c]), 4.2f);
  TTS_EQUAL(kumi::field_value_of(t4[3_c]), 1337);

  TTS_EQUAL(kumi::field_value_of(kumi::get<0>(std::move(t3))), 13.37);
  TTS_EQUAL(kumi::field_value_of(std::move(t3)[1_c]), 4.2f);

  TTS_EQUAL(kumi::field_value_of(t5[0_c]), 1.0f);
  TTS_EQUAL(kumi::field_value_of(t5[1_c]), kumi::none);
  TTS_EQUAL(kumi::field_value_of(t5[2_c]), true);
  TTS_EQUAL(kumi::field_value_of(t5[3_c]), true);
  TTS_EQUAL(kumi::field_value_of(t5[4_c]), 8);

  TTS_EXPECT_NOT_COMPILES(t1, { get<2>(t1); });
  TTS_EXPECT_NOT_COMPILES(t1, { get<-1>(t1); });

  TTS_EXPECT_NOT_COMPILES(t1, { f<2>(t1); });
  TTS_EXPECT_NOT_COMPILES(t1, { f<-1>(t1); });
};

TTS_CASE("Check access to kumi::record via names")
{
  kumi::record t1 = {"x"_id = 1};
  kumi::record t2 = {"x"_id = 1.f, "y"_id = 2};
  kumi::record t3 = {"x"_id = 1., "y"_id = 2.f, "z"_id = 3};
  kumi::record t4 = {"x"_id = '1', "y"_id = 2., "z"_id = 3.f, "t"_id = 4};
  kumi::record t5 = {custom_ = 1.0f, coord_ = kumi::none, is_transparent_, is_modal_, unroll<8>};

  t1["x"_id] = 42;
  TTS_EQUAL(t1["x"_id], 42);

  t2["x"_id] = 4.2f;
  t2["y"_id] = 69;
  TTS_EQUAL(t2["x"_id], 4.2f);
  TTS_EQUAL(t2["y"_id], 69);

  t3["x"_id] = 13.37;
  t3["y"_id] = 4.2f;
  t3["z"_id] = 40;
  TTS_EQUAL(t3["x"_id], 13.37);
  TTS_EQUAL(t3["y"_id], 4.2f);
  TTS_EQUAL(t3["z"_id], 40);

  t4["x"_id] = 'z';
  t4["y"_id] = 6.9;
  t4["z"_id] = 4.2f;
  t4["t"_id] = 1337;
  TTS_EQUAL(t4["x"_id], 'z');
  TTS_EQUAL(t4["y"_id], 6.9);
  TTS_EQUAL(t4["z"_id], 4.2f);
  TTS_EQUAL(t4["t"_id], 1337);

  TTS_EQUAL(t5[custom_], 1.0f);
  TTS_EQUAL(t5[coord_], kumi::none);
  TTS_EQUAL(t5["is_transparent_"_id], true);
  TTS_EQUAL(t5["is_modal_"_id], true);
  TTS_EQUAL(t5[unrolling{}], 8);

  TTS_EQUAL(kumi::get<"x"_id>(std::move(t3)), 13.37);
  TTS_EQUAL(std::move(t3)["y"_id], 4.2f);

  TTS_EXPECT_NOT_COMPILES(t1, { get<"y"_id>(t1); });
  TTS_EXPECT_NOT_COMPILES(t1, { g<"y"_id>(t1); });
};

TTS_CASE("Check constexpr access to kumi::record with named fields via indexing")
{
  constexpr kumi::record t1 = {"x"_id = 1};
  constexpr kumi::record t2 = {"x"_id = 1.f, "y"_id = 2};
  constexpr kumi::record t3 = {"x"_id = 1., "y"_id = 2.f, "z"_id = 3};
  constexpr kumi::record t4 = {"x"_id = '1', "y"_id = 2., "z"_id = 3.f, "t"_id = 4};
  constexpr kumi::record t5 = {custom_ = 1.0f, coord_ = kumi::none, is_transparent_, is_modal_, unroll<8>};

  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<0>(t1)), kumi::field_value_of(t1[0_c]));

  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<0>(t2)), kumi::field_value_of(t2[0_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<1>(t2)), kumi::field_value_of(t2[1_c]));

  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<0>(t3)), kumi::field_value_of(t3[0_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<1>(t3)), kumi::field_value_of(t3[1_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<2>(t3)), kumi::field_value_of(t3[2_c]));

  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<0>(t4)), kumi::field_value_of(t4[0_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<1>(t4)), kumi::field_value_of(t4[1_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<2>(t4)), kumi::field_value_of(t4[2_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<3>(t4)), kumi::field_value_of(t4[3_c]));

  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<0>(t5)), kumi::field_value_of(t5[0_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<1>(t5)), kumi::field_value_of(t5[1_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<2>(t5)), kumi::field_value_of(t5[2_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<3>(t5)), kumi::field_value_of(t5[3_c]));
  TTS_CONSTEXPR_EQUAL(kumi::field_value_of(get<3>(t5)), kumi::field_value_of(t5[3_c]));
};

TTS_CASE("Check constexpr access to kumi::record with named fields via names")
{
  constexpr kumi::record t1 = {"x"_id = 1};
  constexpr kumi::record t2 = {"x"_id = 1.f, "y"_id = 2};
  constexpr kumi::record t3 = {"x"_id = 1., "y"_id = 2.f, "z"_id = 3};
  constexpr kumi::record t4 = {"x"_id = '1', "y"_id = 2., "z"_id = 3.f, "t"_id = 4};
  constexpr kumi::record t5 = {custom_ = 1.0f, coord_ = kumi::none, is_transparent_, is_modal_, unroll<8>};

  TTS_CONSTEXPR_EQUAL(get<"x"_id>(t1), t1["x"_id]);

  TTS_CONSTEXPR_EQUAL(get<"x"_id>(t2), t2["x"_id]);
  TTS_CONSTEXPR_EQUAL(get<"y"_id>(t2), t2["y"_id]);

  TTS_CONSTEXPR_EQUAL(get<"x"_id>(t3), t3["x"_id]);
  TTS_CONSTEXPR_EQUAL(get<"y"_id>(t3), t3["y"_id]);
  TTS_CONSTEXPR_EQUAL(get<"z"_id>(t3), t3["z"_id]);

  TTS_CONSTEXPR_EQUAL(get<"x"_id>(t4), t4["x"_id]);
  TTS_CONSTEXPR_EQUAL(get<"y"_id>(t4), t4["y"_id]);
  TTS_CONSTEXPR_EQUAL(get<"z"_id>(t4), t4["z"_id]);
  TTS_CONSTEXPR_EQUAL(get<"t"_id>(t4), t4["t"_id]);

  TTS_CONSTEXPR_EQUAL(get<custom_>(t5), t5[custom_]);
  TTS_CONSTEXPR_EQUAL(get<coord_>(t5), t5[coord_]);
  TTS_CONSTEXPR_EQUAL(get<"is_transparent_"_id>(t5), t5["is_transparent_"_id]);
  TTS_CONSTEXPR_EQUAL(get<"is_modal_"_id>(t5), t5["is_modal_"_id]);
  TTS_CONSTEXPR_EQUAL(get<unrolling{}>(t5), t5[unrolling{}]);
};

// same_label is a distinct identifier type from "x"_id that displays the same string; tagless defines
// no to_str, so its label is displayed through kumi::typer.
struct same_label : kumi::identifier<same_label>
{
  using parent = kumi::identifier<same_label>;
  using parent::operator=;

  friend constexpr auto to_str(same_label) { return kumi::str{"x"}; }
};

inline constexpr same_label same_label_x{};

struct tagless : kumi::identifier<tagless>
{
  using parent = kumi::identifier<tagless>;
  using parent::operator=;
};

inline constexpr tagless tagless_x{};

TTS_CASE("Check kumi::record rejects fields whose distinct identifiers share a displayed label")
{
  using f1 = decltype("x"_id = 1);
  using f2 = decltype(same_label_x = 2);

  TTS_CONSTEXPR_EQUAL((std::is_same_v<decltype("x"_id), decltype(same_label_x)>), false);
  TTS_CONSTEXPR_EQUAL((kumi::label_of<f1>() == kumi::label_of<f2>()), true);
  TTS_CONSTEXPR_EQUAL((kumi::concepts::uniquely_labeled<f1, f2>), false);
  TTS_CONSTEXPR_EQUAL((kumi::concepts::uniquely_labeled<decltype("x"_id = 1), decltype("y"_id = 2)>), true);
};

TTS_CASE("Check kumi::record string lookup reaches a field whose identifier has no to_str")
{
  kumi::record r = {tagless_x = 42, "x"_id = 1};
  constexpr auto tagless_label = kumi::label_of<kumi::field<tagless, int>>();

  TTS_EQUAL(kumi::field_value_of(kumi::get<tagless_label>(r)), 42);
  TTS_EQUAL(kumi::get<0>(r.labels()), tagless_label);
  TTS_EQUAL(kumi::field_value_of(r[tagless_x]), 42);
  TTS_EQUAL(kumi::field_value_of(kumi::get<tagless_label>(r)), kumi::field_value_of(kumi::get<tagless_x>(r)));
  TTS_EXPECT_NOT_COMPILES(r, { kumi::get<"nope"_str>(r); });
};
