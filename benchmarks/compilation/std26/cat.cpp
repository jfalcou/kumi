//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t; // NOSONAR - a binding pack below uses it
  other_of<element<I>...> u;   // NOSONAR - a binding pack below uses it

#if defined(BENCH_ARRAY)
  auto const& [... a] = t;
  auto const& [... b] = u;
  auto c = std::array{a..., b...};
#else
  auto c = std::tuple_cat(t, u);
#endif

  return std::get<0>(c).value + int(std::tuple_size_v<decltype(c)>);
}

int main()
{
  return run(bench_indices{});
}
