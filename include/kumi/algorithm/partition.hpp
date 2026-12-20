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
    template<typename T, template<typename> typename Pred, std::size_t... I>
    KUMI_HIDDEN_ABI consteval auto select_in_(std::index_sequence<I...>) noexcept
    {
      return kumi::function::select_index_sequence<(Pred<kumi::stored_element_t<I, T>>::value)...>{};
    }

    template<typename T, template<typename> typename Pred, std::size_t... I>
    KUMI_HIDDEN_ABI consteval auto select_out_(std::index_sequence<I...>) noexcept
    {
      return kumi::function::select_index_sequence<(!Pred<kumi::stored_element_t<I, T>>::value)...>{};
    }
  }

  template<template<typename> typename Pred> struct partition_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>)
        return kumi::tuple{kumi::_::make_as<T>{}(), kumi::_::make_as<T>{}()};
      else
      {
        constexpr auto in = kumi::_::select_in_<T, Pred>(kumi::function::indexes_for<T>{});
        constexpr auto out = kumi::_::select_out_<T, Pred>(kumi::function::indexes_for<T>{});
        return kumi::tuple{kumi::_::builder(KUMI_FWD(t), in), kumi::_::builder(KUMI_FWD(t), out)};
      }
    }
  };

  template<template<typename> typename Pred> struct filter_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else
      {
        constexpr auto pos = kumi::_::select_in_<T, Pred>(kumi::function::indexes_for<T>{});
        return kumi::_::builder(KUMI_FWD(t), pos);
      }
    }
  };

  template<template<typename> typename Pred> struct filter_not_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const noexcept
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else
      {
        constexpr auto pos = kumi::_::select_out_<T, Pred>(kumi::function::indexes_for<T>{});
        return kumi::_::builder(KUMI_FWD(t), pos);
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_partition kumi::partition
  //! @ingroup kumi_type_projections
  //! @brief Callable object partitioning a product type over a predicate
  //====================================================================================================================
  /**
    @ingroup kumi_partition

    @var partition

    On a record type, `Pred` is applied directly to the underlying elements of the fields.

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
        template<template<typename> typename Pred, concepts::product_type T>
        constexpr auto partition(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Pred`:  Compile-time predicate

    @subgroupheader{Parameters}

      - `t`: Product Type to process

    @subgroupheader{Return value}

      - A tuple containing the product type of all values whose types satisfy `Pred` in `t`
              and the product type of all values whose types do not satisfy `Pred`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/partition.hpp partition_t

    `kumi::result::partition_t` and its trait `kumi::result::partition` give the return type of kumi::partition.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/partition.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/partition.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<template<typename> typename Pred> inline constexpr partition_t<Pred> partition{};

  //====================================================================================================================
  //! @defgroup kumi_filter kumi::filter
  //! @ingroup kumi_type_projections
  //! @brief Callable object filtering a product type over a predicate
  //====================================================================================================================
  /**
    @ingroup kumi_filter

    @var filter

    On a record type, `Pred` is applied directly to the underlying elements of the fields.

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
        template<template<typename> typename Pred, concepts::product_type T>
        constexpr auto filter(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Pred`:  Compile-time predicate

    @subgroupheader{Parameters}

      - `t`: Product Type to process

    @subgroupheader{Return value}

      - A Product type containing all values of `t` whose types satisfy `Pred`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/partition.hpp filter_t

    `kumi::result::filter_t` and its trait `kumi::result::filter` give the return type of kumi::filter.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/filter.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/filter.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<template<typename> typename Pred> inline constexpr filter_t<Pred> filter{};

  //====================================================================================================================
  //! @defgroup kumi_filter_not kumi::filter_not
  //! @ingroup kumi_type_projections
  //! @brief Callable object filtering a product type over a predicate
  //====================================================================================================================
  /**
    @ingroup kumi_filter_not

    @var filter_not

    On a record type, `Pred` is applied directly to the underlying elements of the fields.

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
        template<template<typename> typename Pred, concepts::product_type T>
        constexpr auto filter_not(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Pred`:  Compile-time predicate

    @subgroupheader{Parameters}

      - `t`: Product Type to process

    @subgroupheader{Return value}

      - A Product type containing all values of `t` whose types do not satisfy `Pred`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/partition.hpp filter_not_t

    `kumi::result::filter_not_t` and its trait `kumi::result::filter_not` give the return type of kumi::filter_not.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/filter_not.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/filter_not.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<template<typename> typename Pred> inline constexpr filter_not_t<Pred> filter_not{};

  namespace result
  {
    //! [partition_t]
    template<template<typename> typename Pred, kumi::concepts::product_type T>
    using partition_t = decltype(kumi::partition<Pred>(kumi::declval<T>()));

    template<template<typename> typename Pred, kumi::concepts::product_type T> struct partition
    {
      using type = kumi::result::partition_t<Pred, T>;
    };

    //! [partition_t]

    //! [filter_t]
    template<template<typename> typename Pred, kumi::concepts::product_type T>
    using filter_t = decltype(kumi::filter<Pred>(kumi::declval<T>()));

    template<template<typename> typename Pred, kumi::concepts::product_type T> struct filter
    {
      using type = kumi::result::filter_t<Pred, T>;
    };

    //! [filter_t]

    //! [filter_not_t]
    template<template<typename> typename Pred, kumi::concepts::product_type T>
    using filter_not_t = decltype(kumi::filter_not<Pred>(kumi::declval<T>()));

    template<template<typename> typename Pred, kumi::concepts::product_type T> struct filter_not
    {
      using type = kumi::result::filter_not_t<Pred, T>;
    };

    //! [filter_not_t]
  }
}
