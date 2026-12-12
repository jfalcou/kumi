//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/cat.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  other_of<element<I>...> u;
  auto c = kumi::cat(t, u);

  return BENCH_VALUE(kumi::get<0>(c)).value + int(decltype(c)::size());
}

int main()
{
  return run(bench_indices{});
}
