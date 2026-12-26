//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  namespace _
  {
    template<char... c> constexpr auto b10()
    {
      auto value = 0ULL;
      ((value = value * 10 + (c - '0')), ...);
      return value;
    }
  }

  //====================================================================================================================
  /**
    @ingroup kumi_utility
    @class index_t
    @brief Integral constant type

    Defines a integral constant wrapper used to carry compile-time constant through API
  **/
  //====================================================================================================================
  template<std::size_t N> struct index_t
  {
    /// Value stored by the constant
    static constexpr auto value = N;

    /// Conversion operator to integer
    constexpr inline operator std::size_t() const noexcept { return N; }

    /// Conversion operator to integral_constant
    constexpr inline operator std::integral_constant<std::size_t, N>() const noexcept { return {}; }
  };

  //====================================================================================================================
  //! @defgroup kumi_index kumi::index
  //! @ingroup kumi_utility
  //! @brief Variable template of type kumi::index_t, the compile-time index of value `N`.
  //====================================================================================================================
  /**
    @ingroup kumi_index

    `kumi::index<N>` is a constant of type `kumi::index_t<N>`, which converts to `std::size_t` and to
    `std::integral_constant<std::size_t, N>`. Functions such as kumi::extract and kumi::split take their compile-time
    indexes as such constants. The literal `N_c` of kumi::literals (see @ref kumi_literals_c) is the same
    constant.

    @code
    namespace kumi
    {
      template<std::size_t N> inline constexpr kumi::index_t<N> index = {};
    }
    @endcode

    @tparam N Value of the index

    ## Example:
    @godbolt{doc/infra/index.cpp,snippet}
  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr kumi::index_t<N> index = {};

  //====================================================================================================================
  /**
    @namespace literals
    @brief **KUMI** literals namespace
  **/
  //====================================================================================================================
  inline namespace literals
  {
    //==================================================================================================================
    //! @defgroup kumi_literals_c kumi::literals::operator""_c
    //! @ingroup kumi_utility
    //! @brief Forms an integral constant literal of the desired value.
    //==================================================================================================================
    /**
      @ingroup kumi_literals_c

      The literal is an integer written in decimal.

      @return An instance of kumi::index_t for the specified integral value
      ## Example:
      @godbolt{doc/infra/index.cpp,snippet}
    **/
    //==================================================================================================================
    template<char... c> constexpr auto operator""_c() noexcept
    {
      return kumi::index<kumi::_::b10<c...>()>;
    }

    //==================================================================================================================
    //! @defgroup kumi_literals_id kumi::literals::operator""_id
    //! @ingroup kumi_utility
    //! @brief Forms a kumi::name from a string literal.
    //==================================================================================================================
    /**
      @ingroup kumi_literals_id
      @return An instance of kumi::name for the specified string
      ## Example:
      @godbolt{doc/infra/name.cpp,snippet}
    **/
    //==================================================================================================================
    template<kumi::str ID> constexpr auto operator""_id() noexcept
    {
      return kumi::name<ID>{};
    }
  }

  //====================================================================================================================
  //! @defgroup kumi_predicate kumi::predicate
  //! @ingroup kumi_utility
  //! @brief Converts a unary template meta-program into a callable predicate.
  //====================================================================================================================
  /**
    @ingroup kumi_predicate
    @tparam Pred Unary template meta-program to convert, which provides a `value` member
    @return A Callable Object applying Pred to the type of its argument, without reference and `const`
  **/
  //====================================================================================================================
  template<template<class> class Pred> [[nodiscard]] constexpr auto predicate() noexcept
  {
    return []<typename T>(T const&) constexpr { return Pred<T>::value; };
  }

  //====================================================================================================================
  //! @defgroup kumi_get_index_of_type kumi::get_index_of_type
  //! @ingroup kumi_utility
  //! @brief Helper to retrieve the index of a type in a product type by its type
  //====================================================================================================================
  /**
    @ingroup kumi_get_index_of_type

    @note This function does not participate in overload resolution if the product type has several instances of the
          same type or if it is empty.

    @return the index of the element of type U in the product type if it exists
  **/
  //====================================================================================================================
  template<typename U, kumi::concepts::product_type T>
  KUMI_ABI consteval auto get_index_of_type()
  requires(kumi::concepts::queryable_by_type<U, T>)
  {
    return [&]<std::size_t... I>(std::index_sequence<I...>) {
      return kumi::_::index_of_type<U, kumi::stored_element_t<I, T>...>::value;
    }(std::make_index_sequence<kumi::size_v<T>>{});
  }

  //====================================================================================================================
  //! @defgroup kumi_get_index_of_field kumi::get_index_of_field
  //! @ingroup kumi_utility
  //! @brief Helper to retrieve the index of a type in a product type by its identifier
  //====================================================================================================================
  /**
    @ingroup kumi_get_index_of_field

    @note This function does not participate in overload resolution if the product type has several instances of the
          same identifier or has no identifier at all.

    @return the index of the element whose identifier matches Id in the product type if it exists
  **/
  //====================================================================================================================
  template<kumi::concepts::identifier Id, kumi::concepts::product_type T>
  KUMI_ABI consteval auto get_index_of_field()
  requires(kumi::concepts::queryable_by_identifier<Id, T>)
  {
    return [&]<std::size_t... I>(std::index_sequence<I...>) {
      return kumi::_::index_of_tag<Id, kumi::element_t<I, T>...>::value;
    }(std::make_index_sequence<kumi::size_v<T>>{});
  }

  //====================================================================================================================
  //! @defgroup kumi_get_index_of_identifier kumi::get_index_of_identifier
  //! @ingroup kumi_utility
  //! @brief Helper to retrieve the index of a field in a product type by its displayed label
  //====================================================================================================================
  /**
    @ingroup kumi_get_index_of_identifier

    @note This function does not participate in overload resolution if no field whose displayed label matches L is
          present in the product type; if several fields display L, the lookup is ill-formed, as with duplicate type
          or tag lookups.

    @return the index of the element whose displayed label matches L in the product type if it exists
  **/
  //====================================================================================================================
  template<kumi::str L, kumi::concepts::product_type T>
  KUMI_ABI consteval auto get_index_of_identifier()
  requires(kumi::_::contains_labeled<L, T>())
  {
    return [&]<std::size_t... I>(std::index_sequence<I...>) {
      using id = kumi::_::identifier_of_label<std::integral_constant<kumi::str<L.size()>, L>, kumi::element_t<I, T>...>;
      return kumi::get_index_of_field<id, T>();
    }(std::make_index_sequence<kumi::size_v<T>>{});
  }
}
