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
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_switch(auto N, F& f, T&& t, Ts&&... ts)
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

    template<kumi::_::case_ Case, typename F, std::size_t... I, typename T>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_direct(F& f, std::index_sequence<I...>, T&& t)
    {
      if constexpr (Case == kumi::_::case_::indexed)
        return kumi::_::make_as<T>{}(kumi::invoke(f, kumi::index<I>, get<I>(KUMI_FWD(t)))...);
      else return kumi::_::make_as<T>{}(kumi::invoke(f, get<I>(KUMI_FWD(t)))...);
    }

    template<kumi::_::case_ Case, typename F, std::size_t... I, typename T, typename U>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_direct(F& f, std::index_sequence<I...>, T&& t, U&& u)
    {
      if constexpr (Case == kumi::_::case_::indexed)
        return kumi::_::make_as<T>{}(kumi::invoke(f, kumi::index<I>, get<I>(KUMI_FWD(t)), get<I>(KUMI_FWD(u)))...);
      else return kumi::_::make_as<T>{}(kumi::invoke(f, get<I>(KUMI_FWD(t)), get<I>(KUMI_FWD(u)))...);
    }

    template<kumi::_::case_ Case, typename F, std::size_t... I, typename T, typename U, typename V>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_direct(F& f, std::index_sequence<I...>, T&& t, U&& u, V&& v)
    {
      if constexpr (Case == kumi::_::case_::indexed)
        return kumi::_::make_as<T>{}(
          kumi::invoke(f, kumi::index<I>, get<I>(KUMI_FWD(t)), get<I>(KUMI_FWD(u)), get<I>(KUMI_FWD(v)))...);
      else
        return kumi::_::make_as<T>{}(kumi::invoke(f, get<I>(KUMI_FWD(t)), get<I>(KUMI_FWD(u)), get<I>(KUMI_FWD(v)))...);
    }

    template<kumi::_::case_ Case, typename F, std::size_t... I, typename T, typename... Ts>
    KUMI_HIDDEN_ABI constexpr decltype(auto) map_(F&& f, std::index_sequence<I...>, T&& t, Ts&&... ts)
    {
      if constexpr (sizeof...(I) == 0) return kumi::_::make_as<T>{}();
      else if constexpr (sizeof...(Ts) < 3 && !kumi::concepts::record_type<T>)
        return kumi::_::map_direct<Case>(f, std::index_sequence<I...>{}, KUMI_FWD(t), KUMI_FWD(ts)...);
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
  //! @brief Callable object applying the Callable object `f` on each product types' elements
  //====================================================================================================================
  /**
    @ingroup kumi_map

    @var map

    Applies the given function to all the product types passed as arguments and stores the result in another product
    type, keeping the original elements order. On records, the order is determined via the order of definition of
    the fields.

    @note Does not participate in overload resolution if product types' size are not equal or if
          `f` can't be called on each product type's elements. All product type must either be
          record types or product types, mixing is not supported.

    @warning `f` is called through one instance for every element, in an unspecified order. The result of a callable
             that keeps a state between its calls, such as a `mutable` lambda, is specific to the compiler.
             [kumi::for_each](@ref kumi_for_each) calls `f` in the order of the elements.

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

      - The product type matching the common_product_type of the input containing `f` calls results.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_t

    Computes the return type of a call to kumi::map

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
  //! @brief Callable object applying the Callable object `f` on each product types elements and their indexes
  //====================================================================================================================
  /**
    @ingroup kumi_map_index

    @var map_index

    Applies the given function to all the product types passed as arguments along with their indexes and stores the
  result in another product type, keeping the original elements order.

    @note Does not participate in overload resolution if product types' size are not equal or if `f`
          can't be called on each product type's elements and their indexes.

    @warning `f` is called through one instance for every element, in an unspecified order. The result of a callable
             that keeps a state between its calls, such as a `mutable` lambda, is specific to the compiler.
             [kumi::for_each](@ref kumi_for_each) calls `f` in the order of the elements.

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

      - The product type matching the common_product_type of the input containing `f` calls results.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_index_t

    Computes the return type of a call to kumi::map_index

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
  //! @brief Callable object applying the Callable object `f` on each product types elements and their associated
  //!   labels.
  //====================================================================================================================
  /**
    @ingroup kumi_map_field

    @var map_field

    Applies the given function to all the records passed as arguments along with their names and
    stores the result in another records, keeping the original elements order.

    @note Does not participate in overload resolution if records' size are not equal or if `f`
          can't be called on each record's fields and their names.

    @warning `f` is called through one instance for every element, in an unspecified order. The result of a callable
             that keeps a state between its calls, such as a `mutable` lambda, is specific to the compiler.
             [kumi::for_each](@ref kumi_for_each) calls `f` in the order of the elements.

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
        constexpr auto map_field(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to apply
      - `t`: Product Type to operate on
      - `ts`: Other Product Types to operate on

    @subgroupheader{Return value}

      - The product type matching the common_product_type of the input containing `f` calls results.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/map.hpp map_field_t

    Computes the return type of a call to kumi::map_field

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
