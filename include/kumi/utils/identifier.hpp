//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  template<typename T> struct only_t
  {
    template<typename U> static constexpr bool value = std::same_as<T, U>;
  };

  template<template<class> typename Traits> struct traits_check
  {
    template<typename U> static constexpr bool value = Traits<U>::value;
  };

  //====================================================================================================================
  //! @defgroup kumi_only kumi::only
  //! @ingroup kumi_utility
  //! @brief Option restricting an identifier to values of a single stored type `T`.
  //====================================================================================================================
  /**
    @ingroup kumi_only

    A kumi::field stores a value of type `U` as `std::unwrap_ref_decay_t<U>`. The identifier accepts the value only if
    this stored type is `T`. Assigning any other value to the identifier is ill-formed.

    @tparam T Type stored in the resulting field.

    @include doc/infra/only.cpp
  **/
  //====================================================================================================================
  template<typename T> inline constexpr kumi::only_t<T> only = {};

  //====================================================================================================================
  //! @defgroup kumi_if_ kumi::if_
  //! @ingroup kumi_utility
  //! @brief Option restricting an identifier to values whose stored type satisfies the trait `Traits`.
  //====================================================================================================================
  /**
    @ingroup kumi_if_

    A kumi::field stores a value of type `U` as `std::unwrap_ref_decay_t<U>`. The identifier accepts the value only if
    this stored type satisfies `Traits`. Assigning any other value to the identifier is ill-formed.

    @tparam Traits Trait applied to the type stored in the resulting field.

    @include doc/infra/checked.cpp
  **/
  //====================================================================================================================
  template<template<class> typename Traits> inline constexpr traits_check<Traits> if_ = {};

  template<typename ID, typename Check = void> struct identifier;

  template<typename ID> struct identifier<ID, void>
  {
    using type = std::remove_cvref_t<ID>;

    constexpr identifier() noexcept = default;

    constexpr identifier(ID const&) noexcept {}

    template<typename T> constexpr kumi::field<type, std::unwrap_ref_decay_t<T>> operator=(T&& v) const noexcept
    {
      return {KUMI_FWD(v)};
    }

    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
                                                         identifier const&) noexcept
    {
      return os << kumi::_::make_str(type{});
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_utility
    @class    identifier
    @brief    identifier definition class

    kumi::identifier defines an identifier, i.e. an entity that can receive values and can be stored as part of a
    product type. It is defined by a unique type ID which can be an actual type or generated from kumi::name and an
    optional checking operations that will validate the value passed to the identifier is acceptable.

    kumi::identifier can also be used to define custom identifier type with specific behavior.

    @tparam ID    identifier type being defined
    @tparam Checker Potential type checker meta-function. By default, this is `void` to notify no check is performed.

    @include doc/infra/regular.cpp
  **/
  //====================================================================================================================
  template<typename ID, typename Checker> struct identifier
  {
    //! @brief Derived identifier type
    using type = identifier<ID, Checker>;

    //! A checked field str representation is the underlying type, checker is ignored
    friend constexpr kumi::_::str_like auto to_str(identifier const&) { return kumi::_::make_str(ID{}); }

    //! @brief Default constructor
    constexpr identifier() noexcept = default;

    //==================================================================================================================
    /**
      @brief Constructs an identifier from an ID and a checker type.

      @param id     Identifier of the identifier.
      @param check  Object performing the compile-time verification of the identifier's value.

      @include doc/infra/only.cpp
    **/
    //==================================================================================================================
    constexpr identifier([[maybe_unused]] ID const& id, [[maybe_unused]] Checker const& check) noexcept {}

    //==================================================================================================================
    /**
      @brief Assignment of a value to an identifier

      Binds a value to the current kumi::identifier and returns a field instance.

      @param v Bound value
      @return A kumi::field binding the identifier to `v`.

      @code
      #include <kumi/kumi.hpp>
      #include <iostream>

      int main()
      {
        using namespace kumi::literals;
        std::cout << ("value"_id = 42.1337) << "\n";
      }
      @endcode
    **/
    //==================================================================================================================
    template<typename T>
    requires(Checker::template value<std::unwrap_ref_decay_t<T>> && std::convertible_to<T, std::unwrap_ref_decay_t<T>>)
    constexpr auto operator=(T&& v) const noexcept -> kumi::field<type, std::unwrap_ref_decay_t<T>>
    {
      return {KUMI_FWD(v)};
    }

    template<typename T> constexpr kumi::field<type, std::unwrap_ref_decay_t<T>> operator=(T&& v) const = delete;

    //! @related kumi::identifier
    //! @brief Output stream insertion
    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
                                                         identifier const&) noexcept
    {
      return os << kumi::_::make_str(identifier{});
    }
  };

  template<typename ID> identifier(ID const&) -> identifier<ID>;
  template<typename ID, typename Checker> identifier(ID const&, Checker const&) -> identifier<ID, Checker>;

  //====================================================================================================================
  /**
    @ingroup kumi_utility
    @class    name
    @brief Compile-time text based identifier
    @tparam ID Compile-time string representing an identifier
  **/
  //====================================================================================================================
  template<kumi::str ID> struct name
  {
    //! @brief Derived identifier type
    using type = name<ID>;

    //! Text representation of a name, as a kumi::str
    friend constexpr kumi::_::str_like auto to_str(name const&) { return ID; }

    //==================================================================================================================
    /**
      @brief Assignment of a value to an identifier

      Binds a value to the current name and returns a kumi::field instance.

      @param v Bound value
      @return A kumi::field binding the identifier to `v`.
    **/
    //==================================================================================================================
    template<typename T> constexpr auto operator=(T&& v) const noexcept -> kumi::field<type, std::unwrap_ref_decay_t<T>>
    {
      return {KUMI_FWD(v)};
    }

    //! @related kumi::name
    //! @brief Output stream insertion
    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, name const&) noexcept
    {
      return os << ID;
    }
  };

  //! identifier comparison
  template<kumi::concepts::identifier L, kumi::concepts::identifier R>
  KUMI_ABI constexpr bool operator==(L const&, R const&)
  {
    return std::same_as<std::remove_cvref_t<L>, std::remove_cvref_t<R>>;
  }

  namespace _
  {
    // MSVC workaround for get<>
    // MSVC evaluates require clauses before checking the type of NTTPs
    template<auto N, typename... Ts> consteval auto contains_identifier()
    {
      if constexpr (std::integral<std::remove_cvref_t<decltype(N)>>) return false;
      else if constexpr (kumi::concepts::index<decltype(N)>) return false;
      else if constexpr (kumi::concepts::identifier<std::remove_cvref_t<decltype(N)>>) return false;
      else if constexpr (!kumi::_::str_like<decltype(N)>) return false;
      else return kumi::concepts::contains_label<std::integral_constant<kumi::str<N.size()>, N>, Ts...>;
    }

    // EDG 26.3 workaround: materialises the integral_constant<str> key in an ordinary consteval body, never in a
    // requires clause.
    template<kumi::str N, typename T> consteval auto contains_labeled()
    {
      return kumi::concepts::queryable_by_label<std::integral_constant<kumi::str<N.size()>, N>, T>;
    }
  }
}
