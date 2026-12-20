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
    template<typename F, typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto fold_left_(F f, T&& t, V v, std::index_sequence<I...>)
    {
      return (kumi::_::fold_state{f, v} >> ... >> kumi::_::fold_operand{get<I>(KUMI_FWD(t))}).value;
    }

    template<typename F, typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto fold_right_(F f, T&& t, V v, std::index_sequence<I...>)
    {
      return (kumi::_::fold_operand{get<I>(KUMI_FWD(t))} << ... << kumi::_::fold_state{f, v}).value;
    }
  }

  struct fold_left_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return init;
      else return kumi::_::fold_left_(f, KUMI_FWD(t), init, kumi::function::indexes_for<T>{});
    }

    template<typename Function, kumi::concepts::non_empty_product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return get<0>(KUMI_FWD(t));
      else
        return kumi::_::fold_left_(f, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                   kumi::function::shift_index_sequence<1, kumi::size_v<T> - 1>{});
    }
  };

  struct fold_right_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return init;
      else return kumi::_::fold_right_(f, KUMI_FWD(t), init, kumi::function::indexes_for<T>{});
    }

    template<typename Function, kumi::concepts::non_empty_product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return get<0>(KUMI_FWD(t));
      else
        return kumi::_::fold_right_(f, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                    kumi::function::shift_index_sequence<1, kumi::size_v<T> - 1>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_fold_left kumi::fold_left
  //! @ingroup kumi_reductions
  //! @brief Callable object combining all elements of a product type from left to right.
  //====================================================================================================================
  /**
    @ingroup kumi_fold_left

    @var fold_left

    On record types, this function operates on the underlying values, not on the fields themselves.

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
        template<typename Function, concepts::product_type T, typename Value>
        constexpr auto fold_left(Function && f, T && t, Value init);

        template<typename Function, concepts::non_empty_product_type T>
        constexpr auto fold_left(Function && f, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Binary callable to apply
      - `t`: Product type to operate on
      - `init`: Optional initial value of the fold. Without it, the first element of `t` is the initial value

    @subgroupheader{Return value}

      - `f(f(... f(init, get<0>(t)) ...), get<N-1>(t))`, `N` being the size of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/fold.hpp fold_left_t

    `kumi::result::fold_left_t` and its trait `kumi::result::fold_left` give the return type of kumi::fold_left.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/fold_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/fold_left.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/fold_left.cpp}

    @tab_end

    @compile_time{fold}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr fold_left_t fold_left{};

  //====================================================================================================================
  //! @defgroup kumi_fold_right kumi::fold_right
  //! @ingroup kumi_reductions
  //! @brief Callable object combining all elements of a product type from right to left.
  //====================================================================================================================
  /**
    @ingroup kumi_fold_right

    @var fold_right

    On record types, this function operates on the underlying values, not on the fields themselves.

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
        template<typename Function, concepts::product_type T, typename Value>
        constexpr auto fold_right(Function && f, T && t, Value init);

        template<typename Function, concepts::non_empty_product_type T>
        constexpr auto fold_right(Function && f, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Binary callable to apply
      - `t`: Product type to operate on
      - `init`: Optional initial value of the fold. Without it, the last element of `t` is the initial value

    @subgroupheader{Return value}

      - `f(get<0>(t), f(... f(get<N-1>(t), init) ...))`, `N` being the size of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/fold.hpp fold_right_t

    `kumi::result::fold_right_t` and its trait `kumi::result::fold_right` give the return type of kumi::fold_right.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/fold_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/fold_right.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/fold_right.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr fold_right_t fold_right{};

  namespace result
  {
    //! [fold_left_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using fold_left_t =
      decltype(kumi::fold_left(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct fold_left
    {
      using type = kumi::result::fold_left_t<Function, T, Value...>;
    };

    //! [fold_left_t]

    //! [fold_right_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using fold_right_t =
      decltype(kumi::fold_right(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct fold_right
    {
      using type = kumi::result::fold_right_t<Function, T, Value...>;
    };

    //! [fold_right_t]
  }
}
