//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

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

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<pair_of<element<I>>...> t;
  auto r = transpose(t, std::make_index_sequence<std::tuple_size_v<std::tuple_element_t<0, decltype(t)>>>{});

  return std::get<0>(std::get<0>(r)).value;
}

int main()
{
  return run(bench_indices{});
}
