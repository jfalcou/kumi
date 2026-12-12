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
  struct left_union_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using list_t = kumi::tuple<std::remove_cvref_t<Ts>...>;
        using order_t = kumi::function::indexes_for<list_t>;
        return kumi::_::builder(kumi::forward_as_tuple(KUMI_FWD(ts)...),
                                kumi::_::union_inner_t<false, list_t, order_t>{},
                                kumi::_::union_outer_t<false, list_t, order_t>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_left_union kumi::left_union
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the first argument
  //!        followed by the elements of the remaining arguments whose types are not already present
  //!        (duplicate types removed, first occurrence wins).
  //====================================================================================================================
  /**
    @ingroup kumi_left_union

    @var left_union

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
        constexpr auto left_union(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types to merge, in order

    @subgroupheader{Return value}

      - A product type containing all elements of the first argument, followed by the elements of
        the remaining arguments whose types are not already present.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/union.hpp left_union_t

    Computes the return type of a call to kumi::left_union

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/union.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/union.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr left_union_t left_union{};

  struct right_union_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using list_t = kumi::tuple<std::remove_cvref_t<Ts>...>;
        using order_t = kumi::function::indexes_for<list_t>;
        return kumi::_::builder(kumi::forward_as_tuple(KUMI_FWD(ts)...),
                                kumi::_::union_inner_t<true, list_t, order_t>{},
                                kumi::_::union_outer_t<true, list_t, order_t>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_right_union kumi::right_union
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the last argument
  //!        preceded by the elements of the earlier arguments whose types are not present in a
  //!        later one (duplicate types removed, last occurrence wins).
  //====================================================================================================================
  /**
    @ingroup kumi_right_union

    @var right_union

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
        constexpr auto right_union(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types to merge, in order

    @subgroupheader{Return value}

      - A product type containing the elements of each argument whose types do not appear in a
        later argument.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/union.hpp right_union_t

    Computes the return type of a call to kumi::right_union

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/union.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/union.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr right_union_t right_union{};

  namespace result
  {
    //! [left_union_t]
    template<kumi::concepts::product_type... Ts>
    using left_union_t = decltype(kumi::left_union(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct left_union
    {
      using type = kumi::result::left_union_t<Ts...>;
    };

    //! [left_union_t]

    //! [right_union_t]
    template<kumi::concepts::product_type... Ts>
    using right_union_t = decltype(kumi::right_union(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct right_union
    {
      using type = kumi::result::right_union_t<Ts...>;
    };

    //! [right_union_t]
  }
}
