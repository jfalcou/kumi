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
  constexpr std::size_t n = std::tuple_size_v<T>;
#if defined(BENCH_ARRAY)
  return std::array{std::array{std::get<K % n>(t), std::get<K / n>(u)}...};
#else
  return std::make_tuple(std::make_tuple(std::get<K % n>(t), std::get<K / n>(u))...);
#endif
}

int main()
{
  return run(bench_indices{});
}
