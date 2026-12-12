//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/cartesian_product.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  other_of<element<0>, element<1>> u;
  auto r = kumi::cartesian_product(t, u);

  return BENCH_VALUE(kumi::get<0>(kumi::get<0>(r))).value + int(decltype(r)::size());
}

int main()
{
  return run(bench_indices{});
}
