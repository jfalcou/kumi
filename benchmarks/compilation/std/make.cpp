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
#if defined(BENCH_ARRAY)
  auto t = std::array{element<I>{}...};
#else
  auto t = std::make_tuple(element<I>{}...);
#endif
  return std::get<0>(t).value;
}

int main()
{
  return run(bench_indices{});
}
