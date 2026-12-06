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
    template<typename F, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto generate_(kumi::_::adl_tag_t, F&& f, std::index_sequence<I...>) noexcept
    {
      return kumi::builder<kumi::array<>>::make(kumi::invoke(KUMI_FWD(f), kumi::index<I>)...);
    }
  }

  template<std::size_t N> struct generate_t
  {
    template<typename Function> [[nodiscard]] KUMI_ABI constexpr auto operator()(Function const& f) const noexcept
    {
      if constexpr (N == 0) return kumi::builder<kumi::array<>>::make();
      else return generate_(kumi::_::adl_tag, f, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct fill_t
  {
    template<typename T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T const& v) const noexcept
    {
      if constexpr (N == 0) return kumi::builder<kumi::array<>>::make();
      else return generate_(kumi::_::adl_tag, [&v](auto) { return v; }, std::make_index_sequence<N>{});
    }
  };

  template<std::size_t N> struct iota_t
  {
    template<typename T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T v) const noexcept
    {
      if constexpr (N == 0) return kumi::builder<kumi::array<>>::make();
      else
        return generate_(
          kumi::_::adl_tag, [&v](auto I) { return static_cast<T>(v + I); }, std::make_index_sequence<N>{});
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
        template<std::size_t N, typename Function>
        constexpr auto generate(Function && f) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of values

    @subgroupheader{Parameters}

      - `f`: Callable object, called with each kumi::index_t from 0 to `N - 1`

    @subgroupheader{Return value}

      - A product type containing `f(kumi::index<0>)`, ..., `f(kumi::index<N - 1>)`: a kumi::array of their type when
        these results share one type, and a kumi::tuple otherwise. Results of type `std::reference_wrapper<T>` give a
        kumi::tuple of `T&`, since a kumi::array of references models no kumi::concepts::power_type.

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
  //! @brief Callable object creating a kumi::array containing `N` copies of `v`.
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
        template<std::size_t N, typename V>
        constexpr auto fill(V const& v) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of replications

    @subgroupheader{Parameters}

      - `v`: Value to replicate

    @subgroupheader{Return value}

      - A kumi::array containing `N` copies of `v`. A `v` of type `std::reference_wrapper<T>` gives a kumi::tuple of
        `N` references of type `T&`, since a kumi::array of references models no kumi::concepts::power_type.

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
  //! @brief Callable object creating a kumi::array of `N` successive values from `v`.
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
        template<std::size_t N, typename V>
        constexpr auto iota(V v) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `N`: Number of values

    @subgroupheader{Parameters}

      - `v`: First value

    @subgroupheader{Return value}

      - A kumi::array containing `v + k` converted to the type of `v`, for each `k` from 0 to `N - 1`.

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
    template<std::size_t N, typename Function>
    using generate_t = decltype(kumi::generate<N>(kumi::declval<Function>()));

    template<std::size_t N, typename Function> struct generate
    {
      using type = kumi::result::generate_t<N, Function>;
    };

    //! [generate_t]

    //! [fill_t]
    template<std::size_t N, typename T> using fill_t = decltype(kumi::fill<N>(kumi::declval<T>()));

    template<std::size_t N, typename T> struct fill
    {
      using type = kumi::result::fill_t<N, T>;
    };

    //! [fill_t]

    //! [iota_t]
    template<std::size_t N, typename T> using iota_t = decltype(kumi::iota<N>(kumi::declval<T>()));

    template<std::size_t N, typename T> struct iota
    {
      using type = kumi::result::iota_t<N, T>;
    };

    //! [iota_t]
  }
}
