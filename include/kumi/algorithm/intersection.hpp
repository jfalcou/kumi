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
  struct left_intersection_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        return kumi::_::builder(kumi::get<0>(kumi::forward_as_tuple(KUMI_FWD(ts)...)),
                                kumi::_::intersection_proj_t<kumi::tuple<std::remove_cvref_t<Ts>...>, 0>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_left_intersection kumi::left_intersection
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the first argument
  //!        whose types are present in every one of the remaining arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_left_intersection

    @var left_intersection

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note This function does not take part in overload resolution if the input product types do not follow the same
          semantic. @see concepts::follows_same_semantic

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
        template<concepts::product_type... Ts>
        constexpr auto left_intersection(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types, in order; the first is filtered against the remaining ones, of which
        every one must contain the element's type

    @subgroupheader{Return value}

      - A product type containing the elements of the first argument whose types appear in every
        remaining argument.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/intersection.hpp left_intersection_t

    `kumi::result::left_intersection_t` and its trait `kumi::result::left_intersection` give the return type of
    kumi::left_intersection.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/intersection.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/intersection.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr left_intersection_t left_intersection{};

  struct right_intersection_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        constexpr std::size_t tgt = (sizeof...(Ts) > 1) ? 1 : 0;
        return kumi::_::builder(kumi::get<tgt>(kumi::forward_as_tuple(KUMI_FWD(ts)...)),
                                kumi::_::intersection_proj_t<kumi::tuple<std::remove_cvref_t<Ts>...>, tgt>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_right_intersection kumi::right_intersection
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the second argument
  //!        whose types are present in every one of the remaining arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_right_intersection

    @var right_intersection

    On record types, this function operates on the underlying values, not on the fields themselves.

    @note This function does not take part in overload resolution if the input product types do not follow the same
          semantic. @see concepts::follows_same_semantic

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
        template<concepts::product_type... Ts>
        constexpr auto right_intersection(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types, in order; the second is filtered against the remaining ones, of which
        every one must contain the element's type

    @subgroupheader{Return value}

      - A product type containing the elements of the second argument whose types appear in every
        other argument.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/intersection.hpp right_intersection_t

    `kumi::result::right_intersection_t` and its trait `kumi::result::right_intersection` give the return type of
    kumi::right_intersection.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/intersection.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/intersection.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr right_intersection_t right_intersection{};

  namespace result
  {
    //! [left_intersection_t]
    template<kumi::concepts::product_type... Ts>
    using left_intersection_t = decltype(kumi::left_intersection(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct left_intersection
    {
      using type = kumi::result::left_intersection_t<Ts...>;
    };

    //! [left_intersection_t]

    //! [right_intersection_t]
    template<kumi::concepts::product_type... Ts>
    using right_intersection_t = decltype(kumi::right_intersection(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct right_intersection
    {
      using type = kumi::result::right_intersection_t<Ts...>;
    };

    //! [right_intersection_t]
  }
}
