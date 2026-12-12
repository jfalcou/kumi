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
  product_of<element<I>...> t;
  auto f = [](auto const&... x) { return (x.value + ...); };
  auto const& [... e] = t;

  return f(e...);
}

int main()
{
  return run(bench_indices{});
}
