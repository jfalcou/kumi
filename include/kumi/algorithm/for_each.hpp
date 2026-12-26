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
    template<typename F, std::size_t... I, typename T, typename... Ts>
    KUMI_HIDDEN_ABI constexpr void for_each_(F& f, std::index_sequence<I...>, T&& t, Ts&&... ts)
    {
      if constexpr (kumi::concepts::record_type<T> && sizeof...(Ts) == 0)
        (kumi::invoke(f, get<kumi::_::identifier_of_t<kumi::element_t<I, T>>{}>(KUMI_FWD(t))), ...);
      else if constexpr (kumi::concepts::record_type<T>)
        (kumi::_::call_at<kumi::_::identifier_of_t<kumi::element_t<I, T>>{}>(f, KUMI_FWD(t), KUMI_FWD(ts)...), ...);
      else if constexpr (sizeof...(Ts) == 0) (kumi::invoke(f, get<I>(KUMI_FWD(t))), ...);
      else (kumi::_::call_at<I>(f, KUMI_FWD(t), KUMI_FWD(ts)...), ...);
    }

    template<typename F, std::size_t... I, typename T, typename... Ts>
    KUMI_HIDDEN_ABI constexpr void for_each_index_(F& f, std::index_sequence<I...>, T&& t, Ts&&... ts)
    {
      if constexpr (sizeof...(Ts) == 0) (kumi::invoke(f, kumi::index<I>, get<I>(KUMI_FWD(t))), ...);
      else (kumi::_::call_with_at<I>(f, kumi::index<I>, KUMI_FWD(t), KUMI_FWD(ts)...), ...);
    }

    template<typename F, std::size_t... I, typename R, typename... Rs>
    KUMI_HIDDEN_ABI constexpr void for_each_field_(F& f, std::index_sequence<I...>, R&& r, Rs&&... rs)
    {
      if constexpr (sizeof...(Rs) == 0)
        (kumi::invoke(f, kumi::_::make_str(kumi::_::identifier_of_t<kumi::element_t<I, R>>{}),
                      get<kumi::_::identifier_of_t<kumi::element_t<I, R>>{}>(KUMI_FWD(r))),
         ...);
      else
        (kumi::_::call_with_at<kumi::_::identifier_of_t<kumi::element_t<I, R>>{}>(
           f, kumi::_::make_str(kumi::_::identifier_of_t<kumi::element_t<I, R>>{}), KUMI_FWD(r), KUMI_FWD(rs)...),
         ...);
    }
  }

  struct for_each_t
  {
    template<typename Function, kumi::concepts::product_type T, kumi::concepts::product_type... Ts>
    KUMI_ABI constexpr void operator()(Function f, T&& t, Ts&&... ts) const
    requires(kumi::concepts::compatible_product_types<T, Ts...>) && (kumi::_::supports_call<Function&, T, Ts...>)
    {
      kumi::_::for_each_(f, kumi::function::indexes_for<T>{}, KUMI_FWD(t), KUMI_FWD(ts)...);
    }
  };

  struct for_each_index_t
  {
    template<typename Function, kumi::concepts::product_type T, kumi::concepts::product_type... Ts>
    KUMI_ABI constexpr void operator()(Function f, T&& t, Ts&&... ts) const
    requires(!kumi::concepts::record_type<T> && (!kumi::concepts::record_type<Ts> && ...))
    {
      kumi::_::for_each_index_(f, kumi::function::indexes_for<T>{}, KUMI_FWD(t), KUMI_FWD(ts)...);
    }
  };

  struct for_each_field_t
  {
    template<typename Function, kumi::concepts::record_type R, kumi::concepts::record_type... Rs>
    KUMI_ABI constexpr void operator()(Function f, R&& r, Rs&&... rs) const
    requires(kumi::concepts::compatible_product_types<R, Rs...>)
    {
      kumi::_::for_each_field_(f, kumi::function::indexes_for<R>{}, KUMI_FWD(r), KUMI_FWD(rs)...);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_for_each kumi::for_each
  //! @ingroup kumi_generic_transforms
  //! @brief Callable object applying the Callable object f on each element of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_for_each

    @var for_each

    `f` is applied on the values if the given product_type is a record type.

    @note This function does not take part in overload resolution if `f` can't be applied to the
          elements of `t` and/or `ts`, or if the product types are not compatible.

    @see kumi::concepts::compatible_product_types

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
        constexpr decltype(auto) for_each(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to be invoked
      - `t`: Product Type whose elements are used as arguments to f
      - `ts`: Other product types whose elements are used as arguments to f

    @see kumi::for_each_index
    @see kumi::for_each_field

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/for_each.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/for_each.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/for_each.cpp,snippet}

    @tab_end

    @compile_time{for_each}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr for_each_t for_each{};

  //====================================================================================================================
  //! @defgroup kumi_for_each_index kumi::for_each_index
  //! @ingroup kumi_tuple_transforms
  //! @brief Callable object applying the Callable object f on each element of a product type and its index.
  //====================================================================================================================
  /**
    @ingroup kumi_for_each_index

    @var for_each_index

    @note This function does not take part in overload resolution if `f` can't be applied to the
          elements of `t` and/or `ts` and an integral constant. This function cannot be applied
          on record types.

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
        constexpr decltype(auto) for_each_index(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to be invoked
      - `t`: Product Type whose elements are used as arguments to f
      - `ts`: Other product types whose elements are used as arguments to f

    @see kumi::for_each
    @see kumi::for_each_field

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/for_each_index.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/for_each_index.cpp,snippet}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr for_each_index_t for_each_index{};

  //====================================================================================================================
  //! @defgroup kumi_for_each_field kumi::for_each_field
  //! @ingroup kumi_record_transforms
  //! @brief Callable object applying the Callable object f on each element of a product type and its field.
  //====================================================================================================================
  /**
    @ingroup kumi_for_each_field

    @var for_each_field

    @note This function does not take part in overload resolution if `f` can't be applied to the
          elements of `t` and/or `ts` and a field or if the product types are not compatible.
          @see kumi::concepts::compatible_product_types

    This function can only be applied to record types.
    The function needs to be defined to handle types modeling kumi::concepts::field.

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
        constexpr decltype(auto) for_each_field(Function && f, T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to be invoked
      - `t`: Product Type whose elements are used as arguments to f
      - `ts`: Other product types whose elements are used as arguments to f

    @see kumi::for_each
    @see kumi::for_each_index

    @groupheader{Examples}

    @godbolt{doc/tuple/algo/for_each_field.cpp,snippet}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr for_each_field_t for_each_field{};
}
