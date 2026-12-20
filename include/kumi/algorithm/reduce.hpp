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
    template<std::size_t L, std::size_t R, typename M, typename T> KUMI_HIDDEN_ABI constexpr auto reduce_(M&& m, T&& t)
    {
      constexpr auto N = R - L;
      if constexpr (N == 1) return get<L>(KUMI_FWD(t));
      else
        return kumi::invoke(KUMI_FWD(m), reduce_<L, L + (N / 2)>(KUMI_FWD(m), KUMI_FWD(t)),
                            reduce_<L + (N / 2), R>(KUMI_FWD(m), KUMI_FWD(t)));
    }

    template<std::size_t L, std::size_t R, typename M, typename T, typename F>
    KUMI_HIDDEN_ABI constexpr auto map_reduce_(M&& m, T&& t, F f)
    {
      constexpr auto N = R - L;
      if constexpr (N == 1) return kumi::invoke(f, get<L>(KUMI_FWD(t)));
      else
        return kumi::invoke(KUMI_FWD(m), map_reduce_<L, L + (N / 2)>(KUMI_FWD(m), KUMI_FWD(t), f),
                            map_reduce_<L + (N / 2), R>(KUMI_FWD(m), KUMI_FWD(t), f));
    }
  }

  struct reduce_t
  {
    template<kumi::concepts::monoid M, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return m.identity;
      else if constexpr (kumi::concepts::record_type<T>) return (*this)(KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return get<0>(KUMI_FWD(t));
      else return kumi::_::reduce_<0, kumi::size_v<T>>(KUMI_FWD(m), KUMI_FWD(t));
    }

    template<kumi::concepts::monoid M, kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(M&& m, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return init;
      else return KUMI_FWD(m)(init, (*this)(KUMI_FWD(m), KUMI_FWD(t)));
    }
  };

  struct map_reduce_t
  {
    template<kumi::concepts::product_type T, kumi::concepts::monoid M, typename Function>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, M&& m, T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return m.identity;
      else if constexpr (kumi::concepts::record_type<T>) return (*this)(f, KUMI_FWD(m), kumi::values_of(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::invoke(f, get<0>(KUMI_FWD(t)));
      else return kumi::_::map_reduce_<0, kumi::size_v<T>>(KUMI_FWD(m), KUMI_FWD(t), f);
    }

    template<kumi::concepts::monoid M, kumi::concepts::product_type T, typename Function, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function f, M&& m, T&& t, Value init) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::invoke(f, init);
      else return KUMI_FWD(m)(kumi::invoke(f, init), (*this)(f, KUMI_FWD(m), KUMI_FWD(t)));
    }
  };

  struct sum_t : private kumi::reduce_t
  {
    template<kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Value init) const
    {
      return this->reduce_t::operator()(kumi::function::plus, KUMI_FWD(t), init);
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return this->reduce_t::operator()(kumi::function::plus, KUMI_FWD(t));
    }
  };

  struct prod_t : private kumi::reduce_t
  {
    template<kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Value init) const
    {
      return this->reduce_t::operator()(kumi::function::multiplies, KUMI_FWD(t), init);
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return this->reduce_t::operator()(kumi::function::multiplies, KUMI_FWD(t));
    }
  };

  struct bit_and_t : private kumi::reduce_t
  {
    template<kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Value init) const
    {
      return this->reduce_t::operator()(kumi::function::bit_and, KUMI_FWD(t), init);
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return this->reduce_t::operator()(kumi::function::bit_and, KUMI_FWD(t));
    }
  };

  struct bit_or_t : private kumi::reduce_t
  {
    template<kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Value init) const
    {
      return this->reduce_t::operator()(kumi::function::bit_or, KUMI_FWD(t), init);
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return this->reduce_t::operator()(kumi::function::bit_or, KUMI_FWD(t));
    }
  };

  struct bit_xor_t : private kumi::reduce_t
  {
    template<kumi::concepts::product_type T, typename Value>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Value init) const
    {
      return this->reduce_t::operator()(kumi::function::bit_xor, KUMI_FWD(t), init);
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return this->reduce_t::operator()(kumi::function::bit_xor, KUMI_FWD(t));
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_reduce kumi::reduce
  //! @ingroup kumi_reductions
  //! @brief Callable object performing a tree-like reduction of all elements of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_reduce

    @var reduce

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::monoid M, concepts::product_type T>
        constexpr auto reduce(M && m, T && t);

        template<concepts::monoid M, concepts::product_type T, typename V>
        constexpr auto reduce(M && m, T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `m`: Binary callable modeling kumi::concepts::monoid
      - `t`: Product type to reduce
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - The combination `r` of the elements of `t` by `m` in a balanced tree, or `m(init, r)` when `init` is given.
        On an empty `t`, the result is `m.identity`, or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp reduce_t

    `kumi::result::reduce_t` and its trait `kumi::result::reduce` give the return type of kumi::reduce.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/reduce.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/reduce.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/reduce.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr reduce_t reduce{};

  //====================================================================================================================
  //! @defgroup kumi_map_reduce kumi::map_reduce
  //! @ingroup kumi_reductions
  //! @brief Callable object performing a tree-like reduction of all elements of a product type. The given map function
  //!   is applied before executing the reduction to each element of the input.
  //====================================================================================================================
  /**
    @ingroup kumi_map_reduce

    @var map_reduce


    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold preceded by map,
          but has a different intermediate evaluation order.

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
        template<typename Function, concepts::monoid M, concepts::product_type T>
        constexpr auto map_reduce(Function f, M && m, T && t);

        template<typename Function, concepts::monoid M, concepts::product_type T, typename V>
        constexpr auto map_reduce(Function f, M && m, T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `f`: Mapping function to apply
      - `m`: Binary callable modeling kumi::concepts::monoid
      - `t`: Product type to reduce
      - `init`: Optional initial value of the reduction, passed to `f`

    @subgroupheader{Return value}

      - The results of `f` on the elements of `t`, combined by `m` in a balanced tree into `r`, or
        `m(f(init), r)` when `init` is given. On an empty `t`, the result is `m.identity`, or `f(init)` when `init`
        is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp map_reduce_t

    `kumi::result::map_reduce_t` and its trait `kumi::result::map_reduce` give the return type of kumi::map_reduce.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/map_reduce.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/map_reduce.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/map_reduce.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr map_reduce_t map_reduce{};

  //====================================================================================================================
  //! @defgroup kumi_sum kumi::sum
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the sum of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_sum

    @var sum

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::product_type T>
        constexpr auto sum(T && t);

        template<concepts::product_type T, typename V>
        constexpr auto sum(T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to operate on
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - `get<0>(t) + ... + get<N-1>(t)`, its operations grouped in a balanced tree, or
        `init + (get<0>(t) + ... + get<N-1>(t))` when `init` is given. On an empty `t`, the result is the identity of
        [kumi::function::plus](@ref kumi_function_plus), or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp sum_t

    `kumi::result::sum_t` and its trait `kumi::result::sum` give the return type of kumi::sum.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/sum.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/sum.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/sum.cpp}

    @tab_end

    @compile_time{sum}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr sum_t sum{};

  //====================================================================================================================
  //! @defgroup kumi_prod kumi::prod
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the product of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_prod

    @var prod

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::product_type T>
        constexpr auto prod(T && t);

        template<concepts::product_type T, typename V>
        constexpr auto prod(T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to operate on
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - `get<0>(t) * ... * get<N-1>(t)`, its operations grouped in a balanced tree, or
        `init * (get<0>(t) * ... * get<N-1>(t))` when `init` is given. On an empty `t`, the result is the identity of
        [kumi::function::multiplies](@ref kumi_function_multiplies), or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp prod_t

    `kumi::result::prod_t` and its trait `kumi::result::prod` give the return type of kumi::prod.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/prod.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/prod.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/prod.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr prod_t prod{};

  //====================================================================================================================
  //! @defgroup kumi_bit_and kumi::bit_and
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the bitwise AND of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_bit_and

    @var bit_and

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::product_type T>
        constexpr auto bit_and(T && t);

        template<concepts::product_type T, typename V>
        constexpr auto bit_and(T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to operate on
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - `get<0>(t) & ... & get<N-1>(t)`, its operations grouped in a balanced tree, or
        `init & (get<0>(t) & ... & get<N-1>(t))` when `init` is given. On an empty `t`, the result is the identity of
        [kumi::function::bit_and](@ref kumi_function_bit_and), or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp bit_and_t

    `kumi::result::bit_and_t` and its trait `kumi::result::bit_and` give the return type of kumi::bit_and.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/bit_and.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/bit_and.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/bit_and.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr bit_and_t bit_and{};

  //====================================================================================================================
  //! @defgroup kumi_bit_or kumi::bit_or
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the bitwise OR of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_bit_or

    @var bit_or

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::product_type T>
        constexpr auto bit_or(T && t);

        template<concepts::product_type T, typename V>
        constexpr auto bit_or(T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to operate on
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - `get<0>(t) | ... | get<N-1>(t)`, its operations grouped in a balanced tree, or
        `init | (get<0>(t) | ... | get<N-1>(t))` when `init` is given. On an empty `t`, the result is the identity of
        [kumi::function::bit_or](@ref kumi_function_bit_or), or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp bit_or_t

    `kumi::result::bit_or_t` and its trait `kumi::result::bit_or` give the return type of kumi::bit_or.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/bit_or.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/bit_or.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/bit_or.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr bit_or_t bit_or{};

  //====================================================================================================================
  //! @defgroup kumi_bit_xor kumi::bit_xor
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the bitwise XOR of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_bit_xor

    @var bit_xor

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note For associative operations, this produces the same result as a left or right fold,
          but has a different intermediate evaluation order.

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
        template<concepts::product_type T>
        constexpr auto bit_xor(T && t);

        template<concepts::product_type T, typename V>
        constexpr auto bit_xor(T && t, V init);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to operate on
      - `init`: Optional initial value of the reduction

    @subgroupheader{Return value}

      - `get<0>(t) ^ ... ^ get<N-1>(t)`, its operations grouped in a balanced tree, or
        `init ^ (get<0>(t) ^ ... ^ get<N-1>(t))` when `init` is given. On an empty `t`, the result is the identity of
        [kumi::function::bit_xor](@ref kumi_function_bit_xor), or `init` when it is given.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reduce.hpp bit_xor_t

    `kumi::result::bit_xor_t` and its trait `kumi::result::bit_xor` give the return type of kumi::bit_xor.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/bit_xor.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/bit_xor.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/bit_xor.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr bit_xor_t bit_xor{};

  namespace result
  {
    //! [reduce_t]
    template<kumi::concepts::monoid M, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using reduce_t = decltype(kumi::reduce(kumi::declval<M>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::monoid M, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct reduce
    {
      using type = kumi::result::reduce_t<M, T, Value...>;
    };

    //! [reduce_t]

    //! [map_reduce_t]
    template<typename F, kumi::concepts::monoid M, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using map_reduce_t =
      decltype(kumi::map_reduce(kumi::declval<F>(), kumi::declval<M>(), kumi::declval<T>(), kumi::declval<Value>()...));

    template<typename F, kumi::concepts::monoid M, kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct map_reduce
    {
      using type = kumi::result::map_reduce_t<F, M, T, Value...>;
    };

    //! [map_reduce_t]

    //! [sum_t]
    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using sum_t = decltype(kumi::sum(kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct sum
    {
      using type = kumi::result::sum_t<T, Value...>;
    };

    //! [sum_t]

    //! [prod_t]
    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using prod_t = decltype(kumi::prod(kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct prod
    {
      using type = kumi::result::prod_t<T, Value...>;
    };

    //! [prod_t]

    //! [bit_and_t]
    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using bit_and_t = decltype(kumi::bit_and(kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct bit_and
    {
      using type = kumi::result::bit_and_t<T, Value...>;
    };

    //! [bit_and_t]

    //! [bit_or_t]
    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using bit_or_t = decltype(kumi::bit_or(kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct bit_or
    {
      using type = kumi::result::bit_or_t<T, Value...>;
    };

    //! [bit_or_t]

    //! [bit_xor_t]
    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    using bit_xor_t = decltype(kumi::bit_xor(kumi::declval<T>(), kumi::declval<Value>()...));

    template<kumi::concepts::product_type T, typename... Value>
    requires((sizeof...(Value) == 0) || (sizeof...(Value) == 1))
    struct bit_xor
    {
      using type = kumi::result::bit_xor_t<T, Value...>;
    };

    //! [bit_xor_t]
  }
}
