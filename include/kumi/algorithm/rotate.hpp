//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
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
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else if constexpr ((R % kumi::size_v<T>) == 0)
        return kumi::_::builder(KUMI_FWD(t), kumi::function::indexes_for<T>{});
      else
        return kumi::_::builder(KUMI_FWD(t),
                                kumi::function::rotate_index_sequence<R % kumi::size_v<T>, kumi::size_v<T>>{});
    }
  };

  template<std::size_t R> struct rotate_right_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else if constexpr ((R % kumi::size_v<T>) == 0)
        return kumi::_::builder(KUMI_FWD(t), kumi::function::indexes_for<T>{});
      else
        return kumi::_::builder(
          KUMI_FWD(t),
          kumi::function::rotate_index_sequence<(kumi::size_v<T> - (R % kumi::size_v<T>)), kumi::size_v<T>>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_rotate_left kumi::rotate_left
  //! @ingroup kumi_index_projections
  //! @brief Callable object rotating the elements of a product type to the left.
  //====================================================================================================================
  /**
    @ingroup kumi_rotate_left

    @var rotate_left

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
        template<std::size_t R, concepts::product_type T>
        constexpr auto rotate_left(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}
      - `R`: Number of positions to rotate by, taken modulo the size of `t`

    @subgroupheader{Parameters}

      - `t`: Product type to rotate

    @subgroupheader{Return value}

      - A product type built by the [builder](@ref kumi::builder) of `t`, whose element `I` is the element
        `(I + R) % N` of `t`, `N` being the size of `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/rotate.hpp rotate_left_t

    The alias and the trait of `kumi::result` give the return type of kumi::rotate_left.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/rotate_left.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/rotate_left.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/rotate_left.cpp,snippet}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t R> inline constexpr rotate_left_t<R> rotate_left{};

  //====================================================================================================================
  //! @defgroup kumi_rotate_right kumi::rotate_right
  //! @ingroup kumi_index_projections
  //! @brief Callable object rotating the elements of a product type to the right.
  //====================================================================================================================
  /**
    @ingroup kumi_rotate_right

    @var rotate_right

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
        template<std::size_t R, concepts::product_type T>
        constexpr auto rotate_right(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}
      - `R`: Number of positions to rotate by, taken modulo the size of `t`

    @subgroupheader{Parameters}

      - `t`: Product type to rotate

    @subgroupheader{Return value}

      - A product type built by the [builder](@ref kumi::builder) of `t`, whose element `I` is the element
        `(I + N - R % N) % N` of `t`, `N` being the size of `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/rotate.hpp rotate_right_t

    The alias and the trait of `kumi::result` give the return type of kumi::rotate_right.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/rotate_right.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/rotate_right.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/rotate_right.cpp,snippet}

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
