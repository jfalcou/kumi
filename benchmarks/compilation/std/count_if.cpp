//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <cstddef>
#include <functional>
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto p = [](auto const& e) { return e.value > 2; };

  return int(std::apply(
    [&](auto const&... e) { return ((std::invoke(p, e) ? std::size_t{1} : std::size_t{0}) + ... + std::size_t{0}); },
    t));
}

int main()
{
  return run(bench_indices{});
}
