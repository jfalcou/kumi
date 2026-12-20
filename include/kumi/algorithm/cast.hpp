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
    template<std::size_t, typename T> using always_t = T;

    template<typename Target, typename T, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr decltype(auto) member_cast_(T&& t, std::index_sequence<I...>)
    {
      if constexpr (kumi::concepts::record_type<T>)
        return kumi::_::make_as<T>{}(kumi::field_cast<Target>(get<I>(KUMI_FWD(t)))...);
      else return kumi::_::build_as<T, kumi::_::always_t<I, Target>...>{}(static_cast<Target>(get<I>(KUMI_FWD(t)))...);
    }
  }

  template<typename Target> struct member_cast_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else return kumi::_::member_cast_<Target>(KUMI_FWD(t), kumi::function::indexes_for<T>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_member_cast kumi::member_cast
  //! @ingroup kumi_generators
  //! @brief Callable object converting a product_type<Ts...> to an instance of a product_type<Target...>
  //====================================================================================================================
  /**
    @ingroup kumi_member_cast

    @var member_cast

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
        template<typename Target, concepts::product_type T>
        constexpr auto member_cast(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Template Parameters}
      - `Target`: destination type to associate to each member of the product type `t`

    @subgroupheader{Parameters}
      - `t`: Product Type to convert

    @subgroupheader{Return value}
      - A Product type containing the values of `t` where each member is of type Target

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/cast.hpp member_cast_t

    `kumi::result::member_cast_t` and its trait `kumi::result::member_cast` give the return type of kumi::member_cast.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/member_cast.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/member_cast.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/member_cast.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<typename T> inline constexpr member_cast_t<T> member_cast{};

  namespace result
  {
    //! [member_cast_t]
    template<typename Target, kumi::concepts::product_type T>
    using member_cast_t = decltype(kumi::member_cast<Target>(kumi::declval<T>()));

    template<typename Target, kumi::concepts::product_type T> struct member_cast
    {
      using type = kumi::result::member_cast_t<Target, T>;
    };

    //! [member_cast_t]
  }
}
