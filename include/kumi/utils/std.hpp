//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#if !defined(KUMI_DOXYGEN_INVOKED)
//======================================================================================================================
// Structured binding adaptation for tuples
//======================================================================================================================
template<std::size_t I, typename... Ts> struct std::tuple_element<I, kumi::tuple<Ts...>>
{
  static_assert(I < sizeof...(Ts), "[KUMI] - Tuple index must be in range");
  using type = kumi::_::tuple_element_t<I, kumi::tuple<Ts...>>;
};

template<typename... Ts> struct std::tuple_size<kumi::tuple<Ts...>> : std::integral_constant<std::size_t, sizeof...(Ts)>
{
};

//======================================================================================================================
// Structured binding adaptation for records
//======================================================================================================================
template<std::size_t I, typename... Ts> struct std::tuple_element<I, kumi::record<Ts...>>
{
  static_assert(I < sizeof...(Ts), "[KUMI] - Record index must be in range");
  using type = kumi::_::tuple_element_t<I, kumi::record<Ts...>>;
};

template<typename... Ts>
struct std::tuple_size<kumi::record<Ts...>> : std::integral_constant<std::size_t, sizeof...(Ts)>
{
};

//======================================================================================================================
// Structured binding adaptation for arrays
//======================================================================================================================
template<std::size_t I, typename T, std::size_t N> struct std::tuple_element<I, kumi::array<T, N>>
{
  static_assert(I < N, "[KUMI] - Array index must be in range");
  using type = kumi::_::tuple_element_t<I, kumi::array<T, N>>;
};

template<std::size_t I, typename T, std::size_t N> struct std::tuple_element<I, kumi::array<T, N> const>
{
  static_assert(I < N, "[KUMI] - Array index must be in range");
  using type = T const;
};

template<typename T, std::size_t N> struct std::tuple_size<kumi::array<T, N>> : std::integral_constant<std::size_t, N>
{
};

//======================================================================================================================
// Structured binding adaptation for unit
//======================================================================================================================
template<> struct std::tuple_size<kumi::unit> : std::integral_constant<std::size_t, 0>
{
};

template<std::size_t I> struct std::tuple_element<I, kumi::unit>
{
};

#if !defined(__ANDROID__)
//======================================================================================================================
// Common Reference support
//======================================================================================================================
template<typename... Ts, typename... Us, template<class> class TQual, template<class> class UQual>
requires(sizeof...(Ts) == sizeof...(Us))
struct std::basic_common_reference<kumi::tuple<Ts...>, kumi::tuple<Us...>, TQual, UQual>
{
  using type = kumi::tuple<std::common_reference_t<TQual<Ts>, UQual<Us>>...>;
};
#endif

#endif
