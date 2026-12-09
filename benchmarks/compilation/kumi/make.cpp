//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/tuple.hpp>
#include "payload.hpp"

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
#if defined(BENCH_RECORD)
  auto t = kumi::make_record((kumi::name<label<'f', I>()>{} = element<I>{})...);
#elif defined(BENCH_ARRAY)
  auto t = kumi::make_array(element<I>{}...);
#else
  auto t = kumi::make_tuple(element<I>{}...);
#endif
  return BENCH_VALUE(kumi::get<0>(t)).value;
}

int main()
{
  return run(bench_indices{});
}
