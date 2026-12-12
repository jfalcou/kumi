//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// The run function that the standard and the C++26 versions of cartesian_product share. It finds the
// product function of its unit by argument-dependent lookup, the elements living in the global namespace.
#pragma once

#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  other_of<element<0>, element<1>> u;
  auto r = product(t, u, std::make_index_sequence<sizeof...(I) * 2>{});

  return std::get<0>(std::get<0>(r)).value + int(std::tuple_size_v<decltype(r)>);
}
