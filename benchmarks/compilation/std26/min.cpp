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
  auto const& [e0, ... e] = t;
  auto r = std::invoke(f, e0);

  template for (auto const& x : {e...}) r = std::min(r, std::invoke(f, x));

  return r;
}

int main()
{
  return run(bench_indices{});
}
