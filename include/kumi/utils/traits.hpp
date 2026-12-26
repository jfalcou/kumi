//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  //====================================================================================================================
  //! @defgroup kumi_is_product_type_v kumi::is_product_type_v
  //! @ingroup kumi_generic_traits
  //! @brief Detects if a type follows the tuple protocol.
  //====================================================================================================================
  /**
    @ingroup kumi_is_product_type_v

    @tparam T Type to inspect

    To be treated like a product_type, a user defined type must follow the tuple protocol defined
    in the standard.

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_product_type;
    }
    @endcode
    ## Example:
    @godbolt{doc/tuple/api/adapt.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T> inline constexpr bool is_product_type_v = kumi::_::tuple_like<std::remove_cvref_t<T>>;

  template<typename T> struct is_product_type
  {
    static constexpr bool value = kumi::is_product_type_v<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_is_record_type_v kumi::is_record_type_v
  //! @ingroup kumi_generic_traits
  //! @brief Opt-in traits for types behaving like a kumi::record_type
  //====================================================================================================================
  /**
    @ingroup kumi_is_record_type_v

    @tparam T Type to inspect

    To be treated like a record, a user defined type must support structured bindings as well as
    the kumi::record_type semantic.

    This can be done in two ways:
      - exposing an internal `is_record_type` type that evaluates to `void`
      - specializing the `kumi::is_record_type_v` inline variable so that it evaluates to `true` for the type

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_record_type;
    }
    @endcode
    ## Example:
    @godbolt{doc/record/api/adapt.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T>
  inline constexpr bool is_record_type_v =
    requires { typename T::is_record_type; } && kumi::_::tuple_like<std::remove_cvref_t<T>>;

  template<typename T> struct is_record_type
  {
    static constexpr bool value = kumi::is_record_type_v<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_is_power_type_v kumi::is_power_type_v
  //! @ingroup kumi_generic_traits
  //! @brief Detects if a type behaves like a kumi::concepts::power_type.
  //====================================================================================================================
  /**
    @ingroup kumi_is_power_type_v

    @tparam T Type to inspect

    A user-defined type is a power type if it follows the tuple protocol, exposes a `value_type` alias, and all its
    elements have one type, equal to `value_type` up to cv-qualifiers and reference. No specialization of
    kumi::is_power_type_v is needed.

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_power_type;
    }
    @endcode
    ## Example:
    @godbolt{doc/array/api/adapt.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T> inline constexpr bool is_power_type_v = kumi::_::array_like<std::remove_cvref_t<T>>;

  template<typename T> struct is_power_type
  {
    static constexpr bool value = kumi::is_power_type_v<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_size_v kumi::size_v
  //! @ingroup kumi_generic_traits
  //! @brief Computes the number of elements of a kumi::concepts::product_type.
  //====================================================================================================================
  /**
    @ingroup kumi_size_v

    @tparam T kumi::concepts::product_type to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct size;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T> inline constexpr std::size_t size_v = std::tuple_size<std::remove_cvref_t<T>>::value;

  template<typename T> struct size
  {
    static constexpr std::size_t value = kumi::size_v<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_element_t kumi::element_t
  //! @ingroup kumi_generic_traits
  //! @brief Provides indexed access to the types of the elements of a kumi::concepts::product_type.
  //====================================================================================================================
  /**
    @ingroup kumi_element_t

    The references and cv-qualifiers of the type of the element are kept.

    @note The type of an element of a record type is a kumi::field, whose value type is given by kumi::stored_element_t.

    @tparam I Index of the type to retrieve
    @tparam T kumi::concepts::product_type to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<std::size_t I, typename T> struct element;
    }
    @endcode
  **/
  //====================================================================================================================
  template<std::size_t I, typename T> using element_t = std::tuple_element_t<I, std::remove_cvref_t<T>>;

  template<std::size_t I, typename T> struct element
  {
    using type = kumi::element_t<I, T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_member_t kumi::member_t
  //! @ingroup kumi_generic_traits
  //! @brief Computes the return type of a call to kumi::get.
  //====================================================================================================================
  /**
    @ingroup kumi_member_t

    @note On a record type, this type is a reference to a kumi::field, and kumi::stored_member_t gives the type of its
          value.

    @tparam I Index of the type to retrieve
    @tparam T kumi::concepts::product_type to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<std::size_t I, typename T> struct member;
    }
    @endcode
  **/
  //====================================================================================================================
  template<std::size_t I, typename T> using member_t = decltype(get<I>(kumi::declval<T&&>()));

  template<std::size_t I, typename T> struct member
  {
    using type = kumi::member_t<I, T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_field_of_t kumi::field_of_t
  //! @ingroup kumi_generic_traits
  //! @brief Computes the return type of a call to kumi::get with the identifier of a field.
  //====================================================================================================================
  /**
    @ingroup kumi_field_of_t

    The identifier of `Field` selects the element of `T` by name, as the index of kumi::stored_member_t selects
    it by position.

    @tparam Field A kumi::field describing the sought identifier, its value type being ignored
    @tparam T     The product type to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename Field, typename T> struct field_of;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename Field, typename T>
  using field_of_t = decltype(get<kumi::_::identifier_of_t<Field>{}>(kumi::declval<T&&>()));

  template<typename Field, typename T> struct field_of
  {
    using type = kumi::field_of_t<Field, T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_is_comparable_v kumi::is_comparable_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if the expression `u == v` is well-formed.
  //====================================================================================================================
  /**
    @ingroup kumi_is_comparable_v

    @tparam U The type on the left of `==`
    @tparam V The type on the right of `==`
  **/
  //====================================================================================================================
  template<typename U, typename V>
  inline constexpr bool is_comparable_v = requires(U u, V v) {
    { u == v };
  };

  //====================================================================================================================
  //! @defgroup kumi_is_ordered_v kumi::is_ordered_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if the expression `a < b` is well-formed.
  //====================================================================================================================
  /**
    @ingroup kumi_is_ordered_v

    @tparam U The type on the left of `<`
    @tparam V The type on the right of `<`
  **/
  //====================================================================================================================
  template<typename U, typename V>
  inline constexpr bool is_ordered_v = requires(U const& a, V const& b) {
    { a < b };
  };
}

namespace kumi
{
  //====================================================================================================================
  //! @defgroup kumi_is_container_v kumi::is_container_v
  //! @ingroup kumi_generic_traits
  //! @brief Traits detecting types behaving like a kumi::container.
  //====================================================================================================================
  /**
    @ingroup kumi_is_container_v

    @tparam T Type to inspect

    To be treated like a container, a user defined type must expose general container utilities. Those being:
      - the aliases `value_type` and `size_type`.
      - the member functions `size()`, `begin()`, and `end()`.

    @note Standard C arrays are considered container types.

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_container;
    }
    @endcode

    ## Example:
    @godbolt{doc/infra/containers.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T> inline constexpr bool is_container_v = kumi::_::container_like<T>;

  template<typename T, std::size_t N> inline constexpr bool is_container_v<T[N]> = true;

  template<typename T> struct is_container
  {
    static constexpr bool value = kumi::is_container_v<T>;
  };

  namespace _
  {
    template<typename T> inline constexpr std::size_t container_size_ = kumi::_::invalid{};

    template<template<class, std::size_t> typename Container, typename T, std::size_t N>
    requires kumi::_::container_like<Container<T, N>> && (N != static_cast<std::size_t>(-1)) &&
               (!kumi::_::has_tuple_size<Container<T, N>>)
    inline constexpr std::size_t container_size_<Container<T, N>> = N;

    template<typename T>
    requires kumi::_::container_like<T> && kumi::_::has_tuple_size<T>
    inline constexpr std::size_t container_size_<T> = std::tuple_size<T>::value;

    template<typename T, std::size_t N> inline constexpr std::size_t container_size_<T[N]> = N;
  }

  //====================================================================================================================
  //! @defgroup kumi_container_size_v kumi::container_size_v
  //! @ingroup kumi_generic_traits
  //! @brief Returns the statically known number of elements of a kumi::concepts::container.
  //====================================================================================================================
  /**
    @ingroup kumi_container_size_v

    The result is meaningful only if kumi::has_static_size_v is true for `T`.

    @tparam T kumi::concepts::container to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct container_size;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T> inline constexpr std::size_t container_size_v = kumi::_::container_size_<std::remove_cvref_t<T>>;

  template<typename T> struct container_size
  {
    static constexpr std::size_t value = kumi::container_size_v<T>;
  };

  namespace _
  {
    template<typename T>
    extern kumi::_::undefined<T> container_type; // NOSONAR - S5421: Extern template variable is fine

    template<typename T>
    requires(kumi::_::container_like<T>)
    extern typename T::value_type container_type<T>; // NOSONAR - S5421: Extern template variable is fine

    template<typename T, std::size_t N> extern T container_type<T[N]>; // NOSONAR
  }

  //====================================================================================================================
  //! @defgroup kumi_container_type_t kumi::container_type_t
  //! @ingroup kumi_generic_traits
  //! @brief Provides access to the type of the elements of a kumi::concepts::container.
  //====================================================================================================================
  /**
    @ingroup kumi_container_type_t

    The result is the `value_type` of the container, or the type of the elements of a C array without cv-qualifiers.

    @tparam T kumi::concepts::container to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct container_type;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T> using container_type_t = decltype(kumi::_::container_type<std::remove_cvref_t<T>>);

  template<typename T> struct container_type
  {
    using type = kumi::container_type_t<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_has_static_size_v kumi::has_static_size_v
  //! @ingroup kumi_generic_traits
  //! @brief Detects if a given kumi::container instance size is static
  //====================================================================================================================
  /**
    @ingroup kumi_has_static_size_v

    The trait is true for:
      - a C array.
      - a kumi::concepts::container with a `std::tuple_size` specialization, which gives its size, such as
        `std::array<T, N>`.
      - any other kumi::concepts::container of the form `Container<T, N>` with `N` other than `std::dynamic_extent`,
        such as `std::span<T, N>`.

    @tparam T kumi::concepts::container to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct has_static_size;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T>
  inline constexpr bool has_static_size_v{
    (!std::same_as<std::integral_constant<std::size_t, kumi::container_size_v<T>>, kumi::_::invalid>)};

  template<typename T, std::size_t N> inline constexpr bool has_static_size_v<T[N]> = true;

  template<typename T> struct has_static_size
  {
    static constexpr bool value = kumi::has_static_size_v<T>;
  };
}

namespace kumi
{
  namespace _
  {
    template<typename T, typename Seq> inline constexpr bool homogeneous_ = false;

    template<typename T> inline constexpr bool homogeneous_<T, std::index_sequence<>> = false;

    template<typename T, std::size_t... I>
    inline constexpr bool homogeneous_<T, std::index_sequence<I...>>{(sizeof...(I) == 1) ||
                                                                     kumi::_::all_the_same<kumi::element_t<I, T>...>};
  }

  //====================================================================================================================
  //! @defgroup kumi_is_homogeneous_v kumi::is_homogeneous_v
  //! @ingroup kumi_generic_traits
  //! @brief Detects if a given kumi::product_type instance is homogeneous
  //====================================================================================================================
  /**
    @ingroup kumi_is_homogeneous_v

    @tparam T kumi::product_type to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_homogeneous;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T> inline constexpr bool is_homogeneous_v = false;

  template<typename T>
  requires(kumi::is_product_type_v<T> && !kumi::is_record_type_v<T>)
  inline constexpr bool is_homogeneous_v<T> = requires { requires T::is_homogeneous; } || kumi::is_container_v<T> ||
                                              kumi::_::homogeneous_<T, std::make_index_sequence<kumi::size_v<T>>>;

  template<typename T> struct is_homogeneous
  {
    static constexpr bool value = kumi::is_homogeneous_v<T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_is_projection_map_v kumi::is_projection_map_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if a type can be used as a kumi::projection_map
  //====================================================================================================================
  /**
    @ingroup kumi_is_projection_map_v

    @tparam T The type to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T> struct is_projection_map;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T> inline constexpr bool is_projection_map_v = requires { T::is_projection_map; };

  // An index sequence is a one dimensional projection map
  template<std::size_t... I> inline constexpr bool is_projection_map_v<std::index_sequence<I...>> = true;

  template<typename T> struct is_projection_map
  {
    static constexpr bool value = kumi::is_projection_map_v<T>;
  };

  namespace _
  {
    template<std::size_t I, typename T> using member_at = kumi::_::identifier_of_t<kumi::element_t<I, T>>;

    template<std::size_t I, typename T>
    extern kumi::member_t<I, T> stored_member; // NOSONAR - S5421: Extern template variable is fine

    template<std::size_t I, typename T>
    requires(kumi::is_record_type_v<std::remove_cvref_t<T>>)
    extern decltype(get<kumi::_::member_at<I, T>{}>(kumi::declval<T&&>())) stored_member<I, T>; // NOSONAR
  }

  //====================================================================================================================
  //! @defgroup kumi_stored_member_t kumi::stored_member_t
  //! @ingroup kumi_generic_traits
  //! @brief Computes the return type of a call to kumi::get, with the field of a record type unwrapped.
  //====================================================================================================================
  /**
    @ingroup kumi_stored_member_t

    @note Is equivalent to kumi::member_t on product types that are not record types.

    @tparam I Index of the type to retrieve
    @tparam T kumi::concepts::product_type to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<std::size_t I, typename T> struct stored_member;
    }
    @endcode
  **/
  //====================================================================================================================
  template<std::size_t I, typename T> using stored_member_t = decltype(kumi::_::stored_member<I, T>);

  template<std::size_t I, typename T> struct stored_member
  {
    using type = kumi::stored_member_t<I, T>;
  };

  namespace _
  {
    template<std::size_t I, typename T>
    extern kumi::element_t<I, T> stored_element; // NOSONAR - S5421: Extern template variable is fine

    template<std::size_t I, typename T>
    requires(kumi::is_record_type_v<std::remove_cvref_t<T>>)
    extern typename kumi::element_t<I, T>::type stored_element<I, T>; // NOSONAR
  }

  //====================================================================================================================
  //! @defgroup kumi_stored_element_t kumi::stored_element_t
  //! @ingroup kumi_record_traits
  //! @brief Provides indexed access to the element types of a product type, with the field of a record type unwrapped.
  //====================================================================================================================
  /**
    @ingroup kumi_stored_element_t

    The references and cv-qualifiers of the type of the element are kept.

    @note Is equivalent to kumi::element_t on product types that are not record types.

    @tparam I Index of the type to retrieve
    @tparam T kumi::concepts::product_type to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<std::size_t I, typename T> struct stored_element;
    }
    @endcode
  **/
  //====================================================================================================================
  template<std::size_t I, typename T> using stored_element_t = decltype(kumi::_::stored_element<I, T>);

  template<std::size_t I, typename T> struct stored_element
  {
    using type = kumi::stored_element_t<I, T>;
  };

  //====================================================================================================================
  //! @defgroup kumi_is_instance_of_v kumi::is_instance_of_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if two types are instances of the same template.
  //====================================================================================================================
  /**
    @ingroup kumi_is_instance_of_v

    The parameters of the template are either all types, all values, or a type followed by a value, as in `std::array`
    or kumi::array. The result is false for a type `T` or `U` with a reference or a cv-qualifier.

    @tparam T The type to inspect
    @tparam U An instance of the target template

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T, typename U> struct is_instance_of;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T, typename U> inline constexpr bool is_instance_of_v = false;

  template<template<typename...> class T, typename... Args1, typename... Args2>
  inline constexpr bool is_instance_of_v<T<Args1...>, T<Args2...>> = true;

  template<template<auto...> class T, auto... Args1, auto... Args2>
  inline constexpr bool is_instance_of_v<T<Args1...>, T<Args2...>> = true;

  template<template<typename, auto> class T, typename A1, auto N1, typename A2, auto N2>
  inline constexpr bool is_instance_of_v<T<A1, N1>, T<A2, N2>> = true;

  template<typename T, typename U> struct is_instance_of
  {
    static constexpr bool value = kumi::is_instance_of_v<T, U>;
  };

  //====================================================================================================================
  /**
    @ingroup kumi_generic_traits
    @brief    Computes the product type whose builder builds the result of an algorithm on several product types.

    kumi::cat, kumi::zip, and the other algorithms that combine the elements of several product types build their
    result with the kumi::builder of `kumi::common_product_type_t<Ts...>` and create no object of that type. kumi::map
    uses the builder of its first input instead.

    The trait compares the types as given, and these algorithms pass them without reference or cv-qualifiers. The type
    depends on the types of the pack:

    - When the types are all the same product type, or all instances of one template (see kumi::is_instance_of_v),
      the type is the first of them, without reference or cv-qualifiers.
    - Otherwise, when they are all record types, it is `kumi::record<>`.
    - Otherwise, when they are all power types with one element type for the whole pack, it is `kumi::array<>`.
    - Otherwise, when they are all product types, it is `kumi::tuple<>`.

    The trait can be specialized for other product types. A partial specialization for the instances of a class
    template `V` spells out the first instance separately, as `common_product_type<V<T, N>, V<T, M>...>`, since the form
    `common_product_type<V<T, N>...>` is ambiguous with the specializations of **KUMI**.

    @note If the pack is empty, there is no common product type to build and the type alias is not defined.

    @tparam Ts The product types to inspect

    ## Helper type
    @code
    namespace kumi
    {
      template<typename... Ts> using common_product_type_t = typename common_product_type<Ts...>::type;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename... Ts> struct common_product_type;

  template<typename T, typename... Ts>
  requires(kumi::is_product_type_v<T> && (kumi::is_product_type_v<Ts> && ...) &&
           ((std::same_as<T, Ts> && ...) || (kumi::is_instance_of_v<T, Ts> && ...)))
  struct common_product_type<T, Ts...>
  {
    using type = std::remove_cvref_t<T>;
  };

  template<typename... Ts> using common_product_type_t = typename common_product_type<Ts...>::type;

  //====================================================================================================================
  //! @defgroup kumi_all_uniques_v kumi::all_uniques_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if a parameter pack only contains distinct types.
  //====================================================================================================================
  /**
    @ingroup kumi_all_uniques_v

    @tparam Ts The types to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename... Ts> struct all_uniques;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename... Ts> inline constexpr bool all_uniques_v = kumi::_::is_set_v<kumi::_::make_family<Ts...>>;

  template<typename... Ts> struct all_uniques
  {
    static constexpr bool value = kumi::all_uniques_v<Ts...>;
  };

  //====================================================================================================================
  //! @defgroup kumi_all_unique_names_v kumi::all_unique_names_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if the kumi::field types of a parameter pack have distinct identifiers.
  //====================================================================================================================
  /**
    @ingroup kumi_all_unique_names_v

    A type that is not a kumi::field is ignored, and a pack without any kumi::field evaluates to true.

    @note Distinct identifiers can have the same label, which kumi::concepts::uniquely_labeled detects.

    @tparam Ts The types to inspect

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename... Ts> struct all_unique_names;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename... Ts> inline constexpr bool all_unique_names_v = kumi::_::is_map_v<kumi::_::make_family<Ts...>>;

  template<typename... Ts> struct all_unique_names
  {
    static constexpr bool value = kumi::all_unique_names_v<Ts...>;
  };

  namespace _
  {
    template<typename T, typename U, typename Seq> inline constexpr bool is_equivalent = false;

    template<typename T, typename U> inline constexpr bool is_equivalent<T, U, std::index_sequence<>> = true;

    template<typename T, typename U, std::size_t... Is>
    inline constexpr bool is_equivalent<T, U, std::index_sequence<Is...>>{
      kumi::_::same_mapping_v<kumi::_::family<std::index_sequence<Is...>, kumi::element_t<Is, T>...>,
                              kumi::element_t<Is, U>...>};
  }

  //====================================================================================================================
  //! @defgroup kumi_is_equivalent_v kumi::is_equivalent_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if two product types are equivalent.
  //====================================================================================================================
  /**
    @ingroup kumi_is_equivalent_v

    Two product types are considered equivalent in the following case : if the two product types are
    concepts::record_type they need to both have the same fields, potentially in a different order. If one of the two or
    both are simply product_types, they are considered equivalent if their size match.

    @tparam T The reference product type to access
    @tparam U the product type to check

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T, typename U> struct is_equivalent;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T, typename U> inline constexpr bool is_equivalent_v = false;

  template<typename T, typename U>
  requires((kumi::is_product_type_v<T> && kumi::is_product_type_v<U>) &&
           (!kumi::is_record_type_v<T> || !kumi::is_record_type_v<U>))
  inline constexpr bool is_equivalent_v<T, U> = kumi::size_v<T> == kumi::size_v<U>;

  template<typename T, typename U>
  requires(kumi::is_record_type_v<T> && kumi::is_record_type_v<U>)
  inline constexpr bool is_equivalent_v<T, U> =
    (kumi::size_v<T> == kumi::size_v<U>) && kumi::_::is_equivalent<T, U, std::make_index_sequence<kumi::size_v<T>>>;

  template<typename T, typename U> struct is_equivalent
  {
    static constexpr bool value = kumi::is_equivalent_v<T, U>;
  };

  namespace _
  {
    template<typename T, typename U, typename Seq> inline constexpr bool is_equality_comparable = false;

    template<typename T, typename U> inline constexpr bool is_equality_comparable<T, U, std::index_sequence<>> = true;

    template<typename T, typename U, std::size_t... I>
    requires(kumi::is_record_type_v<T> && kumi::is_record_type_v<U>)
    inline constexpr bool is_equality_comparable<T, U, std::index_sequence<I...>>{
      (kumi::is_comparable_v<decltype(kumi::declval<kumi::_::set<kumi::element_t<I, T>...>>()(
                               kumi::declval<kumi::_::identifier_of_t<kumi::element_t<I, U>>>())),
                             kumi::_::type_of_t<kumi::element_t<I, U>>> &&
       ...)};

    template<typename T, typename U, std::size_t... I>
    inline constexpr bool is_equality_comparable<T, U, std::index_sequence<I...>>{
      (kumi::is_comparable_v<kumi::element_t<I, T>, kumi::element_t<I, U>> && ...)};
  }

  //====================================================================================================================
  //! @defgroup kumi_is_equality_comparable_v kumi::is_equality_comparable_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if two product types are comparable for equality.
  //====================================================================================================================
  /**
    @ingroup kumi_is_equality_comparable_v

    Two product types are comparable for equality if each field in T has a corresponding field in U with each of their
    underlying types being comparable (the == operator can be used between them).

    @tparam T The reference product type to access
    @tparam U the product type to check

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T, typename U> struct is_equality_comparable;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename T, typename U> inline constexpr bool is_equality_comparable_v = false;

  template<typename T, typename U>
  requires(kumi::is_product_type_v<T> && kumi::is_product_type_v<U>)
  inline constexpr bool is_equality_comparable_v<T, U>{
    (kumi::size_v<T> == kumi::size_v<U>) &&
    kumi::_::is_equality_comparable<T, U, std::make_index_sequence<kumi::size_v<T>>>};

  template<typename T, typename U> struct is_equality_comparable
  {
    static constexpr bool value = kumi::is_equality_comparable_v<T, U>;
  };

  namespace _
  {
    template<typename L, typename R>
    inline constexpr bool uniform = std::same_as<kumi::element_t<0, L>, kumi::element_t<0, R>>;

    template<typename L, typename R>
    requires(kumi::size_v<L> == 0 || kumi::size_v<R> == 0)
    inline constexpr bool uniform<L, R> = true;
  }

  //====================================================================================================================
  //! @defgroup kumi_are_uniform_product_types_v kumi::are_uniform_product_types_v
  //! @ingroup kumi_generic_traits
  //! @brief Checks if a list of product types are homogeneous and of the same underlying type.
  //====================================================================================================================
  /**
    @ingroup kumi_are_uniform_product_types_v

    @tparam Ts The list of product type to access

    ## Helper type-trait
    @code
    namespace kumi
    {
      template<typename T, typename U> struct are_uniform_product_types;
    }
    @endcode
  **/
  //====================================================================================================================
  template<typename... Ts> inline constexpr bool are_uniform_product_types_v = sizeof...(Ts) == 0;

  template<typename T, typename... Ts>
  requires(kumi::is_homogeneous_v<T> && (kumi::is_homogeneous_v<Ts> && ...))
  inline constexpr bool are_uniform_product_types_v<T, Ts...> = (kumi::_::uniform<T, Ts> && ...);

  template<typename... Ts> struct are_uniform_product_types
  {
    static constexpr bool value = kumi::are_uniform_product_types_v<Ts...>;
  };

  //====================================================================================================================
  /**
    @ingroup kumi_generic_traits
    @brief   Unpacks a product type and applies its element types as arguments to a meta-function.

    ` apply_traits` takes a template meta-function (a template template parameter) and a product type. It expands the
      types contained within the product type and passes them as a parameter pack to the provided `Traits`.

    @tparam Traits  Meta-function to be applied.
    @tparam T       The product type whose elements will be unpacked.

    ## Helper type
    @code
    namespace kumi
    {
      template<template<typename...> typename Traits, typename Tuple>
      using apply_traits_t = typename apply_traits<Traits, Tuple>::type;
    }
    @endcode

    ## Example
    @code
    using my_tuple = kumi::tuple<int, float, char>;

    // Equivalent to std::common_type<int, float, char>::type
    using common = kumi::apply_traits_t<std::common_type, my_tuple>;
    @endcode
  **/
  //====================================================================================================================
  template<template<typename...> typename Traits, typename T, typename Seq = std::make_index_sequence<kumi::size_v<T>>>
  requires is_product_type_v<std::remove_cvref_t<T>>
  struct apply_traits;

  template<template<typename...> typename Traits, typename T, std::size_t... Is>
  requires is_product_type_v<std::remove_cvref_t<T>> && (requires { typename Traits<kumi::element_t<Is, T>...>::type; })
  struct apply_traits<Traits, T, std::index_sequence<Is...>>
  {
    using type = typename Traits<kumi::element_t<Is, T>...>::type;
  };

  template<template<typename...> typename Traits, typename T>
  requires kumi::is_product_type_v<std::remove_cvref_t<T>>
  using apply_traits_t = typename kumi::apply_traits<Traits, T>::type;

  //====================================================================================================================
  /**
    @ingroup kumi_generic_traits
    @brief   Applies a unary meta-function to each element of a product type.

    `map_traits` transforms a product type by applying a given meta-function `Traits` to every element type
    individually. The result is a new product type containing the transformed types.

    @tparam Traits  Unary meta-function to apply to each element.
    @tparam T       The product type to transform.

    ## Helper type
    @code
    namespace kumi
    {
      template<template<typename...> typename Traits, typename T>
      using map_traits_t = typename map_traits<Traits, T>::type;
    }
    @endcode

    ## Example
    @code
    using my_tuple = kumi::tuple<int, double, char>;

    // Result: kumi::tuple<int*, double*, char*>
    using ptr_tuple = kumi::map_traits_t<std::add_pointer, my_tuple>;
    @endcode
  **/
  //====================================================================================================================
  template<template<typename...> typename Traits, typename T, typename Seq = std::make_index_sequence<kumi::size_v<T>>>
  requires kumi::is_product_type_v<std::remove_cvref_t<T>>
  struct map_traits;

  template<template<typename...> typename Traits, typename T, std::size_t... Is>
  requires kumi::is_product_type_v<std::remove_cvref_t<T>> &&
           (requires { typename Traits<kumi::element_t<Is, T>>::type; } && ...)
  struct map_traits<Traits, T, std::index_sequence<Is...>>
  {
    using type =
      typename kumi::builder<std::remove_cvref_t<T>>::template to<typename Traits<kumi::element_t<Is, T>>::type...>;
  };

  template<template<typename...> typename Traits, typename T>
  requires kumi::is_product_type_v<std::remove_cvref_t<T>>
  using map_traits_t = typename kumi::map_traits<Traits, T>::type;
}

namespace kumi
{
#ifndef KUMI_DOXYGEN_INVOKED
  template<typename T> inline constexpr bool is_kumi_tuple_v = false;
  template<typename... Ts> inline constexpr bool is_kumi_tuple_v<kumi::tuple<Ts...>> = true;

  template<typename T> struct is_kumi_tuple
  {
    static constexpr bool value = kumi::is_kumi_tuple_v<T>;
  };

  template<typename T> inline constexpr bool is_kumi_record_v = false;
  template<typename... Ts> inline constexpr bool is_kumi_record_v<kumi::record<Ts...>> = true;

  template<typename T> struct is_kumi_record
  {
    static constexpr bool value = kumi::is_kumi_record_v<T>;
  };

  template<typename T> inline constexpr bool is_kumi_array_v = false;
  template<typename T, std::size_t N> inline constexpr bool is_kumi_array_v<kumi::array<T, N>> = true;

  template<typename T> struct is_kumi_array
  {
    static constexpr bool value = kumi::is_kumi_array_v<T>;
  };
#endif
}
