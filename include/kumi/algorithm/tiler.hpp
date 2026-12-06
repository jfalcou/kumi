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
  namespace _
  {
    template<std::size_t N, std::size_t O, std::size_t Sz, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto tiles_(kumi::_::adl_tag_t, T&& t, std::index_sequence<I...>)
    {
      return kumi::_::outer_builder_t<T>::make(kumi::_::builder(
        KUMI_FWD(t), kumi::function::slice_index_sequence<I * O, (I * O + N < Sz) ? (I * O + N) : Sz>{})...);
    }
  }

  template<std::size_t N, std::size_t O> struct tiles_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      static_assert(N > 0 && N <= kumi::size_v<T>, "[KUMI] - Invalid tile size");

      if constexpr (N == kumi::size_v<T>) return kumi::_::outer_builder_t<T>::make(t);
      else
      {
        constexpr auto range = std::make_index_sequence<1 + (kumi::size_v<T> - N + O - 1) / O>{};
        return kumi::_::tiles_<N, O, kumi::size_v<T>>(kumi::_::adl_tag, KUMI_FWD(t), range);
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_tiles kumi::tiles
  //! @ingroup kumi_restructurings
  //! @brief Callable object creating a product type of product types, each containing `N` consecutive elements from
  //!   `t`. Tiles starts at 0 and advance by `O` element each time.
  //====================================================================================================================
  /**
    @ingroup kumi_tiles

    @var tiles

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note Tiles is the most general form of tiling each inner product_type is a tile over `t`
          starting at index `tile_size * tile_number`. The last tile will be smaller if the
          size of the product type is not a multiple of the tile size.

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
        template<std::size_t N, std::size_t O, concepts::product_type T>
        constexpr auto tiles(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Size of the tile to generate
      - `O`: Offset from the beginning of the previous tile

    @subgroupheader{Parameters}

      - `t`: Product Type from which to extract the tiles

    @subgroupheader{Return value}

      - A product type of product types, each containing at most `N` consecutive elements of `t` offset by O. It is a
        kumi::array when `t` is a kumi::array or models kumi::concepts::power_type and the tiles share one type, and a
        kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp tiles_t

    Computes the return type of a call to kumi::tiles

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/tiles.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/tiles.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t N, std::size_t O> inline constexpr tiles_t<N, O> tiles{};

  //====================================================================================================================
  //! @defgroup kumi_windows kumi::windows
  //! @ingroup kumi_restructurings
  //! @brief Callable object creating a product type of product types, each containing `N` consecutive elements from
  //!   `t`. Windows starts at 0 and advance by `1` element each time.
  //====================================================================================================================
  /**
    @ingroup kumi_windows

    @var windows

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note Windows behaves like overlapping tiles: each inner product_type is a tile over `t`
          starting at index `tile_number`. All the windows are of the same size.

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
        template<std::size_t N, concepts::product_type T>
        constexpr auto windows(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Size of the window to generate

    @subgroupheader{Parameters}

      - `t`: Product Type from which to extract the windows

    @subgroupheader{Return value}

      - A product type of product types, each containing `N` consecutive elements of `t`. It is a kumi::array when `t`
        is a kumi::array or models kumi::concepts::power_type and these product types share one type, and a kumi::tuple
        otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp windows_t

    Computes the return type of a call to kumi::windows

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/windows.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/windows.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr tiles_t<N, 1> windows{};

  //====================================================================================================================
  //! @defgroup kumi_chunks kumi::chunks
  //! @ingroup kumi_restructurings
  //! @brief Callable object creating a product type of product types, each containing `N` consecutive elements from
  //!   `t`. Chunks starts at 0 and advance by `N` element each time.
  //====================================================================================================================
  /**
    @ingroup kumi_chunks

    @var chunks

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note Chunks behaves like paving tiles: each inner product_type is a tile over `t`
          starting at index `chunk_size * chunk_number`. The last chunk will be smaller if the
          size of the product_type is not a multiple of the chunk size.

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
        template<std::size_t N, concepts::product_type T>
        constexpr auto chunks(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Size of the chunks to generate

    @subgroupheader{Parameters}

      - `t`: Product Type from which to extract the chunks

    @subgroupheader{Return value}

      - A product type of product types, each containing at most `N` consecutive elements of `t`. It is a kumi::array
        when `t` is a kumi::array or models kumi::concepts::power_type and these product types share one type, and a
        kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp chunks_t

    Computes the return type of a call to kumi::chunks

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/chunks.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/chunks.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr tiles_t<N, N> chunks{};

  namespace result
  {
    //! [tiles_t]
    template<std::size_t N, std::size_t O, kumi::concepts::product_type T>
    using tiles_t = decltype(kumi::tiles<N, O>(kumi::declval<T>()));

    template<std::size_t N, std::size_t O, kumi::concepts::product_type T> struct tiles
    {
      using type = kumi::result::tiles_t<N, O, T>;
    };

    //! [tiles_t]

    //! [windows_t]
    template<std::size_t N, kumi::concepts::product_type T>
    using windows_t = decltype(kumi::windows<N>(kumi::declval<T>()));

    template<std::size_t N, kumi::concepts::product_type T> struct windows
    {
      using type = kumi::result::windows_t<N, T>;
    };

    //! [windows_t]

    //! [chunks_t]
    template<std::size_t N, kumi::concepts::product_type T>
    using chunks_t = decltype(kumi::chunks<N>(kumi::declval<T>()));

    template<std::size_t N, kumi::concepts::product_type T> struct chunks
    {
      using type = kumi::result::chunks_t<N, T>;
    };

    //! [chunks_t]
  }
}
