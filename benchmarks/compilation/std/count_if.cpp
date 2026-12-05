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

  return int(std::apply([&](auto const&... e) { return (std::size_t{std::invoke(p, e)} + ...); }, t));
}

int main()
{
  return run(bench_indices{});
}
