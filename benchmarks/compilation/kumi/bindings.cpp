//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include "payload.hpp"

int main()
{
  product_of<element<0>, element<1>, element<2>, element<3>> t;

  auto [a, b, c, d] = t;
  return BENCH_VALUE(a).value + BENCH_VALUE(b).value + BENCH_VALUE(c).value + BENCH_VALUE(d).value;
}
