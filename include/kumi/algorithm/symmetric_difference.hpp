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
  struct left_symmetric_difference_t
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
        return kumi::_::builder(kumi::forward_as_tuple(KUMI_FWD(ts)...), kumi::_::symdiff_inner_t<list_t, order_t>{},
                                kumi::_::symdiff_outer_t<list_t, order_t>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_left_symmetric_difference kumi::left_symmetric_difference
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the first argument
  //!        and of the remaining ones whose types appear in an odd number of the input sets.
  //====================================================================================================================
  /**
    @ingroup kumi_left_symmetric_difference

    @var left_symmetric_difference

    For variadic calls, the result is the symmetric difference of all arguments: the elements whose
    types appear in an odd number of the input sets, in argument order. For two arguments these are
    the elements of the first not in the second, followed by the elements of the second not in the
    first.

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
        constexpr auto left_symmetric_difference(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types to combine

    @subgroupheader{Return value}

      - A product type containing the elements whose types appear in an odd number of the input sets.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/symmetric_difference.hpp left_symmetric_difference_t

    `kumi::result::left_symmetric_difference_t` and its trait `kumi::result::left_symmetric_difference` give the
    return type of kumi::left_symmetric_difference.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/symmetric_difference.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/symmetric_difference.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr left_symmetric_difference_t left_symmetric_difference{};

  struct right_symmetric_difference_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using list_t = kumi::tuple<std::remove_cvref_t<Ts>...>;
        using order_t = kumi::_::symdiff_right_order_t<kumi::function::indexes_for<list_t>>;
        return kumi::_::builder(kumi::forward_as_tuple(KUMI_FWD(ts)...), kumi::_::symdiff_inner_t<list_t, order_t>{},
                                kumi::_::symdiff_outer_t<list_t, order_t>{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_right_symmetric_difference kumi::right_symmetric_difference
  //! @ingroup kumi_type_projections
  //! @brief Callable object returning a product type containing the elements of the second argument,
  //!        then the first one, then the remaining ones, in that order, whose types appear in an
  //!        odd number of the input sets.
  //====================================================================================================================
  /**
    @ingroup kumi_right_symmetric_difference

    @var right_symmetric_difference

    For variadic calls, the result is the symmetric difference of all arguments: the elements whose
    types appear in an odd number of the input sets, with the second argument visited first. For two
    arguments these are the elements of the second not in the first, followed by the elements of the
    first not in the second.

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
        constexpr auto right_symmetric_difference(Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Product Types to combine

    @subgroupheader{Return value}

      - A product type containing the elements whose types appear in an odd number of the input sets,
        with the elements of the second argument first.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/symmetric_difference.hpp right_symmetric_difference_t

    `kumi::result::right_symmetric_difference_t` and its trait `kumi::result::right_symmetric_difference` give the
    return type of kumi::right_symmetric_difference.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/symmetric_difference.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/symmetric_difference.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr right_symmetric_difference_t right_symmetric_difference{};

  namespace result
  {
    //! [left_symmetric_difference_t]
    template<kumi::concepts::product_type... Ts>
    using left_symmetric_difference_t = decltype(kumi::left_symmetric_difference(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct left_symmetric_difference
    {
      using type = kumi::result::left_symmetric_difference_t<Ts...>;
    };

    //! [left_symmetric_difference_t]

    //! [right_symmetric_difference_t]
    template<kumi::concepts::product_type... Ts>
    using right_symmetric_difference_t = decltype(kumi::right_symmetric_difference(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct right_symmetric_difference
    {
      using type = kumi::result::right_symmetric_difference_t<Ts...>;
    };

    //! [right_symmetric_difference_t]
  }
}
