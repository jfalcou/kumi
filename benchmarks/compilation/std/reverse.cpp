//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto r = std::make_tuple(std::get<sizeof...(I) - 1 - I>(t)...);

  return std::get<0>(r).value;
}

int main()
{
  return run(bench_indices{});
}
