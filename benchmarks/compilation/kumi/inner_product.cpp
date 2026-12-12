//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/inner_product.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  product_of<element<I>...> u;

  return kumi::inner_product(
    t, u, 0, [](int a, int b) { return a + b; }, [](auto const& a, auto const& b) { return a.value * b.value; });
}

int main()
{
  return run(bench_indices{});
}
