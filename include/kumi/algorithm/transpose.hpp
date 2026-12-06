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
    KUMI_HIDDEN_ABI constexpr decltype(auto) transpose_(kumi::_::adl_tag_t,
                                                        T&& t,
                                                        std::index_sequence<I...>,
                                                        std::index_sequence<J...> is)
    {
      return kumi::_::outer_builder_t<T>::make(
        kumi::_::builder(KUMI_FWD(t), std::integral_constant<std::size_t, I>{}, is)...);
    }
  }

  struct transpose_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      static_assert(kumi::_::supports_transpose<T>, "[KUMI] - Cannot transpose given product type");
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::outer_builder_t<T>::make();
      else if constexpr (kumi::concepts::record_type<T>) return (*this)(kumi::values_of(KUMI_FWD(t)));
      else
      {
        constexpr std::size_t c = kumi::size_v<T>;
        constexpr std::size_t s = kumi::size_v<kumi::element_t<0, T>>;
        using outer = std::make_index_sequence<c>;
        using inner = std::make_index_sequence<s>;
        return transpose_(kumi::_::adl_tag, KUMI_FWD(t), inner{}, outer{});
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

      - `t`: Product Type to transpose

    @subgroupheader{Return value}

      - A product type containing the transposed elements of `t`. It is a kumi::array when `t` is a kumi::array or
        models kumi::concepts::power_type and the rows of the result share one type, and a kumi::tuple otherwise.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/transpose.hpp transpose_t

    Computes the return type of a call to kumi::transpose

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/transpose.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/transpose.cpp}

    @tab_end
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
