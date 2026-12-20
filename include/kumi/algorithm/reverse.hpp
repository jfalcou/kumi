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
  //! @brief Callable object reversing the element order of a product type.
  //====================================================================================================================
  /**
    @ingroup kumi_reverse

    @var reverse

    The fields of a record type are taken in their declaration order, and each field keeps its name.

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
        constexpr auto reverse(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to reverse

    @subgroupheader{Return value}

      - A product type built by the [builder](@ref kumi::builder) of `t`, whose element `I` is the element `N - 1 - I`
        of `t`, `N` being the size of `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reverse.hpp reverse_t

    `kumi::result::reverse_t` and its trait `kumi::result::reverse` give the return type of kumi::reverse.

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
