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
    template<typename F, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr decltype(auto) apply_(F&& f, T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::invoke(KUMI_FWD(f));
      else if constexpr (kumi::concepts::record_type<T>)
        return kumi::invoke(KUMI_FWD(f), kumi::field_value_of(get<I>(KUMI_FWD(t)))...);
      else return kumi::invoke(KUMI_FWD(f), get<I>(KUMI_FWD(t))...);
    }

    // The fields of the record themselves, not their values
    template<typename F, typename R, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr decltype(auto) apply_field_(F&& f, R&& r, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::empty_product_type<R>) return kumi::invoke(KUMI_FWD(f));
      else return kumi::invoke(KUMI_FWD(f), get<I>(KUMI_FWD(r))...);
    }
  }

  struct apply_t
  {
    template<typename Function, kumi::concepts::product_type T>
    KUMI_ABI constexpr decltype(auto) operator()(Function&& f, T&& t) const
      noexcept(kumi::_::supports_nothrow_apply<Function&&, T&&>)
    requires(kumi::_::supports_apply<Function, T>)
    {
      return kumi::_::apply_(KUMI_FWD(f), KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  struct apply_field_t
  {
    template<typename Function, kumi::concepts::record_type R>
    KUMI_ABI constexpr decltype(auto) operator()(Function&& f, R&& t) const
    {
      return kumi::_::apply_field_(KUMI_FWD(f), KUMI_FWD(t), kumi::function::indexes_for<R>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_apply kumi::apply
  //! @ingroup kumi_generic_transforms
  //! @brief Callable object invoking the callable object f with the elements of the product type unrolled as arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_apply

    @var apply

    `f` is applied on the underlying values when the input `t` is a record type.

    @note This function does not take part in overload resolution if `f` can't be applied to the
          elements of `t`.

    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Function, concepts::product_type T>
        constexpr decltype(auto) apply(Function && f, T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to be invoked
      - `t`: Product Type whose elements are used as arguments to f

    @subgroupheader{Return value}

      - The value returned by f.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/apply.hpp apply_t

    Computes the return type of a call to kumi::apply

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/apply.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/apply.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/apply.cpp}

    @tab_end

    @compile_time{apply}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr apply_t apply{};

  //====================================================================================================================
  //! @defgroup kumi_apply_field kumi::apply_field
  //! @ingroup kumi_generic_transforms
  //! @brief Callable object invoking the callable object f with the elements of the product type unrolled as arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_apply_field

    @var apply_field

    `f` is applied on the fields when the input `t` is a record type.

    @note This function does not take part in overload resolution if `f` can't be applied to the
          elements of `t`.

    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Function, concepts::product_type T>
        constexpr decltype(auto) apply_field(Function && f, T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Callable object to be invoked
      - `t`: Product Type whose elements are used as arguments to f

    @subgroupheader{Return value}

      - The value returned by f.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/apply.hpp apply_field_t

    Computes the return type of a call to kumi::apply_field

    @groupheader{Example}

    @subgroupheader{Record}
    @godbolt{doc/record/algo/apply_field.cpp}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr apply_field_t apply_field{};

  namespace result
  {
    //! [apply_t]
    template<typename Function, kumi::concepts::product_type T>
    using apply_t = decltype(kumi::apply(kumi::declval<Function>(), kumi::declval<T>()));

    template<typename Function, kumi::concepts::product_type T> struct apply
    {
      using type = kumi::result::apply_t<Function, T>;
    };

    //! [apply_t]

    //! [apply_field_t]
    template<typename Function, concepts::record_type R>
    using apply_field_t = decltype(kumi::apply_field(kumi::declval<Function>(), kumi::declval<R>()));

    template<typename Function, kumi::concepts::record_type R> struct apply_field
    {
      using type = kumi::result::apply_field_t<Function, R>;
    };

    //! [apply_field_t]

  }
}
