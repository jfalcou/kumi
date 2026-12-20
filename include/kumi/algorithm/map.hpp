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
    template<kumi::_::case_ Case, typename F, typename T, typename... Ts>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_switch(auto N, F f, T&& t, Ts&&... ts)
    {
      if constexpr (Case == kumi::_::case_::normal)
      {
        if constexpr (kumi::concepts::record_type<T>)
        {
          constexpr auto field = kumi::identifier_of<kumi::element_t<N, T>>();
          return kumi::capture_field<field>(kumi::invoke(f, get<field>(KUMI_FWD(t)), get<field>(KUMI_FWD(ts))...));
        }
        else return kumi::invoke(f, get<N>(KUMI_FWD(t)), get<N>(KUMI_FWD(ts))...);
      }
      else if constexpr (Case == kumi::_::case_::indexed)
      {
        return kumi::invoke(f, N, get<N>(KUMI_FWD(t)), get<N>(KUMI_FWD(ts))...);
      }
      else if constexpr (Case == kumi::_::case_::field)
      {
        constexpr auto field = kumi::identifier_of<kumi::element_t<N, T>>();
        return kumi::capture_field<field>(
          kumi::invoke(f, kumi::_::make_str(field), get<field>(KUMI_FWD(t)), get<field>(KUMI_FWD(ts))...));
      }
    }

    template<kumi::_::case_ Case, typename F, std::size_t... I, typename T, typename... Ts>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_(F&& f, std::index_sequence<I...>, T&& t, Ts&&... ts)
    {
      if constexpr (sizeof...(I) == 0) return kumi::_::make_as<T>{}();
      else return kumi::_::make_as<T>{}(map_switch<Case>(kumi::index<I>, KUMI_FWD(f), KUMI_FWD(t), KUMI_FWD(ts)...)...);
    }
  }

  struct map_t
  {
    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Ts&&... ts) const
    requires(kumi::concepts::compatible_product_types<T, Ts...>) && (kumi::_::supports_call<Function, T&&, Ts&&...>)
    {
      return kumi::_::map_<kumi::_::case_::normal>(f, kumi::function::indexes_for<T>{}, KUMI_FWD(t), KUMI_FWD(ts)...);
    }
  };

  struct map_index_t
  {
    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Ts&&... ts) const
    requires(!kumi::concepts::record_type<T> && (!kumi::concepts::record_type<Ts> && ...))
    {
      return kumi::_::map_<kumi::_::case_::indexed>(f, kumi::function::indexes_for<T>{}, KUMI_FWD(t), KUMI_FWD(ts)...);
    }
  };

  struct map_field_t
  {
    template<typename Function,
             kumi::concepts::record_type R,
             kumi::concepts::sized_product_type<kumi::size_v<R>>... Rs>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, R&& r, Rs&&... rs) const
    requires(kumi::concepts::compatible_product_types<R, Rs...>)
    {
      return kumi::_::map_<kumi::_::case_::field>(f, kumi::function::indexes_for<R>{}, KUMI_FWD(r), KUMI_FWD(rs)...);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_map kumi::map
  //! @ingroup kumi_generic_transforms
  //! @brief Callable object applying a function to the elements of product types.
  //====================================================================================================================
  /**
    @ingroup kumi_map

    @var map

    Applies the given function to all the product types passed as arguments and stores the result in another product
    type, keeping the original elements order. On records, the order is determined via the order of definition of
    the fields.

    @note Does not participate in overload resolution unless the product types have the same size and `f` can be
          called on their elements. A record type combines only with record types with the same fields.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Function, concepts::product_type T, concepts::product_type... Ts>
        constexpr auto map(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to apply
      - `t`: Product Type to operate on
      - `ts`: Other Product Types to operate on

    @subgroupheader{Return value}

      - A product type built by the [builder](@ref kumi::builder) of `t`, whose element `I` is the result of `f` on
        the elements `I` of `t` and `ts...`.
      - Each result is stored by value: a function returning `int&` gives elements of type `int`.
      - On record types, the fields of `ts...` are matched to those of `t` by label, and the result has the field
        names of `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_t

    `kumi::result::map_t` and its trait `kumi::result::map` give the return type of kumi::map.

    @see kumi::map_index
    @see kumi::map_field

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/map.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/map.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/map.cpp}

    @tab_end

    @compile_time{map}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr map_t map{};

  //====================================================================================================================
  //! @defgroup kumi_map_index kumi::map_index
  //! @ingroup kumi_tuple_transforms
  //! @brief Callable object applying a function to the elements of product types and to their indexes.
  //====================================================================================================================
  /**
    @ingroup kumi_map_index

    @var map_index

    Applies the given function to all the product types passed as arguments along with their indexes and stores the
  result in another product type, keeping the original elements order.

    @note Does not participate in overload resolution unless the product types have the same size and `f` can be
          called on their elements and their indexes. No record type is accepted among the inputs.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Function, concepts::product_type T, concepts::product_type... Ts>
        constexpr auto map_index(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to apply
      - `t`: Product Type to operate on
      - `ts`: Other Product Types to operate on

    @subgroupheader{Return value}

      - A product type built by the [builder](@ref kumi::builder) of `t`, whose element `I` is the result of `f` on
        `kumi::index<I>` and the elements `I` of `t` and `ts...`.
      - Each result is stored by value: a function returning `int&` gives elements of type `int`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_index_t

    `kumi::result::map_index_t` and its trait `kumi::result::map_index` give the return type of kumi::map_index.

    @see kumi::map
    @see kumi::map_field

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/map_index.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/map_index.cpp}

    @tab_end

    @compile_time{map_index}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr map_index_t map_index{};

  //====================================================================================================================
  //! @defgroup kumi_map_field kumi::map_field
  //! @ingroup kumi_record_transforms
  //! @brief Callable object applying a function to record fields and to their labels.
  //====================================================================================================================
  /**
    @ingroup kumi_map_field

    @var map_field

    Applies a function to each label of the first record and to the fields with that label in each record, and
    stores the results in a new record, in the field order of the first record.

    @note Does not participate in overload resolution unless the records have the same size and `f` can be called on
          their fields and their labels.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Function, concepts::record_type T, concepts::sized_product_type<size_v<T>>... Ts>
        constexpr auto map_field(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to apply
      - `t`: Product Type to operate on
      - `ts`: Other Product Types to operate on

    @subgroupheader{Return value}

      - A record built by the [builder](@ref kumi::builder) of `t`, with the field names of `t`.
      - The field named `n` contains the result of `f` on `n` and on the fields named `n` of `t` and `ts...`, with `n`
        passed as a kumi::str.
      - Each result is stored by value: a function returning `int&` gives fields of type `int`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_field_t

    `kumi::result::map_field_t` and its trait `kumi::result::map_field` give the return type of kumi::map_field.

    @see kumi::map
    @see kumi::map_index

    @groupheader{Example}

    @godbolt{doc/record/algo/map_field.cpp}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr map_field_t map_field{};

  namespace result
  {
    //! [map_t]
    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    using map_t = decltype(kumi::map(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Ts>()...));

    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    struct map
    {
      using type = kumi::result::map_t<Function, T, Ts...>;
    };

    //! [map_t]

    //! [map_index_t]
    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    using map_index_t =
      decltype(kumi::map_index(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Ts>()...));

    template<typename Function,
             kumi::concepts::product_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    struct map_index
    {
      using type = kumi::result::map_index_t<Function, T, Ts...>;
    };

    //! [map_index_t]

    //! [map_field_t]
    template<typename Function,
             kumi::concepts::record_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    using map_field_t =
      decltype(kumi::map_field(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Ts>()...));

    template<typename Function,
             kumi::concepts::record_type T,
             kumi::concepts::sized_product_type<kumi::size_v<T>>... Ts>
    struct map_field
    {
      using type = kumi::result::map_field_t<Function, T, Ts...>;
    };

    //! [map_field_t]
  }
}
