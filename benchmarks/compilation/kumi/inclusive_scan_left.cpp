//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include <kumi/algorithm/scan.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto r = kumi::inclusive_scan_left([](auto acc, auto const& e) { return acc + e.value; }, t, 0);

  return kumi::get<sizeof...(I) - 1>(r);
}

int main()
{
  return run(bench_indices{});
}
