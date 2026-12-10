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
    template<typename T, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto to_ref_(T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
      {
        using res_t = kumi::builder_make_t<
          T, kumi::field<decltype(kumi::identifier_of<kumi::element_t<I, T>>()), kumi::stored_member_t<I, T>&&>...>;
        return res_t{kumi::field_value_of(get<I>(KUMI_FWD(t)))...};
      }
      else
      {
        using res_t = kumi::builder_make_t<T, kumi::member_t<I, T>&&...>;
        return res_t{get<I>(KUMI_FWD(t))...};
      }
    }
  }

  struct to_ref_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      return kumi::_::to_ref_(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_to_ref kumi::to_ref
  //! @ingroup kumi_generic_transforms
  //! @brief Callable object creating a kumi::concepts::product_type of references given a reference to a
  //!   kumi::concepts::product_type.
  //====================================================================================================================
  /**
    @ingroup kumi_to_ref

    @var to_ref

    If the input type matches the kumi::concepts::record_type protocol, return a kumi::record, returns a kumi::tuple
    otherwise.

    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<concepts::product_type T>
        constexpr decltype(auto) to_ref(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product Type whose elements are to be referenced.

    @subgroupheader{Return value}

      - A kumi::concepts::product_type with each element being a reference to the corresponding element in the input.

    @groupheader{Examples}

    @godbolt{doc/tuple/api/to_ref.cpp}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr to_ref_t to_ref{};
}
