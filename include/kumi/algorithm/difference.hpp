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
  struct left_difference_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using list_t = kumi::tuple<std::remove_cvref_t<Ts>...>;
        return kumi::_::builder(kumi::get<0>(kumi::forward_as_tuple(KUMI_FWD(ts)...)),
                                kumi::_::difference_proj_t<list_t, 0>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_left_difference kumi::left_difference
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the first argument
  //!        whose types are not present in any of the remaining arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_left_difference

    @var left_difference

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
        constexpr auto left_difference(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types, in order; the first is filtered against the remaining ones

    @subgroupheader{Return value}

      - A product type containing the elements of the first argument whose types do not appear in
        any of the remaining arguments.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/difference.hpp left_difference_t

    `kumi::result::left_difference_t` and its trait `kumi::result::left_difference` give the return type of
    kumi::left_difference.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/difference.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/difference.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr left_difference_t left_difference{};

  struct right_difference_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using list_t = kumi::tuple<std::remove_cvref_t<Ts>...>;
        constexpr std::size_t tgt = (sizeof...(Ts) > 1) ? 1 : 0;
        return kumi::_::builder(kumi::get<tgt>(kumi::forward_as_tuple(KUMI_FWD(ts)...)),
                                kumi::_::difference_proj_t<list_t, tgt>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_right_difference kumi::right_difference
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the second argument
  //!        whose types are not present in any of the remaining arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_right_difference

    @var right_difference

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
        constexpr auto right_difference(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types, in order; the second is filtered against the remaining ones

    @subgroupheader{Return value}

      - A product type containing the elements of the second argument whose types do not appear in
        any of the other arguments.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/difference.hpp right_difference_t

    `kumi::result::right_difference_t` and its trait `kumi::result::right_difference` give the return type of
    kumi::right_difference.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/difference.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/difference.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr right_difference_t right_difference{};

  namespace result
  {
    //! [left_difference_t]
    template<kumi::concepts::product_type... Ts>
    using left_difference_t = decltype(kumi::left_difference(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct left_difference
    {
      using type = kumi::result::left_difference_t<Ts...>;
    };

    //! [left_difference_t]

    //! [right_difference_t]
    template<kumi::concepts::product_type... Ts>
    using right_difference_t = decltype(kumi::right_difference(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct right_difference
    {
      using type = kumi::result::right_difference_t<Ts...>;
    };

    //! [right_difference_t]
  }
}
