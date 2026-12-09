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
  struct reverse_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else return kumi::_::builder(KUMI_FWD(t), kumi::function::reverse_index_sequence<kumi::size_v<T>>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_reverse kumi::reverse
  //! @ingroup kumi_index_projections
  //! @brief Callable object reversing elements of a product type
  //====================================================================================================================
  /**
    @ingroup kumi_reverse

    @var reverse

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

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
        constexpr auto reverse(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to reverse

    @subgroupheader{Return value}

      - A product type with the type of `t` and elements equal to (get<index<size_v<T> - 1 - Idx>>(t)...);

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reverse.hpp reverse_t

    Computes the return type of a call to kumi::reverse

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/reverse.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/reverse.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/reverse.cpp}

    @tab_end

    @compile_time{reverse}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr reverse_t reverse{};

  namespace result
  {
    //! [reverse_t]
    template<kumi::concepts::product_type T> using reverse_t = decltype(kumi::reverse(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct reverse
    {
      using type = kumi::result::reverse_t<T>;
    };

    //! [reverse_t]
  }
}
