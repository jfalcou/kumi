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
    template<bool Left, bool Inclusive, typename F, typename T, typename V> struct scan_steps
    {
      using function = F;
      using input = T;
      using init = V;

      template<std::size_t I, typename Acc>
      KUMI_HIDDEN_ABI static constexpr decltype(auto) call([[maybe_unused]] F& f, Acc& acc, [[maybe_unused]] T&& t)
      {
        constexpr auto pos = Inclusive ? I : I - 1;
        if constexpr (!Inclusive && I == 0) return static_cast<std::unwrap_ref_decay_t<Acc>>(acc);
        else if constexpr (Left) return kumi::invoke(f, acc, get<pos>(KUMI_FWD(t)));
        else return kumi::invoke(f, get<kumi::size_v<T> - 1 - pos>(KUMI_FWD(t)), acc);
      }
    };

    inline constexpr auto scan_init = static_cast<std::size_t>(-1);

    template<typename Steps, std::size_t I> struct scan_slot
    {
      using type = std::unwrap_ref_decay_t<decltype(Steps::template call<I>(
        kumi::declval<typename Steps::function&>(),
        kumi::declval<typename scan_slot<Steps, I - 1>::type&>(),
        kumi::declval<typename Steps::input>()))>;
      type value;
    };

    template<typename Steps> struct scan_slot<Steps, scan_init>
    {
      using type = typename Steps::init;
      type value;
    };

    template<typename Steps, typename ISeq> struct scan_state;

    template<typename Steps, std::size_t... I>
    struct scan_state<Steps, std::index_sequence<I...>> : scan_slot<Steps, scan_init>, scan_slot<Steps, I>...
    {
      template<typename F, typename T, typename V>
      KUMI_HIDDEN_ABI constexpr scan_state(F& f, T&& t, V& v)
        : scan_slot<Steps, scan_init>{KUMI_MOVE(v)},
          scan_slot<Steps, I>{
            Steps::template call<I>(f, static_cast<scan_slot<Steps, I - 1>&>(*this).value, KUMI_FWD(t))}...
      {
      }
    };

    template<bool Left, bool Inclusive, typename F, typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto scan_(F f, T&& t, V v, std::index_sequence<I...> seq)
    {
      using steps = kumi::_::scan_steps<Left, Inclusive, F, T, V>;
      kumi::_::scan_state<steps, decltype(seq)> s{f, KUMI_FWD(t), v};
      return kumi::_::make_as<T>{}(
        KUMI_FWD(static_cast<scan_slot<steps, Left ? I : sizeof...(I) - 1 - I>&>(s).value)...);
    }
  }

  struct inclusive_scan_left_t
  {
    template<typename Function, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(f, kumi::values_of(KUMI_FWD(t)), init);
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::scan_<true, true>(f, KUMI_FWD(t), init, std::make_index_sequence<kumi::size_v<T>>{});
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
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::scan_<true, false>(f, KUMI_FWD(t), init, std::make_index_sequence<kumi::size_v<T>>{});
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
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::scan_<false, true>(f, KUMI_FWD(t), init, std::make_index_sequence<kumi::size_v<T>>{});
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
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::scan_<false, false>(f, KUMI_FWD(t), init, std::make_index_sequence<kumi::size_v<T>>{});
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
  //! @brief Callable object computing the inclusive prefix scan of all elements of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_inclusive_scan_left

    @var inclusive_scan_left

    On record types, this function operates on the underlying values, not on the fields themselves, and returns a
    kumi::tuple.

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

        template<concepts::monoid M, concepts::sized_product_type_or_more<1> T>
        constexpr auto inclusive_scan_left(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Binary callable modeling kumi::concepts::monoid, whose identity `m.identity` is the initial value
      - `f`: Binary callable to apply, called with the accumulator and an element of `t`
      - `t`: Product type to operate on
      - `init`: Initial value of the scan

    @subgroupheader{Return value}

      - A product type with as many elements as `t`, whose element `I` is
        `f(f(... f(init, get<0>(t)) ...), get<I>(t))`. Its kind follows the
        [power type](@ref kumi_power_type) rule.
        With a monoid, `m` takes the place of `f` and `m.identity` the place of `init`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp inclusive_scan_left_t

    `kumi::result::inclusive_scan_left_t` and its trait `kumi::result::inclusive_scan_left` give the return type of
    kumi::inclusive_scan_left.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/inclusive_scan_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/inclusive_scan_left.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/inclusive_scan_left.cpp}

    @tab_end

    @compile_time{inclusive_scan_left}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr inclusive_scan_left_t inclusive_scan_left{};

  //====================================================================================================================
  //! @defgroup kumi_exclusive_scan_left kumi::exclusive_scan_left
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the exclusive prefix scan of all elements of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_exclusive_scan_left

    @var exclusive_scan_left

    On record types, this function operates on the underlying values, not on the fields themselves, and returns a
    kumi::tuple.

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

        template<concepts::monoid M, concepts::sized_product_type_or_more<1> T>
        constexpr auto exclusive_scan_left(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Binary callable modeling kumi::concepts::monoid, whose identity `m.identity` is the initial value
      - `f`: Binary callable to apply, called with the accumulator and an element of `t`
      - `t`: Product type to operate on
      - `init`: Initial value of the scan

    @subgroupheader{Return value}

      - A product type with as many elements as `t`, whose element `0` is `init` and whose element `I`, for `I > 0`,
        is `f(f(... f(init, get<0>(t)) ...), get<I-1>(t))`. Its kind follows the
        [power type](@ref kumi_power_type) rule.
        With a monoid, `m` takes the place of `f` and `m.identity` the place of `init`.
        On an empty `t`, the result is empty and `f` is not called.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp exclusive_scan_left_t

    `kumi::result::exclusive_scan_left_t` and its trait `kumi::result::exclusive_scan_left` give the return type of
    kumi::exclusive_scan_left.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/exclusive_scan_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/exclusive_scan_left.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/exclusive_scan_left.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr exclusive_scan_left_t exclusive_scan_left{};

  //====================================================================================================================
  //! @defgroup kumi_inclusive_scan_right kumi::inclusive_scan_right
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the inclusive suffix scan of all elements of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_inclusive_scan_right

    @var inclusive_scan_right

    On record types, this function operates on the underlying values, not on the fields themselves, and returns a
    kumi::tuple.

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

        template<concepts::monoid M, concepts::sized_product_type_or_more<1> T>
        constexpr auto inclusive_scan_right(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Binary callable modeling kumi::concepts::monoid, whose identity `m.identity` is the initial value
      - `f`: Binary callable to apply, called with an element of `t` and the accumulator
      - `t`: Product type to operate on
      - `init`: Initial value of the scan

    @subgroupheader{Return value}

      - A product type with as many elements as `t`, whose element `I` is
        `f(get<I>(t), f(... f(get<N-1>(t), init) ...))`, `N` being the size of `t`. Its kind follows the
        [power type](@ref kumi_power_type) rule.
        With a monoid, `m` takes the place of `f` and `m.identity` the place of `init`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp inclusive_scan_right_t

    `kumi::result::inclusive_scan_right_t` and its trait `kumi::result::inclusive_scan_right` give the return type of
    kumi::inclusive_scan_right.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/inclusive_scan_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/inclusive_scan_right.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/inclusive_scan_right.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr inclusive_scan_right_t inclusive_scan_right{};

  //====================================================================================================================
  //! @defgroup kumi_exclusive_scan_right kumi::exclusive_scan_right
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the exclusive suffix scan of all elements of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_exclusive_scan_right

    @var exclusive_scan_right

    On record types, this function operates on the underlying values, not on the fields themselves, and returns a
    kumi::tuple.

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

        template<concepts::monoid M, concepts::sized_product_type_or_more<1> T>
        constexpr auto exclusive_scan_right(M && m, T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Binary callable modeling kumi::concepts::monoid, whose identity `m.identity` is the initial value
      - `f`: Binary callable to apply, called with an element of `t` and the accumulator
      - `t`: Product type to operate on
      - `init`: Initial value of the scan

    @subgroupheader{Return value}

      - A product type with as many elements as `t`, whose element `N-1` is `init` and whose element `I`, for
        `I < N-1`, is `f(get<I+1>(t), f(... f(get<N-1>(t), init) ...))`, `N` being the size of `t`. Its kind follows
        the [power type](@ref kumi_power_type) rule.
        With a monoid, `m` takes the place of `f` and `m.identity` the place of `init`.
        On an empty `t`, the result is empty and `f` is not called.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/scan.hpp exclusive_scan_right_t

    `kumi::result::exclusive_scan_right_t` and its trait `kumi::result::exclusive_scan_right` give the return type of
    kumi::exclusive_scan_right.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/exclusive_scan_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/exclusive_scan_right.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/exclusive_scan_right.cpp}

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
