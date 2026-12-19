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
    template<typename Pred, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr std::size_t locate_(Pred p, T&& t, std::index_sequence<I...>) noexcept
    {
      std::size_t idx = kumi::size_v<T>;
      if constexpr (kumi::concepts::record_type<T>)
        ((kumi::invoke(p, kumi::field_value_of(get<I>(KUMI_FWD(t)))) && ((idx = I), true)) ||
         ...); // NOSONAR - S912: Intended side effect accumulating index from fold expression
      else
        ((kumi::invoke(p, get<I>(KUMI_FWD(t))) && ((idx = I), true)) ||
         ...); // NOSONAR - S912: Intended side effect accumulating index from fold expression
      return idx;
    }
  }

  struct locate_t
  {
    template<typename Pred, kumi::concepts::product_type T>
    [[nodiscard]] KUMI_ABI constexpr std::size_t operator()(T&& t, Pred p) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return 0;
      else return kumi::_::locate_(p, KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_locate kumi::locate
  //! @ingroup kumi_queries
  //! @brief Callable object returning the index of a value whose type satisfies a given predicate
  //====================================================================================================================
  /**
    @ingroup kumi_locate

    @var locate

    On record types, this function operates as if the elements are ordered. The considered order is the order of
    declaration.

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
        template<concepts::product_type T, typename Pred>
        constexpr auto locate(T && t, Pred p) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to process
      - `p`: Unary predicate. p must return a value convertible to `bool` for every element of t.

    @subgroupheader{Return value}

      - The integral index of the element inside `t` that matches the predicate, size_v<T> otherwise.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/locate.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/locate.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/locate.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr locate_t locate{};
}
