//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"
#include "common/cartesian_product.hpp"

template<typename T, typename U, std::size_t... K> auto product(T const& t, U const& u, std::index_sequence<K...>)
{
  auto const& [... a] = t;
  auto const& [... b] = u;
  constexpr std::size_t n = sizeof...(a);

#if defined(BENCH_ARRAY)
  return std::array{std::array{a...[K % n], b...[K / n]}...};
#else
  return std::make_tuple(std::make_tuple(a...[K % n], b...[K / n])...);
#endif
}

int main()
{
  return run(bench_indices{});
}
