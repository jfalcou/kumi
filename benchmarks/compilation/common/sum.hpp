//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
// The addition of two elements, and of an element and an int, that the three versions of sum fold with.
#pragma once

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
