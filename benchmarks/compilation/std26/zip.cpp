//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<typename T> auto zip(T const& a, T const& b)
{
  auto const& [... x] = a;
  auto const& [... y] = b;
#if defined(BENCH_ARRAY)
  return std::array{std::array{x, y}...};
#else
  return std::make_tuple(std::make_tuple(x, y)...);
#endif
}

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  other_of<element<I>...> u;
  auto z = zip(t, u);

  return std::get<0>(std::get<0>(z)).value;
}

int main()
{
  return run(bench_indices{});
}
