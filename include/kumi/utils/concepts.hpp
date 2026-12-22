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
  namespace _
  {
    //==================================================================================================================
    // Concept machinery to make our algorithms SFINAE friendly
    //==================================================================================================================
    template<typename F, typename T, typename Seq> inline constexpr bool can_apply = false;

    template<typename F, typename T, std::size_t... N>
    inline constexpr bool can_apply<F, T, std::index_sequence<N...>> =
      std::invocable<F, kumi::stored_member_t<N, T>...>;

    template<typename F, typename T>
    concept supports_apply = can_apply<F, T, std::make_index_sequence<kumi::size_v<T>>>;

    template<typename F, typename T, typename Seq> inline constexpr bool can_nothrow_apply = false;

    template<typename F, typename T, std::size_t... N>
    inline constexpr bool can_nothrow_apply<F, T, std::index_sequence<N...>> =
      std::is_nothrow_invocable_v<F, kumi::stored_member_t<N, T>...>;

    template<typename F, typename T>
    concept supports_nothrow_apply = can_nothrow_apply<F, T, std::make_index_sequence<kumi::size_v<T>>>;

    template<std::size_t N, typename F, typename... Ts>
    inline constexpr bool can_call_ = std::invocable<F, kumi::stored_member_t<N, Ts>...>;

    template<typename F, typename Seq, typename... Ts> inline constexpr bool can_call = false;

    template<typename F, std::size_t... N, typename... Ts>
    inline constexpr bool can_call<F, std::index_sequence<N...>, Ts...> = (can_call_<N, F, Ts...> && ...);

    template<typename F, typename T, typename... Ts>
    concept supports_call = can_call<F, std::make_index_sequence<kumi::size_v<T>>, T, Ts...>;

    template<typename T, typename Seq> inline constexpr bool can_transpose = false;

    template<typename T, std::size_t... N>
    inline constexpr bool can_transpose<T, std::index_sequence<N...>> =
      (!kumi::is_product_type_v<std::remove_cvref_t<kumi::stored_member_t<N, T>>> && ...);

    template<typename T, std::size_t... N>
    requires(kumi::is_product_type_v<std::remove_cvref_t<kumi::stored_member_t<N, T>>> && ...)
    inline constexpr bool can_transpose<T, std::index_sequence<N...>> =
      ((kumi::size_v<kumi::stored_member_t<0, T>> == kumi::size_v<kumi::stored_member_t<N, T>>) && ...);
  }

  namespace concepts
  {
    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Product Type semantic

      A type `T` models `kumi::concepts::product_type` if it follows the standard tuple protocol and provides
      support for structured bindings. std::tuple_element and std::tuple_size should be well formed. The algorithms
      also call a function `%get<I>` found by argument-dependent lookup. That function is
      not part of the concept.

      ## Example types:
      + `kumi::tuple<...>;`
      + `kumi::array<...>;`
      + `std::tuple<...>;`
      + `std::array<...>;`
      + `std::pair<...>;`

      @see @ref kumi_product_type
    **/
    //==================================================================================================================
    template<typename T>
    concept product_type = kumi::is_product_type_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Record Type semantic

      A type `T` models `kumi::concepts::record_type` if it models kumi::concepts::product_type and if
      kumi::is_record_type_v is true for it, as for a type that declares `using is_record_type = void;`.

      ## Example types:
      + kumi::record<...>;

      @see @ref kumi_record_type
    **/
    //==================================================================================================================
    template<typename T>
    concept record_type = kumi::concepts::product_type<T> && kumi::is_record_type_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Power Type semantic

      A type `T` models `kumi::concepts::power_type` if it models `kumi::concepts::product_type`, exposes a
      `value_type` alias, and all its elements have one type, equal to `value_type` up to cv-qualifiers and reference.

      ## Example types:
      + kumi::array<...>;
      + `kumi::array<int&, 3>`
      + `kumi::array<int const, 3>`
      + `std::array<int const, 3>`

      @see @ref kumi_power_type, the power type `T^n` of the [Product Types](@ref kumi_product) page
    **/
    //==================================================================================================================
    template<typename T>
    concept power_type = kumi::concepts::product_type<T> && kumi::is_power_type_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type that exposes the members of a container

      A type `T` models `kumi::concepts::container` if it exposes the aliases `value_type` and `size_type` and the
      member functions `size()`, `begin()`, and `end()`, or if it is a C array.

      ## Example types:
      + `std::span<T,N>/std::span<T>`
      + `std::vector<T>;`
    **/
    //==================================================================================================================
    template<typename T>
    concept container = kumi::is_container_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a container whose size is known at compile time

      A type `T` models `kumi::concepts::static_container` if it models kumi::concepts::container and if
      kumi::has_static_size_v is true for it.

      ## Example types:
      + `std::span<T,N>;`
      + `std::array<T,N>;`
      + `T[N];`
    **/
    //==================================================================================================================
    template<typename T>
    concept static_container = kumi::concepts::container<T> && kumi::has_static_size_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type represents a Unit Type

      A type `T` models `kumi::concepts::unit_type` if it is a kumi::concepts::product_type with a size of 0 or
      if std::is_null_pointer_v returns true.

      @see @ref kumi_unit
    **/
    //==================================================================================================================
    template<typename T>
    concept unit_type =
      (kumi::concepts::product_type<T> && (kumi::size_v<T> == 0)) || std::is_null_pointer_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @brief index concept

      A type modeling `kumi::concepts::index` is a compile time integral type containing a value member convertible to
    size_t.

      ## Example types:
      + `std::integral_constant<T,10>;`
      + `kumi::index<10>;`
    **/
    //==================================================================================================================
    template<typename T>
    concept index = requires(T const& t) {
      { T::value } -> std::convertible_to<std::size_t>;
    };

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type represents a field

      A field type serves as a member of a kumi::record and can be retrieved by its label later.

      ## Example types:
      + `auto field = ("myfield"_id = 10);`
    **/
    //==================================================================================================================
    template<typename T>
    concept field = kumi::_::field<T>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type represents an identifier

      An identifier type is able to be bound to a value to create a kumi::concepts::field. It represents a type that
      can be used to retrieve a kumi::concepts::field from a kumi::concepts::product_type

      ## Example types:
      + `"my_identifier"_id;`
    **/
    //==================================================================================================================
    template<typename T>
    concept identifier = kumi::_::identifier<T>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a type can be used as sequence of projections in algorithms

      A type `T` models `kumi::projection_map` if it contains constant evaluable members which are themselves either
      integral types, identifiers or others `projection_map`.

      ## Example types :
      + std::index_sequence<...>;
      + kumi::projection_map<...>;
    **/
    //==================================================================================================================
    template<typename T>
    concept projection_map = kumi::is_projection_map_v<std::remove_cvref_t<T>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a type is suitable to be used as a projection

      A type `T` models `kumi::projection` if it models `kumi::projection_map` or `kumi::index`
      or `kumi::identifier`
    **/
    //==================================================================================================================
    template<typename T>
    concept projection = kumi::concepts::projection_map<T> || kumi::concepts::identifier<T> || kumi::concepts::index<T>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Product Type semantic and has a known size

      A type `T` models `kumi::concepts::sized_product_type<N>` if it models `kumi::concepts::product_type` and has
      exactly `N` elements.
    **/
    //==================================================================================================================
    template<typename T, std::size_t N>
    concept sized_product_type = kumi::concepts::product_type<T> && (kumi::size_v<T> == N);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Product Type semantic and has a size lower bound

      A type `T` models `kumi::concepts::sized_product_type_or_more<N>` if it models `kumi::concepts::product_type` and
    has at least `N` elements.
    **/
    //==================================================================================================================
    template<typename T, std::size_t N>
    concept sized_product_type_or_more = kumi::concepts::product_type<T> && (kumi::size_v<T> >= N);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Product Type semantic and is empty

      A type `T` models `kumi::concepts::empty_product_type` if it models `kumi::concepts::product_type` and has
      no elements.
    **/
    //==================================================================================================================
    template<typename T>
    concept empty_product_type = kumi::concepts::product_type<T> && (kumi::size_v<T> == 0);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type follows the Product Type semantic and is non-empty

      A type `T` models `kumi::concepts::non_empty_product_type` if it models `kumi::concepts::product_type` and has
      at least 1 element.
    **/
    //==================================================================================================================
    template<typename T>
    concept non_empty_product_type = kumi::concepts::product_type<T> && (kumi::size_v<T> != 0);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a product type whose elements all have the same type

      A type `T` models `kumi::concepts::homogeneous_product_type` if it models `kumi::concepts::power_type`, or if it
      models `kumi::concepts::product_type` and all its elements have the same type. A power type exposes a
      `value_type` alias, while a homogeneous product type need not: `kumi::tuple<float, float, float>` is
      homogeneous and is not a power type.

      ## Example types:
      + `kumi::tuple<float,float,float>;`
      + `kumi::array<int&,10>`
      + `std::array<int,10>;`
      + `std::pair<char,char>;`
    **/
    //==================================================================================================================
    template<typename T>
    concept homogeneous_product_type =
      kumi::concepts::power_type<T> ||
      (kumi::concepts::product_type<T> && kumi::is_homogeneous_v<std::remove_cvref_t<T>>);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if parameter pack contains a kumi::concepts::field.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept has_named_fields = (... || kumi::concepts::field<Ts>);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if parameter pack is only composed of kumi::concepts::field.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept fully_named = (... && kumi::concepts::field<Ts>);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a parameter pack only holds distinct types.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept uniquely_typed = (sizeof...(Ts) == 0) || (!kumi::concepts::has_named_fields<Ts...> &&
                                                      kumi::all_uniques_v<std::remove_cvref_t<Ts>...>);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a parameter pack only holds kumi::concepts::field with no duplicate names.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept uniquely_named = (sizeof...(Ts) == 0) || (kumi::concepts::has_named_fields<Ts...> &&
                                                      kumi::all_unique_names_v<std::remove_cvref_t<Ts>...>);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief  Concept specifying if a parameter pack only holds kumi::concepts::field with no duplicate kumi::str
              representation of their respective names.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept uniquely_labeled =
      (sizeof...(Ts) == 0) ||
      (kumi::concepts::fully_named<Ts...> &&
       (kumi::all_uniques_v<std::integral_constant<kumi::str<std::remove_cvref_t<Ts>::label().size()>,
                                                   std::remove_cvref_t<Ts>::label()>...>));

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a Type is present in a parameter pack.
    **/
    //==================================================================================================================
    template<typename T, typename... Ts>
    concept contains_type = kumi::_::index_of_type<T, Ts...>::value != kumi::_::invalid{};

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if the label of a type modeling kumi::concepts::identifier is present in the parameter
      pack. The label is considered present if a type in Ts modeling kumi::concepts::field is labeled with the same
      tag as the given identifier.
    **/
    //==================================================================================================================
    template<typename Name, typename... Ts>
    concept contains_identifier =
      kumi::concepts::identifier<Name> && kumi::_::index_of_tag<Name, Ts...>::value != kumi::_::invalid{};

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a label is present in the parameter pack. The label is considered present if a
      unique type in Ts modeling kumi::concepts::field displays it.
    **/
    //==================================================================================================================
    template<typename Label, typename... Ts>
    concept contains_label =
      kumi::_::label<Label> &&
      !std::same_as<kumi::_::identifier_of_label<std::remove_cvref_t<Label>, Ts...>, kumi::_::invalid>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if two types have matching named fields

      A type `T` models `kumi::concepts::equivalent<T,U>` if it is a kumi::concepts::product_type with the same number
      of fields as `U`, and each of them has a corresponding field in `U`. Corresponding field means that the labels
      of the fields in T matches those of U. For types without labels, only the sizes are compared.
    **/
    //==================================================================================================================
    template<typename T, typename U>
    concept equivalent = kumi::concepts::product_type<T> && kumi::concepts::product_type<U> &&
                         kumi::is_equivalent_v<std::remove_cvref_t<T>, std::remove_cvref_t<U>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a type is comparable for each of its components

      A type `T` models `kumi::concepts::equality_comparable<T,U>` if it's a kumi::concepts::product_type where each
      of its elements satisfies kumi::concepts::equality_comparable for all their respective elements.
    **/
    //==================================================================================================================
    template<typename T, typename U>
    concept equality_comparable = kumi::concepts::equivalent<T, U> &&
                                  kumi::is_equality_comparable_v<std::remove_cvref_t<T>, std::remove_cvref_t<U>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a pack of types follows the same semantic.

      A pack of type `Ts` models `kumi::concepts::follows_same_semantic` if all of the types are following the
      product type semantic and none follow the record type semantic or if they all follow the record type semantic.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept follows_same_semantic = ((kumi::concepts::product_type<Ts> && !kumi::concepts::record_type<Ts>) && ...) ||
                                    ((kumi::concepts::record_type<Ts> && ...));

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying whether the product types of a pack are compatible.

      A pack of types `T, Us...` models `kumi::concepts::compatible_product_types` if it models
      `kumi::concepts::follows_same_semantic` and if each type of `Us` models `kumi::concepts::equivalent` with `T`.
      The product types then all have the same size, and record types have the same field labels.
    **/
    //==================================================================================================================
    template<typename T, typename... Us>
    concept compatible_product_types =
      (kumi::concepts::follows_same_semantic<T, Us...> && (kumi::concepts::equivalent<T, Us> && ...));

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a type is a Monoid

      A type `M` models `kumi::concepts::monoid` if it has a static member `identity` and if a default-constructed `M`
      can be called with `identity` as both arguments.

      A monoid's operation is associative, and `identity` is its neutral element, so that
      `m(x, identity)` and `m(identity, x)` both equal `x`. Neither property is a requirement of the concept.

      The function objects of kumi::function that model it are:

      - [plus](@ref kumi_function_plus)
      - [multiplies](@ref kumi_function_multiplies)
      - [bit_and](@ref kumi_function_bit_and)
      - [bit_or](@ref kumi_function_bit_or)
      - [bit_xor](@ref kumi_function_bit_xor)
      - [logical_and](@ref kumi_function_logical_and)
      - [logical_or](@ref kumi_function_logical_or)

      @note The operation is not required to be commutative: `m(x, y)` and `m(y, x)` may differ.

      @groupheader{Example}

      @include doc/functional/custom_monoid.cpp
    **/
    //==================================================================================================================
    template<typename M>
    concept monoid = requires {
      { std::remove_cvref_t<M>::identity };
      { std::remove_cvref_t<M>{}(std::remove_cvref_t<M>::identity, std::remove_cvref_t<M>::identity) };
    };

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a product type can be queried via a `%get<type>`

      A type `T` models `kumi::concepts::queryable_by_type` if its fields are uniquely typed.
      For a `record_type` it inspects the underlying type of the fields.
    **/
    //==================================================================================================================
    template<typename Type, typename T>
    concept queryable_by_type =
      kumi::concepts::product_type<T> &&
      kumi::_::can_query<kumi::_::index_of_type, Type, T, std::make_index_sequence<kumi::size_v<T>>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a product type can be queried via a `%get<identifier>`

      A type `T` models `queryable_by_identifier` if it's a kumi::concepts::product_type with its elements modeling
      kumi::concepts::uniquely_named and a field with the same identifier as the template parameter `Id` can be found
      inside.
    **/
    //==================================================================================================================
    template<typename Id, typename T>
    concept queryable_by_identifier =
      kumi::concepts::identifier<Id> && kumi::concepts::product_type<T> &&
      kumi::_::can_query<kumi::_::index_of_tag, Id, T, std::make_index_sequence<kumi::size_v<T>>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying if a product type can be queried via a `%get<label>`

      A type `T` models `queryable_by_label` if it's a kumi::concepts::product_type and a unique field displaying
      the template parameter `L` can be found inside.
    **/
    //==================================================================================================================
    template<typename L, typename T>
    concept queryable_by_label =
      kumi::concepts::product_type<T> && kumi::_::label<L> &&
      kumi::_::can_query<kumi::_::identifier_of_label, L, T, std::make_index_sequence<kumi::size_v<T>>>;

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying that a pack is composed of kumi::concepts::product_type

      @note It is used for proper subsumption in packs.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept product_types = sizeof...(Ts) > 0 && (kumi::concepts::product_type<Ts> && ...);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a non-empty pack of types that all model kumi::concepts::power_type

      @note It is used for proper subsumption in packs.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept power_types = kumi::concepts::product_types<Ts...> && (kumi::concepts::power_type<Ts> && ...);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying a non-empty pack of types that all model kumi::concepts::record_type

      @note It is used for proper subsumption in packs.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept record_types = kumi::concepts::product_types<Ts...> && (kumi::concepts::record_type<Ts> && ...);

    //==================================================================================================================
    /**
      @ingroup kumi_concepts
      @brief Concept specifying that a pack is composed of kumi::concepts::homogeneous_product_type all of which share
      the same type.

      @note It is used for proper subsumption in packs.
    **/
    //==================================================================================================================
    template<typename... Ts>
    concept uniform_product_types = kumi::concepts::product_types<Ts...> && kumi::are_uniform_product_types_v<Ts...>;
  }

#ifndef KUMI_DOXYGEN_INVOKED
  // As we are lacking a proper mechanism to find the least restrictive subtype, we fallback to a specializable trait
  template<typename... Ts>
  requires(concepts::product_types<Ts...>)
  struct common_product_type<Ts...>
  {
    using type = kumi::tuple<>;
  };

  template<typename... Rs>
  requires(concepts::record_types<Rs...>)
  struct common_product_type<Rs...>
  {
    using type = kumi::record<>;
  };

  // The power_type constraint subsumes the plain product_type one (power_type <: product_type), so this
  // specialization wins for arrays while heterogeneous tuples / records still fall back to the tuple<> one.
  template<typename... Ps>
  requires(concepts::power_types<Ps...> && (kumi::concepts::uniform_product_types<Ps...>))
  struct common_product_type<Ps...>
  {
    using type = kumi::array<>;
  };
#endif
}
