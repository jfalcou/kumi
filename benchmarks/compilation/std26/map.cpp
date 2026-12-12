//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <functional>
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t; // NOSONAR - a binding pack below uses it
  auto f = [](auto const& e) { return e.value * 2; };
  auto const& [... e] = t;

#if defined(BENCH_ARRAY)
  auto u = std::array{std::invoke(f, e)...};
#else
  auto u = std::make_tuple(std::invoke(f, e)...);
#endif

  return std::get<0>(u);
}

int main()
{
  return run(bench_indices{});
}
