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
  int total = 0;
  auto f = [&](auto const& e) { total += e.value; };
  auto const& [... e] = t;

  template for (auto const& x : {e...}) std::invoke(f, x);

  return total;
}

int main()
{
  return run(bench_indices{});
}
