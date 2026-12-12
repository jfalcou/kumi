//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// The run function that the standard and the C++26 versions of transpose share. It finds the transpose
// function of its unit by argument-dependent lookup, the elements living in the global namespace.
#pragma once

#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<pair_of<element<I>>...> t;
  auto r = transpose(t, std::make_index_sequence<std::tuple_size_v<std::tuple_element_t<0, decltype(t)>>>{});

  return std::get<0>(std::get<0>(r)).value;
}
