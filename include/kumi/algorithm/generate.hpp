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
    template<typename F, typename Out, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto generate_(F&& f, kumi::as<Out>, std::index_sequence<I...>) noexcept
    {
      return kumi::_::make_as<Out>{}(kumi::invoke(KUMI_FWD(f), kumi::index<I>)...);
    }

    template<typename T, typename Out, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto fill_([[maybe_unused]] T const& v, kumi::as<Out>, std::index_sequence<I...>) noexcept
    {
      return kumi::_::make_as<Out>{}((static_cast<void>(I), static_cast<std::decay_t<T const&>>(v))...);
    }

    template<typename T, typename Out, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto iota_([[maybe_unused]] T v, kumi::as<Out>, std::index_sequence<I...>) noexcept
    {
      return kumi::_::make_as<Out>{}(static_cast<T>(v + kumi::index<I>)...);
    }
  }

  template<std::size_t N> struct generate_t
  {
    template<typename Function, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function const& f, kumi::as<Out> out = {}) const noexcept
    {
      return kumi::_::generate_(f, out, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct fill_t
  {
    template<typename T, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T const& v, kumi::as<Out> out = {}) const noexcept
    {
      return kumi::_::fill_(v, out, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct iota_t
  {
    template<typename T, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T v, kumi::as<Out> out = {}) const noexcept
    {
      return kumi::_::iota_(v, out, std::make_index_sequence<N>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_generate kumi::generate
  //! @ingroup kumi_generators
  //! @brief Callable object creating a product type containing `N` applications of the `f` Callable.
  //====================================================================================================================
  /**
    @ingroup kumi_generate

    @var generate

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<std::size_t N, typename Function, typename Out = kumi::array<>>
        constexpr auto generate(Function && f, kumi::as<Out> out = {}) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of values
      - `Out`: Kind of product type to build, `kumi::array<>` by default. Its template arguments are ignored.

    @subgroupheader{Parameters}

      - `f`: Callable object, called with the kumi::index_t value `kumi::index<k>` for each `k` from 0 to `N - 1`
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `f(kumi::index<0>)`, ..., `f(kumi::index<N - 1>)`. The kumi::builder of `Out` makes
        it. Results of type `std::reference_wrapper<T>` give elements of type `T&`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp generate_t

    The alias and the trait of `kumi::result` give the return type of kumi::generate.

    @groupheader{Example}

    @godbolt{doc/tuple/algo/generate.cpp,snippet}

  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr generate_t<N> generate{};

  //====================================================================================================================
  //! @defgroup kumi_fill kumi::fill
  //! @ingroup kumi_generators
  //! @brief Callable object creating a product type containing `N` copies of `v`.
  //====================================================================================================================
  /**
    @ingroup kumi_fill

    @var fill

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<std::size_t N, typename V, typename Out = kumi::array<>>
        constexpr auto fill(V const& v, kumi::as<Out> out = {}) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of replications
      - `Out`: Kind of product type to build, `kumi::array<>` by default. Its template arguments are ignored.

    @subgroupheader{Parameters}

      - `v`: Value to replicate
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `N` copies of `v`. The kumi::builder of `Out` makes it, a `kumi::array<V, N>` when
        `Out` is the default. A `v` of type `std::reference_wrapper<T>` gives elements of type `T&`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp fill_t

    The alias and the trait of `kumi::result` give the return type of kumi::fill.

    @groupheader{Example}

    @godbolt{doc/tuple/algo/fill.cpp,snippet}

  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr fill_t<N> fill{};

  //====================================================================================================================
  //! @defgroup kumi_iota kumi::iota
  //! @ingroup kumi_generators
  //! @brief Callable object creating a product type of `N` values increasing by 1 from `v`.
  //====================================================================================================================
  /**
    @ingroup kumi_iota

    @var iota

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<std::size_t N, typename V, typename Out = kumi::array<>>
        constexpr auto iota(V v, kumi::as<Out> out = {}) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of values
      - `Out`: Kind of product type to build, `kumi::array<>` by default. Its template arguments are ignored.

    @subgroupheader{Parameters}

      - `v`: Initial value
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `v + k` converted to the type of `v`, for each `k` from 0 to `N - 1`. The
        kumi::builder of `Out` makes it, a `kumi::array<V, N>` when `Out` is the default.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp iota_t

    The alias and the trait of `kumi::result` give the return type of kumi::iota.

    @groupheader{Example}

    @godbolt{doc/tuple/algo/iota.cpp,snippet}

  **/
  //====================================================================================================================
  template<std::size_t N> inline constexpr iota_t<N> iota{};

  namespace result
  {
    //! [generate_t]
    template<std::size_t N, typename Function, typename Out = kumi::array<>>
    using generate_t = decltype(kumi::generate<N>(kumi::declval<Function>(), kumi::as<Out>{}));

    template<std::size_t N, typename Function, typename Out = kumi::array<>> struct generate
    {
      using type = kumi::result::generate_t<N, Function, Out>;
    };

    //! [generate_t]

    //! [fill_t]
    template<std::size_t N, typename T, typename Out = kumi::array<>>
    using fill_t = decltype(kumi::fill<N>(kumi::declval<T>(), kumi::as<Out>{}));

    template<std::size_t N, typename T, typename Out = kumi::array<>> struct fill
    {
      using type = kumi::result::fill_t<N, T, Out>;
    };

    //! [fill_t]

    //! [iota_t]
    template<std::size_t N, typename T, typename Out = kumi::array<>>
    using iota_t = decltype(kumi::iota<N>(kumi::declval<T>(), kumi::as<Out>{}));

    template<std::size_t N, typename T, typename Out = kumi::array<>> struct iota
    {
      using type = kumi::result::iota_t<N, T, Out>;
    };

    //! [iota_t]
  }
}
