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
  auto f = [](auto acc, auto const& e) { return acc + e.value; };
  auto const& [... e] = t;
  int acc = 0;
  auto r = std::tuple{static_cast<int>(acc = std::invoke(f, acc, e))...}; // NOSONAR - the assignment is the scan

  return std::get<sizeof...(I) - 1>(r);
}

int main()
{
  return run(bench_indices{});
}
