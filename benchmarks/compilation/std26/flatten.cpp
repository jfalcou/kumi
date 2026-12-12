//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <array>
#include <tuple>
#include "payload.hpp"

#if defined(BENCH_ARRAY)
template<typename T, std::size_t... I> auto flatten(T const& t, std::index_sequence<I...>)
{
  constexpr std::size_t m = std::tuple_size_v<std::tuple_element_t<0, T>>;
  auto const& [... row] = t;
  return [&]<std::size_t... K>(std::index_sequence<K...>) {
    return std::array{std::get<K % m>(row...[K / m])...};
  }(std::make_index_sequence<sizeof...(I) * m>{});
}
#else
template<std::size_t... S> struct flat_index
{
  static constexpr std::size_t total = (S + ... + 0);
  static constexpr auto table = [] {
    std::array<std::size_t, total> outer{};
    std::array<std::size_t, total> inner{};
    std::array<std::size_t, sizeof...(S)> const sizes{S...};
    std::size_t k = 0;
    for (std::size_t i = 0; i < sizeof...(S); ++i)
      for (std::size_t j = 0; j < sizes[i]; ++j, ++k)
      {
        outer[k] = i;
        inner[k] = j;
      }
    return std::array{outer, inner};
  }();
};

template<typename T, std::size_t... I> auto flatten(T const& t, std::index_sequence<I...>)
{
  using map = flat_index<std::tuple_size_v<std::tuple_element_t<I, T>>...>;
  auto const& [... row] = t;
  return [&]<std::size_t... K>(std::index_sequence<K...>) {
    return std::make_tuple(std::get<map::table[1][K]>(row...[map::table[0][K]])...);
  }(std::make_index_sequence<map::total>{});
}
#endif

template<std::size_t... I> auto run(std::index_sequence<I...> seq)
{
  product_of<product_of<element<I>, element<I>>...> t;
  auto f = flatten(t, seq);

  return std::get<0>(f).value + int(std::tuple_size_v<decltype(f)>);
}

int main()
{
  return run(bench_indices{});
}
