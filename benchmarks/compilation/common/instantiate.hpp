//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// The product types and the run function that the two versions of instantiate share.
#pragma once

#include <array>
#include "payload.hpp"

// What a product type costs to exist: every type is completed and nothing is called on it, so the figure is what the
// class template charges for a new set of parameters. A hidden friend, a member template or a constrained member
// defined in its body lands here once per type. Read the slope and not a point: a friend defined in the body makes
// the cost of a type grow with the number of types already there, so the curve bends where a clean one is a line.
#if defined(BENCH_HOMOGENEOUS)
template<std::size_t I> using product = product_of<distinct<I>, distinct<I>>;
#else
template<std::size_t I> using product = product_of<int, distinct<I>>;
#endif

// sizeof asks for the complete type and for nothing else. An array rather than a fold, which a compiler stops
// nesting long before this many operands.
template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  std::array<std::size_t, sizeof...(I)> sizes{sizeof(product<I>)...};
  return sizes[0] != 0 ? 0 : 1;
}
