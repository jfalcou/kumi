//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<typename T, std::size_t... I> auto zip(T const& a, T const& b, std::index_sequence<I...>)
{
#if defined(BENCH_ARRAY)
  return std::array{std::array{std::get<I>(a), std::get<I>(b)}...};
#else
  return std::make_tuple(std::make_tuple(std::get<I>(a), std::get<I>(b))...);
#endif
}

template<std::size_t... I> auto run(std::index_sequence<I...> seq)
{
  product_of<element<I>...> t;
  other_of<element<I>...> u;
  auto z = zip(t, u, seq);

  return std::get<0>(std::get<0>(z)).value;
}

int main()
{
  return run(bench_indices{});
}
