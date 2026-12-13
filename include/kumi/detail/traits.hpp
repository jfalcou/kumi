//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi::_
{
  //====================================================================================================================
  // Compile-time dispatch cases for some algorithm implementations.
  //====================================================================================================================
  enum class case_
  {
    normal,
    indexed,
    field
  };

  //====================================================================================================================
  // Undefined type on purpose, used as a fallback for template specialization
  //====================================================================================================================
  template<typename...> struct undefined;

  template<std::size_t I, typename T> struct tuple_element;

#if defined(KUMI_HAS_TYPE_PACK_ELEMENT)
  template<std::size_t I, typename... Ts> struct tuple_element<I, kumi::tuple<Ts...>>
  {
    using type = __type_pack_element<I, Ts...>;
  };

  template<std::size_t I, typename... Ts> struct tuple_element<I, kumi::record<Ts...>>
  {
    using type = __type_pack_element<I, Ts...>;
  };
#else
  template<typename Head, typename... Tail> struct tuple_element<0, kumi::tuple<Head, Tail...>>
  {
    using type = Head;
  };

  template<std::size_t I, typename Head, typename... Tail> struct tuple_element<I, kumi::tuple<Head, Tail...>>
  {
    using type = typename tuple_element<I - 1, kumi::tuple<Tail...>>::type;
  };

  template<std::size_t I, typename... Ts> struct tuple_element<I, kumi::record<Ts...>>
  {
    using type = typename tuple_element<I, kumi::tuple<Ts...>>::type;
  };
#endif

  template<std::size_t I, typename T, std::size_t N> struct tuple_element<I, kumi::array<T, N>>
  {
    using type = T;
  };

  template<std::size_t I, typename T> using tuple_element_t = typename tuple_element<I, T>::type;

  //====================================================================================================================
  // Helpers for uniqueness checking
  //====================================================================================================================
  template<std::size_t I, typename T>
  extern std::integral_constant<std::size_t, I> index_or_key; // NOSONAR - S5421: Extern template variable is fine

  template<std::size_t I, kumi::_::field T> extern kumi::_::identifier_of_t<T> index_or_key<I, T>; // NOSONAR

  template<std::size_t I, typename T> using index_or_key_t = decltype(index_or_key<I, T>);

  /// Used to detect duplicate types in a pack by enabling unique conversion overload resolution.
  template<std::size_t I, typename T> struct unique
  {
    // Helps doxygen parsing the file correctly
    using type = std::type_identity<T>;
    using idx = std::integral_constant<std::size_t, I>;

    explicit(false) operator type();
    explicit(false) operator idx();

    template<typename U>
    requires(std::same_as<T, U>)
    std::integral_constant<std::size_t, I> operator()(U const&);
  };

  /// Named variant of unique
  template<std::size_t I, kumi::_::field T> struct unique<I, T>
  {
    // Helps doxygen parsing the file correctly
    using type = std::type_identity<T>;
    using idx = kumi::_::identifier_of_t<T>;

    explicit(false) operator type();
    explicit(false) operator idx();

    template<typename U>
    requires(std::same_as<kumi::_::type_of_t<T>, U>)
    std::integral_constant<std::size_t, I> operator()(U const&);

    std::integral_constant<std::size_t, I> operator()(kumi::_::identifier_of_t<T> const&);

    template<kumi::_::label U>
    requires(U::value == std::remove_cvref_t<T>::label())
    kumi::_::identifier_of_t<T> operator()(U const&);
  };

  /// Concept checking if a type T can be considered a set with respect to the given keys
  template<typename T, typename... Keys>
  concept is_set = requires { (void(static_cast<Keys&&>(kumi::declval<T>())), ...); };

  //====================================================================================================================
  // Helper type for types behavior detection, only one type to instantiate for all traits
  //====================================================================================================================
  template<typename Seq, typename... Ts> struct family;

  template<std::size_t... I, typename... Ts> struct family<std::index_sequence<I...>, Ts...> : kumi::_::unique<I, Ts>...
  {
    using kumi::_::unique<I, Ts>::operator()...;
    kumi::_::invalid operator()(...);

    template<typename Ref> using type = decltype(kumi::declval<family>()(kumi::declval<Ref>()));
  };

  template<typename... Ts> using make_family = family<std::index_sequence_for<Ts...>, Ts...>;

  //====================================================================================================================
  // Helper variables for properties detection on families
  //====================================================================================================================
  template<typename T> inline constexpr bool is_set_v = false;

  template<std::size_t... I, typename... Ts>
  inline constexpr bool is_set_v<kumi::_::family<std::index_sequence<I...>, Ts...>> =
    kumi::_::is_set<kumi::_::family<std::index_sequence<I...>, Ts...>, std::type_identity<Ts>...>;

  template<typename T> inline constexpr bool is_map_v = false;

  template<std::size_t... I, typename... Ts>
  inline constexpr bool is_map_v<kumi::_::family<std::index_sequence<I...>, Ts...>> =
    kumi::_::is_set<kumi::_::family<std::index_sequence<I...>, Ts...>, kumi::_::index_or_key_t<I, Ts>...>;

  template<typename T, typename... Ts> inline constexpr bool same_mapping_v = false;

  template<std::size_t... I, typename... Ts, typename... Us>
  inline constexpr bool same_mapping_v<kumi::_::family<std::index_sequence<I...>, Ts...>, Us...> =
    kumi::_::is_set<kumi::_::family<std::index_sequence<I...>, Ts...>, kumi::_::index_or_key_t<I, Us>...>;

  //====================================================================================================================
  // Helper meta functions to access a field index by Type
  //====================================================================================================================
  template<typename Ref, typename... Fields>
  using index_of_type = typename kumi::_::make_family<Fields...>::template type<Ref>;

  //====================================================================================================================
  // Helper meta functions to access a field index by Value (Tag)
  //====================================================================================================================
  template<typename Ref, typename... Fields>
  using index_of_tag = typename kumi::_::make_family<Fields...>::template type<kumi::_::tag_of_t<Ref>>;

  //====================================================================================================================
  // Helper meta functions to access a field identifier by Label (Displayed name)
  //====================================================================================================================
  // A hit whose identifier type is kumi::_::invalid is indistinguishable from a miss: such identifiers are not
  // retrievable by label.
  template<typename Ref, typename... Fields>
  using identifier_of_label = typename kumi::_::make_family<Fields...>::template type<Ref>;

  template<template<typename...> typename Meta, typename Target, typename PT, typename Seq>
  inline constexpr bool can_query = false;

  template<template<typename...> typename Meta, typename Target, typename PT, std::size_t... I>
  inline constexpr bool can_query<Meta, Target, PT, std::index_sequence<I...>> =
    !std::same_as<Meta<Target, std::tuple_element_t<I, PT>...>, kumi::_::invalid>;
}
