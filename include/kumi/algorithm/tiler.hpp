//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  namespace _
  {
    template<std::size_t N, std::size_t O, std::size_t Sz, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto tiles_(T&& t, std::index_sequence<I...>)
    {
      return kumi::_::make_as<T>{}(kumi::_::builder(
        KUMI_FWD(t), kumi::function::slice_index_sequence<I * O, (I * O + N < Sz) ? (I * O + N) : Sz>{})...);
    }
  }

  template<std::size_t N, std::size_t O> struct tiles_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      static_assert(N > 0 && N <= kumi::size_v<T>, "[KUMI] - Invalid tile size");
      static_assert(O > 0, "[KUMI] - Invalid tile step");

      if constexpr (O > 0)
      {
        // Every tile ends at the end of t or past it once O is larger than N, but starts before the end
        constexpr auto tiled = 1 + (kumi::size_v<T> - N + O - 1) / O;
        constexpr auto started = 1 + (kumi::size_v<T> - 1) / O;
        constexpr auto range = std::make_index_sequence<(tiled < started) ? tiled : started>{};
        return kumi::_::tiles_<N, O, kumi::size_v<T>>(KUMI_FWD(t), range);
      }
      else KUMI_UNREACHABLE();
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_tiles kumi::tiles
  //! @ingroup kumi_restructurings
  //! @brief Callable object cutting a product type into tiles of `N` consecutive elements, one starting every `O`
  //!   elements.
  //====================================================================================================================
  /**
    @ingroup kumi_tiles

    @var tiles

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
        template<std::size_t N, std::size_t O, concepts::product_type T>
        constexpr auto tiles(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Tile size, from 1 to the size of `t`
      - `O`: Distance between the first elements of two consecutive tiles, at least 1

    @subgroupheader{Parameters}

      - `t`: Product type to cut into tiles

    @subgroupheader{Return value}

      - A product type of tiles, whose kind follows the [power type](@ref kumi_power_type) rule. With `n` the
        size of `t`, the tile `k` contains the elements of `t` from index `k * O` to `%min(k * O + N, n) - 1`. There
        are `1 + ceil((n - N) / O)` tiles when `O` is at most `N`, and `ceil(n / O)` tiles otherwise.
      - Each tile is built by the [builder](@ref kumi::builder) of `t`, and an element of `t` of reference type stays
        a reference in it.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp tiles_t

    The alias and the trait of `kumi::result` give the return type of kumi::tiles.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/tiles.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/tiles.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/tiles.cpp,snippet}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t N, std::size_t O> inline constexpr tiles_t<N, O> tiles{};

  //====================================================================================================================
  //! @defgroup kumi_windows kumi::windows
  //! @ingroup kumi_restructurings
  //! @brief Callable object cutting a product type into windows of `N` consecutive elements, one starting at each
  //!   index.
  //====================================================================================================================
  /**
    @ingroup kumi_windows

    @var windows

    The fields of a record type are taken in their declaration order, and each field keeps its name.

    `kumi::windows<N>` is [kumi::tiles](@ref kumi_tiles) with `O` equal to 1.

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

      - `N`: Window size, from 1 to the size of `t`

    @subgroupheader{Parameters}

      - `t`: Product type to cut into windows

    @subgroupheader{Return value}

      - A product type of windows, whose kind follows the [power type](@ref kumi_power_type) rule. With `n`
        the size of `t`, there are `n - N + 1` windows, and the window `k` contains the elements of `t` from index `k`
        to `k + N - 1`.
      - Each window is built by the [builder](@ref kumi::builder) of `t`, and an element of `t` of reference type
        stays a reference in it.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp windows_t

    The alias and the trait of `kumi::result` give the return type of kumi::windows.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/windows.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/windows.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/windows.cpp,snippet}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr tiles_t<N, 1> windows{};

  //====================================================================================================================
  //! @defgroup kumi_chunks kumi::chunks
  //! @ingroup kumi_restructurings
  //! @brief Callable object cutting a product type into non-overlapping chunks of `N` consecutive elements.
  //====================================================================================================================
  /**
    @ingroup kumi_chunks

    @var chunks

    The fields of a record type are taken in their declaration order, and each field keeps its name.

    `kumi::chunks<N>` is [kumi::tiles](@ref kumi_tiles) with `O` equal to `N`.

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

      - `N`: Chunk size, from 1 to the size of `t`

    @subgroupheader{Parameters}

      - `t`: Product type to cut into chunks

    @subgroupheader{Return value}

      - A product type of chunks, whose kind follows the [power type](@ref kumi_power_type) rule. With `n` the
        size of `t`, there are `ceil(n / N)` chunks, and the chunk `k` contains the elements of `t` from index `k * N`
        to `%min((k + 1) * N, n) - 1`. The last chunk is shorter when `N` does not divide `n`.
      - Each chunk is built by the [builder](@ref kumi::builder) of `t`, and an element of `t` of reference type stays
        a reference in it.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/tiler.hpp chunks_t

    The alias and the trait of `kumi::result` give the return type of kumi::chunks.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/chunks.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/chunks.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/chunks.cpp,snippet}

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
