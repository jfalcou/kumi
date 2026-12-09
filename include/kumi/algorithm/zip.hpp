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
    template<typename T, std::size_t... I, std::size_t... J>
    KUMI_HIDDEN_ABI constexpr auto zip_(kumi::_::adl_tag_t,
                                        T&& t,
                                        std::index_sequence<I...>,
                                        std::index_sequence<J...> is)
    {
      return kumi::make_tuple(kumi::_::builder(KUMI_FWD(t), std::integral_constant<std::size_t, I>{}, is)...);
    }

    template<typename T, std::size_t N, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto zip_intern_(T&& t, kumi::index_t<N>, std::index_sequence<I...>)
    {
      using U = kumi::common_product_type_t<std::remove_cvref_t<kumi::function::element_or_t<I, T, kumi::unit>>...>;
      return kumi::_::make_as<U>{}(kumi::function::get_or<N>(get<I>(KUMI_FWD(t)), kumi::none)...);
    }

    template<typename T, std::size_t... I, std::size_t... J>
    KUMI_HIDDEN_ABI constexpr auto zip_max_(kumi::_::adl_tag_t,
                                            T&& t,
                                            std::index_sequence<I...>,
                                            std::index_sequence<J...> is)
    {
      return kumi::make_tuple(kumi::_::zip_intern_(KUMI_FWD(t), kumi::index<I>, is)...);
    }
  }

  struct zip_t
  {
    template<kumi::concepts::product_type T0, kumi::concepts::sized_product_type<kumi::size_v<T0>>... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T0&& t0, Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<T0, Ts...>)
    {
      if constexpr (kumi::concepts::sized_product_type<T0, 0>) return kumi::tuple{};
      else
      {
        constexpr auto c = 1 + sizeof...(Ts);
        constexpr auto outer = std::make_index_sequence<c>{};
        constexpr auto inner = kumi::function::indexes_for<T0>{};
        return zip_(kumi::_::adl_tag, kumi::forward_as_tuple(KUMI_FWD(t0), KUMI_FWD(ts)...), inner, outer);
      }
    }
  };

  struct zip_min_t
  {
    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T0&& t0, Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<T0, Ts...>)
    {
      constexpr std::size_t m = kumi::_::min(kumi::size_v<T0>, kumi::size_v<Ts>...);
      if constexpr (m == 0) return kumi::tuple{};
      else
      {
        constexpr std::size_t c = 1 + sizeof...(Ts);
        constexpr auto outer = std::make_index_sequence<c>{};
        constexpr auto inner = std::make_index_sequence<m>{};
        return zip_(kumi::_::adl_tag, kumi::forward_as_tuple(KUMI_FWD(t0), KUMI_FWD(ts)...), inner, outer);
      }
    }
  };

  struct zip_max_t
  {
    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T0&& t0, Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<T0, Ts...>)
    {
      constexpr std::size_t m = kumi::_::max(kumi::size_v<T0>, kumi::size_v<Ts>...);
      if constexpr (m == 0) return kumi::tuple{};
      else
      {
        constexpr std::size_t c = 1 + sizeof...(Ts);
        constexpr auto outer = std::make_index_sequence<c>{};
        constexpr auto inner = std::make_index_sequence<m>{};
        return zip_max_(kumi::_::adl_tag, kumi::forward_as_tuple(KUMI_FWD(t0), KUMI_FWD(ts)...), inner, outer);
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_zip kumi::zip
  //! @ingroup kumi_restructurings
  //! @brief Callable object constructing a tuple where the ith element is the product type of all ith elements of
  //!   `t`,`ts`...
  //====================================================================================================================
  /**
    @ingroup kumi_zip

    @var zip

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note This function does not take part in overload resolution if the product types do not follow the same
    semantic. @see kumi::concepts::follows_same_semantic

    @see zip_min
    @see zip_max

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
        template<concepts::product_type T, concepts::product_type... Ts>
        constexpr auto zip(T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to convert
      - `ts`: Product types to convert

    @subgroupheader{Return value}

      - A kumi::tuple whose ith element is the product type of the ith elements of `t`, `ts`..., built by the
        kumi::builder of their kumi::common_product_type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/zip.hpp zip_t

    Computes the return type of a call to kumi::zip

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/zip.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/zip.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/zip.cpp}

    @tab_end

    @compile_time{zip}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr zip_t zip{};

  //====================================================================================================================
  //! @defgroup kumi_zip_min kumi::zip_min
  //! @ingroup kumi_restructurings
  //! @brief Callable object constructing a tuple where the ith element is the product type of all ith elements of
  //!   `t`,`ts`...
  //====================================================================================================================
  /**
    @ingroup kumi_zip_min

    @var zip_min

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note This function does not take part in overload resolution if the product types do not follow the same
    semantic. @see kumi::concepts::follows_same_semantic

    @note `zip_min` truncates product types based on the smallest size.

    @see zip
    @see zip_max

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
        template<concepts::product_type T, concepts::product_type... Ts>
        constexpr auto zip_min(T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to convert
      - `ts`: Product types to convert

    @subgroupheader{Return value}

      - A kumi::tuple whose ith element is the product type of the ith elements of `t`, `ts`..., built by the
        kumi::builder of their kumi::common_product_type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/zip.hpp zip_min_t

    Computes the return type of a call to kumi::zip_min

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/zip_min.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/zip_min.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/zip_min.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr zip_min_t zip_min{};

  //====================================================================================================================
  //! @defgroup kumi_zip_max kumi::zip_max
  //! @ingroup kumi_restructurings
  //! @brief Callable object constructing a tuple where the ith element is the product type of all ith elements of
  //!   `t`,`ts`...
  //====================================================================================================================
  /**
    @ingroup kumi_zip_max

    @var zip_max

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note This function does not take part in overload resolution if the product types do not follow the same
    semantic. @see kumi::concepts::follows_same_semantic

    @note `zip_max` fills missing elements to reach the biggest product type size.

    @see zip
    @see zip_min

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
        template<concepts::product_type T, concepts::product_type... Ts>
        constexpr auto zip_max(T && t, Ts &&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to convert
      - `ts`: Product types to convert

    @subgroupheader{Return value}

      - A kumi::tuple whose ith element is the product type of the ith elements of `t`, `ts`..., built by the
        kumi::builder of their kumi::common_product_type.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/zip.hpp zip_max_t

    Computes the return type of a call to kumi::zip_max

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/zip_max.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/zip_max.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr zip_max_t zip_max{};

  namespace result
  {
    //! [zip_t]
    //
    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts>
    using zip_t = decltype(kumi::zip(kumi::declval<T0>(), kumi::declval<Ts>()...));

    template<kumi::concepts::product_type T0, kumi::concepts::sized_product_type<kumi::size_v<T0>>... Ts> struct zip
    {
      using type = kumi::result::zip_t<T0, Ts...>;
    };

    //! [zip_t]

    //! [zip_min_t]
    //
    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts>
    using zip_min_t = decltype(kumi::zip_min(kumi::declval<T0>(), kumi::declval<Ts>()...));

    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts> struct zip_min
    {
      using type = kumi::result::zip_min_t<T0, Ts...>;
    };

    //! [zip_min_t]

    //! [zip_max_t]
    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts>
    using zip_max_t = decltype(kumi::zip_max(kumi::declval<T0>(), kumi::declval<Ts>()...));

    template<kumi::concepts::product_type T0, kumi::concepts::product_type... Ts> struct zip_max
    {
      using type = kumi::result::zip_max_t<T0, Ts...>;
    };

    //! [zip_max_t]
  }
}
