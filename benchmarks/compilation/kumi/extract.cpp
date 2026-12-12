//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/extract.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto r = kumi::extract(t, kumi::index<BENCH_N / 4>, kumi::index<3 * BENCH_N / 4>);

  return BENCH_VALUE(kumi::get<0>(r)).value;
}

int main()
{
  return run(bench_indices{});
}
