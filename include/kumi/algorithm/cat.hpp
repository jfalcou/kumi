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
    template<typename T, typename Seq, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto cat_(T&& t, Seq inner, std::index_sequence<I...>)
    {
      using outer = kumi::function::cat_index_sequence<
        kumi::function::fill_index_sequence<I, kumi::size_v<kumi::element_t<I, T>>>...>;
      return kumi::_::builder(KUMI_FWD(t), inner, outer{});
    }
  }

  struct cat_t
  {
    template<kumi::concepts::product_type... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(kumi::concepts::follows_same_semantic<Ts...>)
    {
      if constexpr (sizeof...(Ts) == 0) return kumi::tuple{};
      else
      {
        using inner = kumi::function::cat_index_sequence<kumi::function::indexes_for<Ts>...>;
        using outer = std::make_index_sequence<sizeof...(Ts)>;
        return kumi::_::cat_(kumi::forward_as_tuple(KUMI_FWD(ts)...), inner{}, outer{});
      }
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_cat kumi::cat
  //! @ingroup kumi_restructurings
  //! @brief Callable object concatenating multiple product types into a single one
  //====================================================================================================================
  /**
    @ingroup kumi_cat

    @var cat

    @note This function does not take part in overload resolution if the input product types do not follow the same
          semantic. @see concepts::follows_same_semantic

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
        template<concepts::product_type... Ts>
        constexpr decltype(auto) cat(Ts&&... ts);
      }
    @endcode

    @subgroupheader{Parameters}
      - `ts`: Product types to concatenate

    @subgroupheader{Return value}
      - A product type made of the elements of all inputs, in order, built by the
        [builder](@ref kumi::builder) of their kumi::common_product_type.
      - Record types with a common label cannot be concatenated, since a record has each label once.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/cat.hpp cat_t

    The alias and the trait of `kumi::result` give the return type of kumi::cat.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/cat.cpp,snippet}

    @tab{Record}
    @godbolt{doc/record/algo/cat.cpp,snippet}

    @tab{Array}
    @godbolt{doc/array/algo/cat.cpp,snippet}

    @tab_end

    @compile_time{cat}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr cat_t cat{};

  namespace result
  {
    //! [cat_t]
    template<concepts::product_type... Ts> using cat_t = decltype(kumi::cat(kumi::declval<Ts>()...));

    template<kumi::concepts::product_type... Ts> struct cat
    {
      using type = kumi::result::cat_t<Ts...>;
    };

    //! [cat_t]
  }
}
