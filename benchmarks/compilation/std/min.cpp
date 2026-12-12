//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <algorithm>
#include <functional>
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto f = [](auto const& e) { return e.value; };

  return std::apply(
    [&](auto const& e0, auto const&... e) {
      auto r = std::invoke(f, e0);
      ((r = std::min(r, std::invoke(f, e))), ...);
      return r;
    },
    t);
}

int main()
{
  return run(bench_indices{});
}
