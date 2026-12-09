//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <tuple>
#include "payload.hpp"

// The standard has no transpose: two index_sequences, the outer one over the rows and the inner one over
// the columns, and nothing else is needed.
template<std::size_t J, typename T, std::size_t... I> auto column(T const& t, std::index_sequence<I...>)
{
#if defined(BENCH_ARRAY)
  return std::array{std::get<J>(std::get<I>(t))...};
#else
  return std::make_tuple(std::get<J>(std::get<I>(t))...);
#endif
}

template<typename T, std::size_t... J> auto transpose(T const& t, std::index_sequence<J...>)
{
  using rows = std::make_index_sequence<std::tuple_size_v<T>>;
#if defined(BENCH_ARRAY)
  return std::array{column<J>(t, rows{})...};
#else
  return std::make_tuple(column<J>(t, rows{})...);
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
