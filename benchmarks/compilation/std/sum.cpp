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

  return std::apply(
    [](auto const&... e) {
      int acc = 0;
      ((acc = std::invoke(std::plus<>{}, acc, e)), ...);
      return acc;
    },
    t);
}

int main()
{
  return run(bench_indices{});
}
