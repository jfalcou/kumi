//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/push_pop.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto r = kumi::push_front(t, BENCH_FIELD(42));

  return BENCH_VALUE(kumi::get<0>(r)) + int(decltype(r)::size());
}

int main()
{
  return run(bench_indices{});
}
