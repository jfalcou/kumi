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
    struct minmax_case_t
    {
      template<typename V, typename F, typename C> KUMI_HIDDEN_ABI constexpr auto operator()(V&& v, F f, C c) const
      {
        if constexpr (kumi::concepts::product_type<V>) return c(KUMI_FWD(v), f);
        else return kumi::invoke(f, KUMI_FWD(v));
      }
    };

    KUMI_VARIABLE_ABI constexpr minmax_case_t minmax_case{};

    template<typename F, typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto minmax_(F f, T&& t, V v, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return (kumi::_::fold_state{f, v} >> ... >>
                kumi::_::fold_operand{kumi::field_value_of(get<I + 1>(KUMI_FWD(t)))})
          .value;
      else return (kumi::_::fold_state{f, v} >> ... >> kumi::_::fold_operand{get<I + 1>(KUMI_FWD(t))}).value;
    }

    template<typename M, typename F, typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto map_minmax_(M m, F f, T&& t, V v, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return (kumi::_::fold_state{f, kumi::invoke(m, v)} >> ... >>
                kumi::_::fold_operand{kumi::invoke(m, kumi::field_value_of(get<I + 1>(KUMI_FWD(t))))})
          .value;
      else
        return (kumi::_::fold_state{f, kumi::invoke(m, v)} >> ... >>
                kumi::_::fold_operand{kumi::invoke(m, get<I + 1>(KUMI_FWD(t)))})
          .value;
    }

    // The greatest or smallest of the results of f on the elements, the nested product types being searched through
    template<typename M, typename T, typename F, typename S, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto minmax_flat_(M m, T&& t, F f, S self, std::index_sequence<I...>) noexcept
    {
      if constexpr (kumi::concepts::record_type<T>)
        return (kumi::_::fold_state{m, kumi::_::minmax_case(kumi::field_value_of(get<0>(KUMI_FWD(t))), f, self)} >>
                ... >>
                kumi::_::fold_operand{kumi::_::minmax_case(kumi::field_value_of(get<I + 1>(KUMI_FWD(t))), f, self)})
          .value;
      else
        return (kumi::_::fold_state{m, kumi::_::minmax_case(get<0>(KUMI_FWD(t)), f, self)} >> ... >>
                kumi::_::fold_operand{kumi::_::minmax_case(get<I + 1>(KUMI_FWD(t)), f, self)})
          .value;
    }
  }

  struct max_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::field_value_of(get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return get<0>(KUMI_FWD(t));
      else if constexpr (kumi::concepts::record_type<T>)
        return kumi::_::minmax_(kumi::function::max, KUMI_FWD(t), kumi::field_value_of(get<0>(KUMI_FWD(t))),
                                std::make_index_sequence<kumi::size_v<T> - 1>{});
      else
        return kumi::_::minmax_(kumi::function::max, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                std::make_index_sequence<kumi::size_v<T> - 1>{});
    }

    template<kumi::concepts::product_type T, typename F>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, F f) const noexcept
    {
      if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::invoke(f, kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return invoke(f, get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::record_type<T>)
        return kumi::_::map_minmax_(f, kumi::function::max, KUMI_FWD(t), kumi::field_value_of(get<0>(KUMI_FWD(t))),
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
      else
        return kumi::_::map_minmax_(f, kumi::function::max, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
    }
  };

  struct max_flat_t
  {
    template<kumi::concepts::product_type T, typename F>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, F f) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return 0;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::_::minmax_case(kumi::field_value_of(get<0>(KUMI_FWD(t))), f, (*this));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>)
        return kumi::_::minmax_case(get<0>(KUMI_FWD(t)), f, (*this));
      else
        return kumi::_::minmax_flat_(kumi::function::max, KUMI_FWD(t), f, (*this),
                                     std::make_index_sequence<kumi::size_v<T> - 1>{});
    }
  };

  struct min_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::field_value_of(get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return get<0>(KUMI_FWD(t));
      else if constexpr (kumi::concepts::record_type<T>)
        return kumi::_::minmax_(kumi::function::min, KUMI_FWD(t), kumi::field_value_of(get<0>(KUMI_FWD(t))),
                                std::make_index_sequence<kumi::size_v<T> - 1>{});
      else
        return kumi::_::minmax_(kumi::function::min, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                std::make_index_sequence<kumi::size_v<T> - 1>{});
    }

    template<kumi::concepts::product_type T, typename F>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, F f) const noexcept
    {
      if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::invoke(f, kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::invoke(f, get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::record_type<T>)
        return kumi::_::map_minmax_(f, kumi::function::min, KUMI_FWD(t), kumi::field_value_of(get<0>(KUMI_FWD(t))),
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
      else
        return kumi::_::map_minmax_(f, kumi::function::min, KUMI_FWD(t), get<0>(KUMI_FWD(t)),
                                    std::make_index_sequence<kumi::size_v<T> - 1>{});
    }
  };

  struct min_flat_t
  {
    template<kumi::concepts::product_type T, typename F>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, F f) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return 0;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::_::minmax_case(kumi::field_value_of(get<0>(KUMI_FWD(t))), f, (*this));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>)
        return kumi::_::minmax_case(get<0>(KUMI_FWD(t)), f, (*this));
      else
        return kumi::_::minmax_flat_(kumi::function::min, KUMI_FWD(t), f, (*this),
                                     std::make_index_sequence<kumi::size_v<T> - 1>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_max kumi::max
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the maximum value of all elements of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_max

    @var max

    @qualifier nodiscard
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
        template<concepts::product_type T>
        constexpr auto max(T && t) noexcept;

        template<concepts::product_type T, typename Function>
        constexpr auto max(T && t, Function f) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to inspect
      - `f`: Unary callable object to be invoked

    @subgroupheader{Return value}

      - The maximum value of `f` over all elements of a flattened version of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/minmax.hpp max_t

    Computes the return type of a call to kumi::max

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/max.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/max.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/max.cpp}

    @tab_end

    @compile_time{max}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr max_t max{};

  //====================================================================================================================
  //! @defgroup kumi_max_flat kumi::max_flat
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the maximum value of applications of `f` to all elements of kumi::flatten_all(t).
  //====================================================================================================================
  /**
    @ingroup kumi_max_flat

    @var max_flat

    @qualifier nodiscard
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
        template<concepts::product_type T, typename Function>
        constexpr auto max_flat(T && t, Function f) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to inspect
      - `f`: Unary callable object to be invoked

    @subgroupheader{Return value}

      - The minimum value of `f` over all elements of a flattened version of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/minmax.hpp max_flat_t

    Computes the return type of a call to kumi::max_flat

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/max_flat.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/max_flat.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/max_flat.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr max_flat_t max_flat{};

  //====================================================================================================================
  //! @defgroup kumi_min kumi::min
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the minimum value of all elements of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_min

    @var min

    @qualifier nodiscard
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
        template<concepts::product_type T>
        constexpr auto min(T && t) noexcept;

        template<concepts::product_type T, typename Function>
        constexpr auto min(T && t, Function f) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to inspect
      - `f`: Unary callable object to be invoked

    @subgroupheader{Return value}

      - The minimum value of all elements of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/minmax.hpp min_t

    Computes the return type of a call to kumi::min

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/min.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/min.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/min.cpp}

    @tab_end

    @compile_time{min}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr min_t min{};

  //====================================================================================================================
  //! @defgroup kumi_min_flat kumi::min_flat
  //! @ingroup kumi_reductions
  //! @brief Callable object computing the minimum value of applications of `f` to all elements of kumi::flatten_all(t).
  //====================================================================================================================
  /**
    @ingroup kumi_min_flat

    @var min_flat

    @qualifier nodiscard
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
        template<concepts::product_type T, typename Function>
        constexpr auto min_flat(T && t, Function f) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to inspect
      - `f`: Unary callable object to be invoked

    @subgroupheader{Return value}

      - The minimum value of `f` over all elements of a flattened version of `t`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/minmax.hpp min_flat_t

    Computes the return type of a call to kumi::min_flat

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/min_flat.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/min_flat.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/min_flat.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr min_flat_t min_flat{};

  namespace result
  {
    //! [max_t]
    template<typename T, typename... F>
    requires((sizeof...(F) == 0) || (sizeof...(F) == 1))
    using max_t = decltype(kumi::max(kumi::declval<T>(), kumi::declval<F>()...));

    template<typename T, typename... F>
    requires((sizeof...(F) == 0) || (sizeof...(F) == 1))
    struct max
    {
      using type = kumi::result::max_t<T, F...>;
    };

    //! [max_t]

    //! [max_flat_t]
    //
    template<typename T, typename F>
    using max_flat_t = decltype(kumi::max_flat(kumi::declval<T>(), kumi::declval<F>()));

    template<typename T, typename F> struct max_flat
    {
      using type = kumi::result::max_flat_t<T, F>;
    };

    //! [max_flat_t]

    //! [min_t]
    template<typename T, typename... F>
    requires((sizeof...(F) == 0) || (sizeof...(F) == 1))
    using min_t = decltype(kumi::min(kumi::declval<T>(), kumi::declval<F>()...));

    template<typename T, typename... F>
    requires((sizeof...(F) == 0) || (sizeof...(F) == 1))
    struct min
    {
      using type = kumi::result::min_t<T, F...>;
    };

    //! [min_t]

    //! [min_flat_t]
    template<typename T, typename F>
    using min_flat_t = decltype(kumi::min_flat(kumi::declval<T>(), kumi::declval<F>()));

    template<typename T, typename F> struct min_flat
    {
      using type = kumi::result::min_flat_t<T, F>;
    };

    //! [min_flat_t]
  }
}
