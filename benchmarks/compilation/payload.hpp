//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <compare>
#include <cstddef>
#include <utility>

// The workload of a compilation benchmark: BENCH_N elements, each of a type of its own, so that no
// instantiation is shared between two of them and the cost measured is the cost of the size asked for.
#if !defined(BENCH_N)
#define BENCH_N 16
#endif

template<std::size_t I> struct elem
{
  int value = I;

  friend constexpr auto operator<=>(elem const&, elem const&) = default;
};

#if defined(BENCH_HOMOGENEOUS)
// Every element of the same type. kumi keeps a representation of its own for that shape, the standard library has
// none, so the same source measures something else entirely.
template<std::size_t I> using element = elem<I * 0>;
#else
template<std::size_t I> using element = elem<I>;
#endif

using bench_indices = std::make_index_sequence<BENCH_N>;

#if defined(BENCH_KUMI) && defined(BENCH_RECORD)
#include <kumi/record.hpp>

template<char P, std::size_t I> constexpr kumi::str<4> label()
{
  kumi::str<4> s{};
  s.data_[0] = P;
  s.data_[1] = char('0' + I / 100 % 10);
  s.data_[2] = char('0' + I / 10 % 10);
  s.data_[3] = char('0' + I % 10);
  return s;
}

template<char P, typename S, typename... T> struct labeled;

template<char P, std::size_t... I, typename... T> struct labeled<P, std::index_sequence<I...>, T...>
{
  using type = kumi::record<kumi::field<kumi::name<label<P, I>()>, T>...>;
};

template<typename... T> using product_of = typename labeled<'f', std::index_sequence_for<T...>, T...>::type;
template<typename... T> using other_of = typename labeled<'g', std::index_sequence_for<T...>, T...>::type;
template<typename T> using pair_of = kumi::tuple<T, T>;

#define BENCH_VALUE(x) kumi::field_value_of(x)
#define BENCH_FIELD(x) (kumi::name<label<'h', 0>()>{} = (x))
#else
#if defined(BENCH_KUMI) && defined(BENCH_ARRAY)
#include <kumi/array.hpp>

template<typename T, typename...> struct first
{
  using type = T;
};

template<typename... T> using product_of = kumi::array<typename first<T...>::type, sizeof...(T)>;
#elif defined(BENCH_KUMI)
#include <kumi/tuple.hpp>

template<typename... T> using product_of = kumi::tuple<T...>;
#elif defined(BENCH_ARRAY)
#include <array> // NOSONAR - the variant of the unit selects its header

template<typename T, typename...> struct first
{
  using type = T;
};

template<typename... T> using product_of = std::array<typename first<T...>::type, sizeof...(T)>;
#else
#include <tuple> // NOSONAR - the variant of the unit selects its header

template<typename... T> using product_of = std::tuple<T...>;
#endif

template<typename... T> using other_of = product_of<T...>;
template<typename T> using pair_of = product_of<T, T>;

#define BENCH_VALUE(x) (x)
#define BENCH_FIELD(x) (x)
#endif

// The workload of an instantiation benchmark: where the others build one product type of BENCH_N elements, this one
// builds many product types of two elements. A declaration in the body of a class template is paid once per type and
// not once per element, so it only shows when the types are many: each step of BENCH_N stands for this many of them.
#if !defined(BENCH_TYPES_PER_STEP)
#define BENCH_TYPES_PER_STEP 32
#endif

template<std::size_t> struct distinct
{
};

using bench_types = std::make_index_sequence<BENCH_N * BENCH_TYPES_PER_STEP>;
