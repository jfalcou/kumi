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
  auto r = std::apply([](auto const&... e) { return std::make_tuple(42, e...); }, t);

  return std::get<0>(r) + int(std::tuple_size_v<decltype(r)>);
}

int main()
{
  return run(bench_indices{});
}
