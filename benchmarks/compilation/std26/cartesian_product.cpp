//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<typename T, typename U, std::size_t... K> auto product(T const& t, U const& u, std::index_sequence<K...>)
{
  auto const& [... a] = t;
  auto const& [... b] = u;
  constexpr std::size_t n = sizeof...(a);

#if defined(BENCH_ARRAY)
  return std::array{std::array{a...[K % n], b...[K / n]}...};
#else
  return std::make_tuple(std::make_tuple(a...[K % n], b...[K / n])...);
#endif
}

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  other_of<element<0>, element<1>> u;
  auto r = product(t, u, std::make_index_sequence<sizeof...(I) * 2>{});

  return std::get<0>(std::get<0>(r)).value + int(std::tuple_size_v<decltype(r)>);
}

int main()
{
  return run(bench_indices{});
}
