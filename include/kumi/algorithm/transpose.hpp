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
    KUMI_HIDDEN_ABI constexpr decltype(auto) transpose_(T&& t, std::index_sequence<I...>, std::index_sequence<J...> is)
    {
      return kumi::_::make_as<T>{}(kumi::_::builder(KUMI_FWD(t), std::integral_constant<std::size_t, I>{}, is)...);
    }
  }

  struct transpose_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      static_assert(kumi::_::supports_transpose<T>, "[KUMI] - Cannot transpose given product type");
      if constexpr (kumi::concepts::record_type<T>) return (*this)(kumi::values_of(KUMI_FWD(t)));
      else if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else
      {
        constexpr std::size_t c = kumi::size_v<T>;
        constexpr std::size_t s = kumi::size_v<kumi::element_t<0, T>>;
        using outer = std::make_index_sequence<c>;
        using inner = std::make_index_sequence<s>;
        return kumi::_::transpose_(KUMI_FWD(t), inner{}, outer{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_transpose kumi::transpose
  //! @ingroup kumi_restructurings
  //! @brief Callable object transposing a product type of product types, the element `j` of its product type `i`
  //!   becoming the element `i` of the product type `j` of the result.
  //====================================================================================================================
  /**
    @ingroup kumi_transpose

    @var transpose

    @note This function will issue a compile time error if each element of the input product type is not
          itself a product type or if their sizes are not equal.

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
        template<concepts::product_type T>
        constexpr auto transpose(T && t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to transpose

    @subgroupheader{Return value}

      - A product type of product types, whose kind follows the [power type](@ref kumi_power_type) rule.
        With `C` the kumi::common_product_type of the elements of `t`, each inner product type is built by the
        [builder](@ref kumi::builder) of `C`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/transpose.hpp transpose_t

    `kumi::result::transpose_t` and its trait `kumi::result::transpose` give the return type of kumi::transpose.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/transpose.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/transpose.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/transpose.cpp}

    @tab_end

    @compile_time{transpose}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr transpose_t transpose{};

  namespace result
  {
    //! [transpose_t]
    template<kumi::concepts::product_type T> using transpose_t = decltype(kumi::transpose(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct transpose
    {
      using type = kumi::result::transpose_t<T>;
    };

    //! [transpose_t]
  }
}
