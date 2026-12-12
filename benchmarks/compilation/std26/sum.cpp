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
#include "common/sum.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto const& [... e] = t;
  int acc = 0;

  template for (auto const& x : {e...}) acc = std::invoke(std::plus<>{}, acc, x);

  return acc;
}

int main()
{
  return run(bench_indices{});
}
