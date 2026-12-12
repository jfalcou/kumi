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
#include "common/flatten.hpp"

#if defined(BENCH_ARRAY)
template<typename T, std::size_t... I> auto flatten(T const& t, std::index_sequence<I...>)
{
  constexpr std::size_t m = std::tuple_size_v<std::tuple_element_t<0, T>>;
  return [&]<std::size_t... K>(std::index_sequence<K...>) {
    return std::array{std::get<K % m>(std::get<K / m>(t))...};
  }(std::make_index_sequence<sizeof...(I) * m>{});
}
#else
template<typename T, std::size_t... I> auto flatten(T const& t, std::index_sequence<I...>)
{
  using map = flat_index<std::tuple_size_v<std::tuple_element_t<I, T>>...>;
  return [&]<std::size_t... K>(std::index_sequence<K...>) {
    return std::make_tuple(std::get<map::table[1][K]>(std::get<map::table[0][K]>(t))...);
  }(std::make_index_sequence<map::total>{});
}
#endif

int main()
{
  return run(bench_indices{});
}
