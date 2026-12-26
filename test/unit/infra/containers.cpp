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

#include <array>
#include <vector>
#include <span>

#include "test.hpp"

using v_t = std::vector<float>;
using d_t = std::span<double>;
using s_t = std::span<short, 10>;
using a_t = std::array<int, 10>;
using r_t = int[10];

namespace udt
{
  struct vec3
  {
    using value_type = float;
    using size_type = std::size_t;

    std::array<float, 3> v;

    constexpr std::size_t size() const { return v.size(); }

    constexpr float const* begin() const { return v.data(); }

    constexpr float const* end() const { return v.data() + v.size(); }

    constexpr float operator[](std::size_t i) const { return v[i]; }
  };

  template<typename T, std::size_t N> struct square
  {
    using value_type = T;
    using size_type = std::size_t;

    std::array<T, N * N> v;

    constexpr std::size_t size() const { return v.size(); }

    constexpr T const* begin() const { return v.data(); }

    constexpr T const* end() const { return v.data() + v.size(); }
  };
}

template<> struct std::tuple_size<udt::vec3> : std::integral_constant<std::size_t, 3>
{
};

template<typename T, std::size_t N>
struct std::tuple_size<udt::square<T, N>> : std::integral_constant<std::size_t, N * N>
{
};

using u_t = udt::vec3;
using q_t = udt::square<float, 2>;

TTS_CASE("Check kumi::concepts::containers behavior")
{
  TTS_EXPECT(kumi::concepts::container<v_t>);
  TTS_EXPECT(kumi::concepts::container<d_t>);

  TTS_EXPECT(kumi::concepts::container<s_t>);
  TTS_EXPECT(kumi::concepts::container<a_t>);
  TTS_EXPECT(kumi::concepts::container<r_t>);
  TTS_EXPECT(kumi::concepts::container<u_t>);
};

TTS_CASE("Check kumi::concepts::static_containers behavior")
{
  TTS_EXPECT_NOT(kumi::concepts::static_container<v_t>);
  TTS_EXPECT_NOT(kumi::concepts::static_container<d_t>);

  TTS_EXPECT(kumi::concepts::static_container<s_t>);
  TTS_EXPECT(kumi::concepts::static_container<a_t>);
  TTS_EXPECT(kumi::concepts::static_container<r_t>);
  TTS_EXPECT(kumi::concepts::static_container<u_t>);
};

TTS_CASE("Check kumi::container_size_v behavor")
{
  TTS_EQUAL((kumi::container_size_v<v_t>), kumi::_::invalid{});
  TTS_EQUAL((kumi::container_size_v<d_t>), kumi::_::invalid{});

  TTS_EQUAL((kumi::container_size_v<s_t>), (std::integral_constant<std::size_t, 10>{}));
  TTS_EQUAL((kumi::container_size_v<a_t>), (std::integral_constant<std::size_t, 10>{}));
  TTS_EQUAL((kumi::container_size_v<r_t>), (std::integral_constant<std::size_t, 10>{}));
  TTS_EQUAL((kumi::container_size_v<u_t>), (std::integral_constant<std::size_t, 3>{}));
  TTS_EQUAL((kumi::container_size_v<q_t>), (std::integral_constant<std::size_t, 4>{}));
};

TTS_CASE("Check kumi::container_type_t behavior")
{
  TTS_TYPE_IS((kumi::container_type_t<v_t>), float);
  TTS_TYPE_IS((kumi::container_type_t<d_t>), double);

  TTS_TYPE_IS((kumi::container_type_t<s_t>), short);
  TTS_TYPE_IS((kumi::container_type_t<a_t>), int);
  TTS_TYPE_IS((kumi::container_type_t<r_t>), int);
  TTS_TYPE_IS((kumi::container_type_t<u_t>), float);
};

TTS_CASE("kumi::to_tuple and kumi::to_array convert a container with a std::tuple_size specialization")
{
  TTS_EQUAL(kumi::to_tuple(u_t{{1.f, 2.f, 3.f}}), (kumi::tuple{1.f, 2.f, 3.f}));
  TTS_EQUAL(kumi::to_array(u_t{{1.f, 2.f, 3.f}}), (kumi::array{1.f, 2.f, 3.f}));
};
