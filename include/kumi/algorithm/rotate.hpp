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
  template<std::size_t R> struct rotate_left_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else if constexpr ((R % kumi::size_v<T>) == 0) return KUMI_FWD(t);
      else
        return kumi::_::builder(KUMI_FWD(t),
                                kumi::function::rotate_index_sequence<R % kumi::size_v<T>, kumi::size_v<T>>{});
    }
  };

  template<std::size_t R> struct rotate_right_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else if constexpr ((R % kumi::size_v<T>) == 0) return KUMI_FWD(t);
      else
        return kumi::_::builder(
          KUMI_FWD(t),
          kumi::function::rotate_index_sequence<(kumi::size_v<T> - (R % kumi::size_v<T>)), kumi::size_v<T>>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_rotate_left kumi::rotate_left
  //! @ingroup kumi_index_projections
  //! @brief Callable object
  //====================================================================================================================
  /**
    @ingroup kumi_rotate_left

    @var rotate_left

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
        template<std::size_t R, concepts::product_type T>
        constexpr auto rotate_left(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}
      - `R`:  Rotation factor

    @subgroupheader{Parameters}

      - `t`: Product Type to rotate

    @subgroupheader{Return value}

      - A product type equivalent to `t` with elements rotated R positions to the left.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/rotate.hpp rotate_left_t

    Computes the return type of a call to kumi::rotate_left

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/rotate_left.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/rotate_left.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/rotate_left.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t R> inline constexpr rotate_left_t<R> rotate_left{};

  //====================================================================================================================
  //! @defgroup kumi_rotate_right kumi::rotate_right
  //! @ingroup kumi_index_projections
  //! @brief Callable object
  //====================================================================================================================
  /**
    @ingroup kumi_rotate_right

    @var rotate_right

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
        template<std::size_t R, concepts::product_type T>
        constexpr auto rotate_right(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}
      - `R`:  Rotation factor

    @subgroupheader{Parameters}

      - `t`: Product Type to rotate

    @subgroupheader{Return value}

      - A product type equivalent to `t` with elements rotated R positions to the right.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/rotate.hpp rotate_right_t

    Computes the return type of a call to kumi::rotate_right

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/rotate_right.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/rotate_right.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/rotate_right.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t R> inline constexpr rotate_right_t<R> rotate_right{};

  namespace result
  {
    //! [rotate_left_t]
    template<std::size_t R, kumi::concepts::product_type T>
    using rotate_left_t = decltype(kumi::rotate_left<R>(kumi::declval<T>()));

    template<std::size_t R, kumi::concepts::product_type T> struct rotate_left
    {
      using type = kumi::result::rotate_left_t<R, T>;
    };

    //! [rotate_left_t]

    //! [rotate_right_t]
    template<std::size_t R, kumi::concepts::product_type T>
    using rotate_right_t = decltype(kumi::rotate_right<R>(kumi::declval<T>()));

    template<std::size_t R, kumi::concepts::product_type T> struct rotate_right
    {
      using type = kumi::result::rotate_right_t<R, T>;
    };

    //! [rotate_right_t]
  }
}
