//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

template<std::size_t B, typename T, std::size_t... I> auto extract(T const& t, std::index_sequence<I...>)
{
  auto const& [... e] = t;

#if defined(BENCH_ARRAY)
  return std::array{e...[B + I]...};
#else
  return std::make_tuple(e...[B + I]...);
#endif
}

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto r = extract<BENCH_N / 4>(t, std::make_index_sequence<3 * BENCH_N / 4 - BENCH_N / 4>{});

  return std::get<0>(r).value;
}

int main()
{
  return run(bench_indices{});
}
