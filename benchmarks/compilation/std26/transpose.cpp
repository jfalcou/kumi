//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"
#include "common/transpose.hpp"

template<std::size_t J, typename T> auto column(T const& t)
{
  auto const& [... row] = t;

#if defined(BENCH_ARRAY)
  return std::array{std::get<J>(row)...};
#else
  return std::make_tuple(std::get<J>(row)...);
#endif
}

template<typename T, std::size_t... J> auto transpose(T const& t, std::index_sequence<J...>)
{
#if defined(BENCH_ARRAY)
  return std::array{column<J>(t)...};
#else
  return std::make_tuple(column<J>(t)...);
#endif
}

int main()
{
  return run(bench_indices{});
}
