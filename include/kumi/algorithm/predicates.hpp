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
    template<typename T, typename Pred, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto all_of_(T&& t, Pred p, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return (kumi::invoke(p, kumi::field_value_of(get<I>(KUMI_FWD(t)))) && ...);
      else return (kumi::invoke(p, get<I>(KUMI_FWD(t))) && ...);
    }

    template<typename T, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto all_of_(T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>) return (kumi::field_value_of(get<I>(KUMI_FWD(t))) && ...);
      else return (get<I>(KUMI_FWD(t)) && ...);
    }

    template<typename T, typename Pred, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto any_of_(T&& t, Pred p, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return (kumi::invoke(p, kumi::field_value_of(get<I>(KUMI_FWD(t)))) || ...);
      else return (kumi::invoke(p, get<I>(KUMI_FWD(t))) || ...);
    }

    template<typename T, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto any_of_(T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>) return (kumi::field_value_of(get<I>(KUMI_FWD(t))) || ...);
      else return (get<I>(KUMI_FWD(t)) || ...);
    }

    template<typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr std::size_t count_(T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return ((static_cast<bool>(kumi::field_value_of(get<I>(KUMI_FWD(t))))) + ... + 0ULL);
      else return ((static_cast<bool>(get<I>(KUMI_FWD(t)))) + ... + 0ULL);
    }

    template<typename Pred, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr std::size_t count_if_(T&& t, Pred p, std::index_sequence<I...>)
    {
      [[maybe_unused]] constexpr std::size_t o = 1ULL;
      [[maybe_unused]] constexpr std::size_t z = 0ULL;
      if constexpr (kumi::concepts::record_type<T>)
        return ((kumi::invoke(p, kumi::field_value_of(get<I>(KUMI_FWD(t)))) ? o : z) + ... + z);
      else return ((kumi::invoke(p, get<I>(KUMI_FWD(t))) ? o : z) + ... + z);
    }
  }

  struct all_of_t
  {
    template<typename Pred, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Pred p) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return true;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::invoke(p, kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::invoke(p, get<0>(KUMI_FWD(t)));
      else return kumi::_::all_of_(KUMI_FWD(t), p, kumi::function::indexes_for<T>{});
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return true;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return !!kumi::field_value_of(get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return !!get<0>(KUMI_FWD(t));
      else return kumi::_::all_of_(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  struct any_of_t
  {
    template<typename Pred, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Pred p) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return false;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return kumi::invoke(p, kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return kumi::invoke(p, get<0>(KUMI_FWD(t)));
      else return kumi::_::any_of_(KUMI_FWD(t), p, kumi::function::indexes_for<T>{});
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return false;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return !!kumi::field_value_of(get<0>(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return !!get<0>(KUMI_FWD(t));
      else return kumi::_::any_of_(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  struct none_of_t
  {
    template<typename Pred, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Pred p) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return true;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return !kumi::invoke(p, kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return !kumi::invoke(p, get<0>(KUMI_FWD(t)));
      else return !kumi::_::any_of_(KUMI_FWD(t), p, kumi::function::indexes_for<T>{});
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return true;
      else if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::record_type<T>)
        return !(!!kumi::field_value_of(get<0>(KUMI_FWD(t))));
      else if constexpr (kumi::concepts::sized_product_type<T, 1>) return !(!!get<0>(KUMI_FWD(t)));
      else return !kumi::_::any_of_(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  struct count_if_t
  {
    template<typename Pred, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr std::size_t operator()(T&& t, Pred p) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return 0ULL;
      else return kumi::_::count_if_(KUMI_FWD(t), p, kumi::function::indexes_for<T>{});
    }
  };

  struct count_t
  {
    template<kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr std::size_t operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return 0ULL;
      else return kumi::_::count_(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_all_of kumi::all_of
  //! @ingroup kumi_queries
  //! @brief Callable object checking if a unary predicate p returns true for every element of t.
  //====================================================================================================================
  /**
    @ingroup kumi_all_of

    @var all_of

    On a record type, the function operates on the underlying elements of the fields.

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
        template<concepts::product_type T, typename Pred>
        constexpr auto all_of(T && t, Pred p) noexcept;

        template<concepts::product_type T, typename Pred>
        constexpr auto all_of(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process
      - `p`: Unary predicate

    @subgroupheader{Return value}

      - The evaluation of `p(get<0>(t)) && ... && p(get<N-1>(t))` where `N` is the size of `t`.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/all_of.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/all_of.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/all_of.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr all_of_t all_of{};

  //====================================================================================================================
  //! @defgroup kumi_any_of kumi::any_of
  //! @ingroup kumi_queries
  //! @brief Callable object checking if a unary predicate p returns true for any element of t.
  //====================================================================================================================
  /**
    @ingroup kumi_any_of

    @var any_of

    On a record type, the function operates on the underlying elements of the fields.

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
        template<concepts::product_type T, typename Pred>
        constexpr auto any_of(T && t, Pred p) noexcept;

        template<concepts::product_type T, typename Pred>
        constexpr auto any_of(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process
      - `p`: Unary predicate

    @subgroupheader{Return value}

      - The evaluation of `p(get<0>(t)) || ... || p(get<N-1>(t))` where `N` is the size of `t`.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/any_of.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/any_of.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/any_of.cpp}

    @tab_end

    @compile_time{any_of}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr any_of_t any_of{};

  //====================================================================================================================
  //! @defgroup kumi_none_of kumi::none_of
  //! @ingroup kumi_queries
  //! @brief Callable object checking if a unary predicate p does not return true for any element in t.
  //====================================================================================================================
  /**
    @ingroup kumi_none_of

    @var none_of

    On a record type, the function operates on the underlying elements of the fields.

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
        template<concepts::product_type T, typename Pred>
        constexpr auto none_of(T && t, Pred p) noexcept;

        template<concepts::product_type T, typename Pred>
        constexpr auto none_of(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process
      - `p`: Unary predicate

    @subgroupheader{Return value}

      - The evaluation of `!any_of(t,p)`.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/none_of.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/none_of.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/none_of.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr none_of_t none_of{};

  //====================================================================================================================
  //! @defgroup kumi_count_if kumi::count_if
  //! @ingroup kumi_queries
  //! @brief Callable object counting the number of elements of t satisfying predicates p.
  //====================================================================================================================
  /**
    @ingroup kumi_count_if

    @var count_if

    On a record type, the function operates on the underlying elements of the fields.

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
        template<concepts::product_type T, typename Pred>
        constexpr auto count_if(T && t, Pred p) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process
      - `p`: Unary predicate

    @subgroupheader{Return value}

      - Number of elements satisfying the condition.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/count_if.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/count_if.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/count_if.cpp}

    @tab_end

    @compile_time{count_if}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr count_if_t count_if{};

  //====================================================================================================================
  //! @defgroup kumi_count kumi::count
  //! @ingroup kumi_queries
  //! @brief Callable object counting the number of elements of t not equivalent to false.
  //====================================================================================================================
  /**
    @ingroup kumi_count

    @var count

    On a record type, the function operates on the underlying elements of the fields.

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
        constexpr auto count(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process

    @subgroupheader{Return value}

      - Number of elements not equivalent to `false`.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/count.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/count.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/count.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr count_t count{};
}
