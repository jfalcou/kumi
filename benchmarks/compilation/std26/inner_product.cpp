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
  product_of<element<I>...> u; // NOSONAR - a binding pack below uses it
  auto sum = [](int a, int b) { return a + b; };
  auto prod = [](auto const& a, auto const& b) { return a.value * b.value; };
  auto const& [... a] = t;
  auto const& [... b] = u;
  int acc = 0;

  ((acc = std::invoke(sum, acc, std::invoke(prod, a, b))), ...);

  return acc;
}

int main()
{
  return run(bench_indices{});
}
