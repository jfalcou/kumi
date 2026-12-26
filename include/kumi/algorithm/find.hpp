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
    template<typename Pred, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr std::size_t locate_(Pred p, T&& t, std::index_sequence<I...>) noexcept
    {
      std::size_t idx = kumi::size_v<T>;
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
      else if constexpr (kumi::concepts::record_type<T>) return (*this)(kumi::values_of(KUMI_FWD(t)), p);
      else return kumi::_::locate_(p, KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_locate kumi::locate
  //! @ingroup kumi_queries
  //! @brief Callable object returning the first index at which a product type has an element satisfying a predicate.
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
        constexpr std::size_t locate(T && t, Pred p) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to process
      - `p`: Unary predicate, returning a value convertible to `bool` for every element of `t`

    @subgroupheader{Return value}

      - The index of the first element of `t` for which `p` returns `true`, or `kumi::size_v<T>` when no element does.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/locate.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/locate.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/locate.cpp,snippet}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr locate_t locate{};
}
