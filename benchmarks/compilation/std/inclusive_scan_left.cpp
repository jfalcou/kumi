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
  product_of<element<I>...> t;
  auto f = [](auto acc, auto const& e) { return acc + e.value; };

  auto r = std::apply(
    [&](auto const&... e) {
      int acc = 0;
      return std::tuple{static_cast<int>(acc = std::invoke(f, acc, e))...}; // NOSONAR - the assignment is the scan
    },
    t);

  return std::get<sizeof...(I) - 1>(r);
}

int main()
{
  return run(bench_indices{});
}
