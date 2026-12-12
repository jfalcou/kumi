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
  other_of<element<I>...> u;
#if defined(BENCH_ARRAY)
  auto c = std::array{std::get<I>(t)..., std::get<I>(u)...};
#else
  auto c = std::tuple_cat(t, u);
#endif

  return std::get<0>(c).value + int(std::tuple_size_v<decltype(c)>);
}

int main()
{
  return run(bench_indices{});
}
