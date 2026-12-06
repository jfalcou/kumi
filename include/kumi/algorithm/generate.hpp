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
    template<typename F, typename Out, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto generate_(kumi::_::adl_tag_t,
                                             F&& f,
                                             kumi::as<Out>,
                                             std::index_sequence<I...>) noexcept
    {
      return kumi::_::make_as<Out>{}(kumi::invoke(KUMI_FWD(f), kumi::index<I>)...);
    }
  }

  template<std::size_t N> struct generate_t
  {
    template<typename Function, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Function const& f, kumi::as<Out> out = {}) const noexcept
    {
      return generate_(kumi::_::adl_tag, f, out, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct fill_t
  {
    template<typename T, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T const& v, kumi::as<Out> out = {}) const noexcept
    {
      return generate_(kumi::_::adl_tag, [&v](auto) { return v; }, out, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct iota_t
  {
    template<typename T, typename Out = kumi::array<>>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T v, kumi::as<Out> out = {}) const noexcept
    {
      return generate_(
        kumi::_::adl_tag, [&v](auto I) { return static_cast<T>(v + I); }, out, std::make_index_sequence<N>{});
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
      - `Out`: Product type to build, defaulting to `kumi::array<>`. `kumi::as<kumi::tuple<>>` and
        `kumi::as<kumi::tuple<int>>` give the same result.

    @subgroupheader{Parameters}

      - `f`: Callable object, called with the kumi::index_t value `kumi::index<k>` for each `k` from 0 to `N - 1`
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `f(kumi::index<0>)`, ..., `f(kumi::index<N - 1>)`. The kumi::builder of `Out` makes
        it. When `Out` is the default, it is a kumi::array of their type when these results share one type, and a
        kumi::tuple otherwise. Results of type `std::reference_wrapper<T>` then give a kumi::tuple of `T&`, since a
        kumi::array of references models no kumi::concepts::power_type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp generate_t

    Computes the return type of a call to kumi::generate

    @groupheader{Example}

    @godbolt{doc/tuple/algo/generate.cpp}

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
      - `Out`: Product type to build, defaulting to `kumi::array<>`. `kumi::as<kumi::tuple<>>` and
        `kumi::as<kumi::tuple<int>>` give the same result.

    @subgroupheader{Parameters}

      - `v`: Value to replicate
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `N` copies of `v`. The kumi::builder of `Out` makes it, a `kumi::array<V, N>` when
        `Out` is the default. A `v` of type `std::reference_wrapper<T>` then gives a kumi::tuple of `N` references of
        type `T&`, since a kumi::array of references models no kumi::concepts::power_type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp fill_t

    Computes the return type of a call to kumi::fill

    @groupheader{Example}

    @godbolt{doc/tuple/algo/fill.cpp}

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
      - `Out`: Product type to build, defaulting to `kumi::array<>`. `kumi::as<kumi::tuple<>>` and
        `kumi::as<kumi::tuple<int>>` give the same result.

    @subgroupheader{Parameters}

      - `v`: Initial value
      - `out`: kumi::as wrapper of `Out`

    @subgroupheader{Return value}

      - A product type containing `v + k` converted to the type of `v`, for each `k` from 0 to `N - 1`. The
        kumi::builder of `Out` makes it, a `kumi::array<V, N>` when `Out` is the default.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/generate.hpp iota_t

    Computes the return type of a call to kumi::iota

    @groupheader{Example}

    @godbolt{doc/tuple/algo/iota.cpp}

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
