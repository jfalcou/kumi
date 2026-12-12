//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// The index table and the run function that the standard and the C++26 versions of flatten share. The run
// function finds the flatten function of its unit by argument-dependent lookup, the elements living in the
// global namespace.
#pragma once

#include <array>
#include <cstddef>
#include "payload.hpp"

#if !defined(BENCH_ARRAY)
template<std::size_t... S> struct flat_index
{
  static constexpr std::size_t total = (S + ... + 0);
  static constexpr auto table = [] {
    std::array<std::size_t, total> outer{};
    std::array<std::size_t, total> inner{};
    std::array<std::size_t, sizeof...(S)> const sizes{S...};
    std::size_t k = 0;
    for (std::size_t i = 0; i < sizeof...(S); ++i)
      for (std::size_t j = 0; j < sizes[i]; ++j, ++k)
      {
        outer[k] = i;
        inner[k] = j;
      }
    return std::array{outer, inner};
  }();
};
#endif

template<std::size_t... I> auto run(std::index_sequence<I...> seq)
{
  product_of<product_of<element<I>, element<I>>...> t;
  auto f = flatten(t, seq);

  return std::get<0>(f).value + int(std::tuple_size_v<decltype(f)>);
}
