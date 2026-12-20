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
  struct front_t
  {
    template<kumi::concepts::non_empty_product_type T>
    [[nodiscard]] KUMI_ABI constexpr decltype(auto) operator()(T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(kumi::values_of(KUMI_FWD(t)));
      else return get<0>(KUMI_FWD(t));
    }
  };

  struct back_t
  {
    template<kumi::concepts::non_empty_product_type T>
    [[nodiscard]] KUMI_ABI constexpr decltype(auto) operator()(T&& t) const
    {
      if constexpr (kumi::concepts::record_type<T>) return (*this)(kumi::values_of(KUMI_FWD(t)));
      else return get<kumi::size_v<T> - 1>(KUMI_FWD(t));
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_front kumi::front
  //! @ingroup kumi_index_projections
  //! @brief Callable object used to retrieve the front of a product type
  //====================================================================================================================
  /**
    @ingroup kumi_front

    @var front

    @note This function does not take part in overload resolution if t is an empty product type.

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
        [[nodiscard]] constexpr decltype(auto) front(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to access

    @subgroupheader{Return value}

      - A reference to the first element of the product type `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/back_front.hpp front_t

    `kumi::result::front_t` and its trait `kumi::result::front` give the return type of kumi::front.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/back-front.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/back-front.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/back-front.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr front_t front{};

  //====================================================================================================================
  //! @defgroup kumi_back kumi::back
  //! @ingroup kumi_index_projections
  //! @brief Callable object used to retrieve the back of a product type
  //====================================================================================================================
  /**
    @ingroup kumi_back

    @var back

    @note This function does not take part in overload resolution if t is an empty product type.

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
        [[nodiscard]] constexpr decltype(auto) back(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type to access

    @subgroupheader{Return value}

      - A reference to the last element of the product type `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/back_front.hpp back_t

    `kumi::result::back_t` and its trait `kumi::result::back` give the return type of kumi::back.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/back-front.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/back-front.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/back-front.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr back_t back{};

  namespace result
  {
    //! [front_t]
    template<kumi::concepts::product_type T> using front_t = kumi::stored_member_t<0, T>;

    template<kumi::concepts::product_type T> struct front
    {
      using type = kumi::result::front_t<T>;
    };

    //! [front_t]

    //! [back_t]
    template<kumi::concepts::product_type T> using back_t = kumi::stored_member_t<kumi::size_v<T> - 1, T>;

    template<kumi::concepts::product_type T> struct back
    {
      using type = kumi::result::back_t<T>;
    };

    //! [back_t]
  }
}
