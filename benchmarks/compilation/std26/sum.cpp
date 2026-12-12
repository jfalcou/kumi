//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <functional>
#include <tuple>
#include "payload.hpp"

template<std::size_t I, std::size_t J>
constexpr int operator+(elem<I> const& a, elem<J> const& b) // NOSONAR - elem is shared by every unit of the benchmark
{
  return a.value + b.value;
}

template<std::size_t I>
constexpr int operator+(int a, elem<I> const& b) // NOSONAR - elem is shared by every unit of the benchmark
{
  return a + b.value;
}

template<std::size_t I>
constexpr int operator+(elem<I> const& a, int b) // NOSONAR - elem is shared by every unit of the benchmark
{
  return a.value + b;
}

template<std::size_t... I> auto run(std::index_sequence<I...>)
{
  product_of<element<I>...> t;
  auto const& [... e] = t;
  int acc = 0;

  template for (auto const& x : {e...}) acc = std::invoke(std::plus<>{}, acc, x);

  return acc;
}

int main()
{
  return run(bench_indices{});
}
