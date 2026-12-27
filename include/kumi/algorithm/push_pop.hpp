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
    template<typename... Ts>
    concept record_fields = kumi::concepts::uniquely_named<Ts...> && kumi::concepts::uniquely_labeled<Ts...>;

    template<typename T, typename V, typename Seq = kumi::function::indexes_for<T>>
    inline constexpr bool extends_front = false;

    template<typename T, typename V, std::size_t... I>
    inline constexpr bool extends_front<T, V, std::index_sequence<I...>> =
      kumi::_::record_fields<V, kumi::element_t<I, T>...>;

    template<typename T, typename V, typename Seq = kumi::function::indexes_for<T>>
    inline constexpr bool extends_back = false;

    template<typename T, typename V, std::size_t... I>
    inline constexpr bool extends_back<T, V, std::index_sequence<I...>> =
      kumi::_::record_fields<kumi::element_t<I, T>..., V>;

    template<typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto push_front_(T&& t, V&& v, std::index_sequence<I...>)
    {
      return kumi::_::make_as<T>{}(KUMI_FWD(v), get<I>(KUMI_FWD(t))...);
    }

    template<typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto push_back_(T&& t, V&& v, std::index_sequence<I...>)
    {
      return kumi::_::make_as<T>{}(get<I>(KUMI_FWD(t))..., KUMI_FWD(v));
    }
  }

  struct push_front_t
  {
    template<kumi::concepts::product_type T, typename V>
    requires(!kumi::concepts::record_type<T> || (kumi::concepts::field<V> && kumi::_::extends_front<T, V>))
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, V&& v) const
    {
      return kumi::_::push_front_(KUMI_FWD(t), KUMI_FWD(v), kumi::function::indexes_for<T>{});
    }
  };

  struct pop_front_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::builder(KUMI_FWD(t), kumi::function::shift_index_sequence<1, kumi::size_v<T> - 1>{});
    }
  };

  struct push_back_t
  {
    template<kumi::concepts::product_type T, typename V>
    requires(!kumi::concepts::record_type<T> || (kumi::concepts::field<V> && kumi::_::extends_back<T, V>))
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, V&& v) const
    {
      return kumi::_::push_back_(KUMI_FWD(t), KUMI_FWD(v), kumi::function::indexes_for<T>{});
    }
  };

  struct pop_back_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::builder(KUMI_FWD(t), std::make_index_sequence<kumi::size_v<T> - 1>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_push_front kumi::push_front
  //! @ingroup kumi_generators
  //! @brief Callable object constructing a product type by adding a value `v` at the beginning of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_push_front

    @var push_front

    The fields of a record type are taken in their declaration order.

    @note When `t` is a record type, this function does not take part in overload resolution unless `v` is a field whose
          identifier and label are both absent from `t`.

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
        template<concepts::product_type T, typename V>
        constexpr auto push_front(T && t, V && v);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Base product type
      - `v`: Value to insert in front of `t`

    @subgroupheader{Return value}

      - A product type composed of `v` followed by all elements of `t` in order.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/push_pop.hpp push_front_t

    The alias and the trait of `kumi::result` give the return type of kumi::push_front.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/push_front.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/push_front.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/push_front.cpp}

    @tab_end

    @compile_time{push_front}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr push_front_t push_front{};

  //====================================================================================================================
  //! @defgroup kumi_pop_front kumi::pop_front
  //! @ingroup kumi_index_projections
  //! @brief Callable object removing the first (if any) element of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_pop_front

    @var pop_front

    The fields of a record type are taken in their declaration order.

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
        constexpr auto pop_front(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Base product type

    @subgroupheader{Return value}

      - A product type composed of all elements of `t` except its first. An empty `t` gives an empty product type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/push_pop.hpp pop_front_t

    The alias and the trait of `kumi::result` give the return type of kumi::pop_front.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/pop_front.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/pop_front.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/pop_front.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr pop_front_t pop_front{};

  //====================================================================================================================
  //! @defgroup kumi_push_back kumi::push_back
  //! @ingroup kumi_generators
  //! @brief Callable object constructing a product type by adding a value `v` at the end of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_push_back

    @var push_back

    The fields of a record type are taken in their declaration order.

    @note When `t` is a record type, this function does not take part in overload resolution unless `v` is a field whose
          identifier and label are both absent from `t`.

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
        template<concepts::product_type T, typename V>
        constexpr auto push_back(T && t, V && v);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Base product type
      - `v`: Value to insert at the end of `t`

    @subgroupheader{Return value}

      - A product type composed of all elements of `t` in order followed by `v`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/push_pop.hpp push_back_t

    The alias and the trait of `kumi::result` give the return type of kumi::push_back.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/push_back.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/push_back.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/push_back.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr push_back_t push_back{};

  //====================================================================================================================
  //! @defgroup kumi_pop_back kumi::pop_back
  //! @ingroup kumi_index_projections
  //! @brief Callable object removing the last (if any) element of `t`.
  //====================================================================================================================
  /**
    @ingroup kumi_pop_back

    @var pop_back

    The fields of a record type are taken in their declaration order.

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
        constexpr auto pop_back(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Base product type

    @subgroupheader{Return value}

      - A product type composed of all elements of `t` except its last. An empty `t` gives an empty product type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/push_pop.hpp pop_back_t

    The alias and the trait of `kumi::result` give the return type of kumi::pop_back.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/pop_back.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/pop_back.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/pop_back.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr pop_back_t pop_back{};

  namespace result
  {
    //! [push_front_t]
    template<kumi::concepts::product_type T, typename V>
    using push_front_t = decltype(kumi::push_front(kumi::declval<T>(), kumi::declval<V>()));

    template<kumi::concepts::product_type T, typename V> struct push_front
    {
      using type = kumi::result::push_front_t<T, V>;
    };

    //! [push_front_t]

    //! [pop_front_t]
    template<kumi::concepts::product_type T> using pop_front_t = decltype(kumi::pop_front(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct pop_front
    {
      using type = kumi::result::pop_front_t<T>;
    };

    //! [pop_front_t]

    //! [push_back_t]
    template<kumi::concepts::product_type T, typename V>
    using push_back_t = decltype(kumi::push_back(kumi::declval<T>(), kumi::declval<V>()));

    template<kumi::concepts::product_type T, typename V> struct push_back
    {
      using type = kumi::result::push_back_t<T, V>;
    };

    //! [push_back_t]

    //! [pop_back_t]
    template<kumi::concepts::product_type T> using pop_back_t = decltype(kumi::pop_back(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct pop_back
    {
      using type = kumi::result::pop_back_t<T>;
    };

    //! [pop_back_t]
  }
}
