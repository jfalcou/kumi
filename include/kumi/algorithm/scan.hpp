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
    template<typename T, typename V, typename F, typename O, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto inclusive_scan_left_(
      kumi::_::adl_tag_t, T&& t, V v, F f, O o, std::index_sequence<I...>)
    {
      return (kumi::function::scannable{o, kumi::invoke(f, v, get<0>(KUMI_FWD(t)))} >> ... >>
              kumi::bind_back(f, get<I + 1>(KUMI_FWD(t))))();
    }

    template<typename T, typename V, typename F, typename O, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto exclusive_scan_left_(
      kumi::_::adl_tag_t, T&& t, V v, F f, O o, std::index_sequence<I...>)
    {
      return (kumi::function::scannable{o, v} >> ... >> kumi::bind_back(f, get<I>(KUMI_FWD(t))))();
    }

    template<typename T, typename V, typename F, typename O, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto inclusive_scan_right_(
      kumi::_::adl_tag_t, T&& t, V v, F f, O o, std::index_sequence<I...>)
    {
      return (kumi::bind_front(f, get<I>(KUMI_FWD(t)))
              << ... << kumi::function::scannable{o, kumi::invoke(f, get<kumi::size_v<T> - 1>(KUMI_FWD(t)), v)})();
    }

    template<typename T, typename V, typename F, typename O, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto exclusive_scan_right_(
      kumi::_::adl_tag_t, T&& t, V v, F f, O o, std::index_sequence<I...>)
    {
      return (kumi::bind_front(f, get<I + 1>(KUMI_FWD(t))) << ... << kumi::function::scannable{o, v})();
    }
  }

  struct inclusive_scan_left_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::outer_builder_t<T>::make();
      else if constexpr (kumi::concepts::sized_product_type<T, 1>)
        return kumi::_::outer_builder_t<T>::make(kumi::invoke(f, init, get<0>(KUMI_FWD(t))));
      else
      {
        return inclusive_scan_left_(kumi::_::adl_tag, KUMI_FWD(t), init, f, kumi::_::outer_make<T>{},
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
      }
    }

    template<kumi::concepts::monoid M, kumi::concepts::sized_product_type_or_more<1> T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else return (*this)(KUMI_FWD(m), KUMI_FWD(t), m.identity);
    }
  };

  struct exclusive_scan_left_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::outer_builder_t<T>::make();
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::_::outer_builder_t<T>::make(init);
      else
      {
        return exclusive_scan_left_(kumi::_::adl_tag, KUMI_FWD(t), init, f, kumi::_::outer_make<T>{},
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
      }
    }

    template<kumi::concepts::monoid M, kumi::concepts::sized_product_type_or_more<1> T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else return (*this)(KUMI_FWD(m), KUMI_FWD(t), m.identity);
    }
  };

  struct inclusive_scan_right_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(f), kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::outer_builder_t<T>::make();
      else if constexpr (kumi::concepts::sized_product_type<T, 1>)
        return kumi::_::outer_builder_t<T>::make(kumi::invoke(f, get<0>(KUMI_FWD(t)), init));
      else
      {
        return inclusive_scan_right_(kumi::_::adl_tag, KUMI_FWD(t), init, f, kumi::_::outer_make<T>{},
                                     std::make_index_sequence<kumi::size_v<T> - 1>{});
      }
    }

    template<kumi::concepts::monoid M, kumi::concepts::sized_product_type_or_more<1> T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else return (*this)(KUMI_FWD(m), KUMI_FWD(t), m.identity);
    }
  };

  struct exclusive_scan_right_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(f), kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::outer_builder_t<T>::make();
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::_::outer_builder_t<T>::make(init);
      else
      {
        return exclusive_scan_right_(kumi::_::adl_tag, KUMI_FWD(t), init, f, kumi::_::outer_make<T>{},
                                     std::make_index_sequence<kumi::size_v<T> - 1>{});
      }
    }

    template<kumi::concepts::monoid M, kumi::concepts::sized_product_type_or_more<1> T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else return (*this)(KUMI_FWD(m), KUMI_FWD(t), m.identity);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_inclusive_scan_left kumi::inclusive_scan_left
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the inclusive prefix scan of all elements of a product type using a tail
  //!   recursive call.
  //====================================================================================================================
  /**
    @ingroup kumi_inclusive_scan_left

    @var inclusive_scan_left

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note The first stored value is the result of the application of the function to the provided
          initial value and the first element of the product_type.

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
        constexpr auto inclusive_scan_left(Function f, T && t, Value init);

        template<concepts::monoid M, typename Function, concepts::product_type T, typename Value>
        constexpr auto inclusive_scan_left(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Monoid callable function to apply
      - `f`: Binary callable function to apply
      - `t`: Product Type to operate on
      - `init`:   Optional initial value of the scan

    @subgroupheader{Return value}

      - A product type of prefix partial accumulations where each element 'I' equals
                  `f( f( f(init, get<0>(t)), ...), get<I-1>(t))`.
        It is a kumi::array when `t` is a kumi::array or models kumi::concepts::power_type and the accumulations
        share one type, and a kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp inclusive_scan_left_t

    Computes the return type of a call to kumi::inclusive_scan_left

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/inclusive_scan_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/inclusive_scan_left.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr inclusive_scan_left_t inclusive_scan_left{};

  //====================================================================================================================
  //! @defgroup kumi_exclusive_scan_left kumi::exclusive_scan_left
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the exclusive prefix scan of all elements of a product type using a tail
  //!   recursive call.
  //====================================================================================================================
  /**
    @ingroup kumi_exclusive_scan_left

    @var exclusive_scan_left

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note The first stored value is the result of the application of the function to the provided
          initial value and the first element of the product_type.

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
        constexpr auto exclusive_scan_left(Function f, T && t, Value init);

        template<concepts::monoid M, typename Function, concepts::product_type T, typename Value>
        constexpr auto exclusive_scan_left(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Monoid callable function to apply
      - `f`: Binary callable function to apply
      - `t`: Product Type to operate on
      - `init`:   Optional initial value of the scan

    @subgroupheader{Return value}

      - A product type of prefix partial accumulations where each element 'I' equals
                  `f( f( f(init, get<0>(t)), ...), get<I-1>(t))`.
        It is a kumi::array when `t` is a kumi::array or models kumi::concepts::power_type and the accumulations
        share one type, and a kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp exclusive_scan_left_t

    Computes the return type of a call to kumi::exclusive_scan_left

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/exclusive_scan_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/exclusive_scan_left.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr exclusive_scan_left_t exclusive_scan_left{};

  //====================================================================================================================
  //! @defgroup kumi_inclusive_scan_right kumi::inclusive_scan_right
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the inclusive suffix scan of all elements of a product type using a non-tail
  //!   recursive call.
  //====================================================================================================================
  /**
    @ingroup kumi_inclusive_scan_right

    @var inclusive_scan_right

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note The first stored value is the result of the application of the function to the provided
          initial value and the first element of the product_type.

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
        constexpr auto inclusive_scan_right(Function f, T && t, Value init);

        template<concepts::monoid M, typename Function, concepts::product_type T, typename Value>
        constexpr auto inclusive_scan_right(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Monoid callable function to apply
      - `f`: Binary callable function to apply
      - `t`: Product Type to operate on
      - `init`:   Optional initial value of the scan

    @subgroupheader{Return value}

      - A product type of suffix partial accumulations where each element 'I' equals
                  `f(get<0>(t), f(... , f(get<N-1>(t), init))`.
        It is a kumi::array when `t` is a kumi::array or models kumi::concepts::power_type and the accumulations
        share one type, and a kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp inclusive_scan_right_t

    Computes the return type of a call to kumi::inclusive_scan_right

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/inclusive_scan_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/inclusive_scan_right.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr inclusive_scan_right_t inclusive_scan_right{};

  //====================================================================================================================
  //! @defgroup kumi_exclusive_scan_right kumi::exclusive_scan_right
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the exclusive suffix scan of all elements of a product type using a non-tail
  //!   recursive call.
  //====================================================================================================================
  /**
    @ingroup kumi_exclusive_scan_right

    @var exclusive_scan_right

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note The first stored value is the result of the application of the function to the provided
          initial value and the first element of the product_type.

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
        constexpr auto exclusive_scan_right(Function f, T && t, Value init);

        template<concepts::monoid M, typename Function, concepts::product_type T, typename Value>
        constexpr auto exclusive_scan_right(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Monoid callable function to apply
      - `f`: Binary callable function to apply
      - `t`: Product Type to operate on
      - `init`:   Optional initial value of the scan

    @subgroupheader{Return value}

      - A product type of suffix partial accumulations where each element 'I' equals
                  `f(get<0>(t), f(... , f(get<N-1>(t), init))`.
        It is a kumi::array when `t` is a kumi::array or models kumi::concepts::power_type and the accumulations
        share one type, and a kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp exclusive_scan_right_t

    Computes the return type of a call to kumi::exclusive_scan_right

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/exclusive_scan_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/exclusive_scan_right.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr exclusive_scan_right_t exclusive_scan_right{};

  namespace result
  {
    //! [inclusive_scan_right_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using inclusive_scan_right_t =
      decltype(kumi::inclusive_scan_right(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct inclusive_scan_right
    {
      using type = kumi::result::inclusive_scan_right_t<Function, T, Value...>;
    };

    //! [inclusive_scan_right_t]

    //! [exclusive_scan_right_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using exclusive_scan_right_t =
      decltype(kumi::exclusive_scan_right(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct exclusive_scan_right
    {
      using type = kumi::result::exclusive_scan_right_t<Function, T, Value...>;
    };

    //! [exclusive_scan_right_t]

    //! [inclusive_scan_left_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using inclusive_scan_left_t =
      decltype(kumi::inclusive_scan_left(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct inclusive_scan_left
    {
      using type = kumi::result::inclusive_scan_left_t<Function, T, Value...>;
    };

    //! [inclusive_scan_left_t]

    //! [exclusive_scan_left_t]
    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using exclusive_scan_left_t =
      decltype(kumi::exclusive_scan_left(kumi::declval<Function>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename Function, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct exclusive_scan_left
    {
      using type = kumi::result::exclusive_scan_left_t<Function, T, Value...>;
    };

    //! [exclusive_scan_left_t]
  }
}
