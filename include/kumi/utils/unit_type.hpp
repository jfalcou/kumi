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
  //====================================================================================================================
  /**
    @ingroup kumi_utility
    @class unit
    @brief A type representing the product of no type, also called the unit type

    kumi::unit provides a way to define the unit type in a constexpr friendly manner.
    @see @ref kumi_unit
  **/
  //====================================================================================================================
  struct unit
  {
    KUMI_ABI friend constexpr auto operator<=>(unit, unit) noexcept = default;

    template<typename T>
    [[nodiscard]] KUMI_ABI constexpr operator T() const noexcept
    requires(kumi::concepts::unit_type<T>)
    {
      return {};
    }

    template<typename T>
    [[nodiscard]] KUMI_ABI constexpr operator T() noexcept
    requires(kumi::concepts::unit_type<T>)
    {
      return {};
    }

    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, unit) noexcept
    {
      return os << '\'' << "none" << '\'';
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_none kumi::none
  //! @ingroup kumi_utility
  //! @brief Constant of type kumi::unit.
  //====================================================================================================================
  /**
    @ingroup kumi_none

    `kumi::none` is the single value of kumi::unit, the @ref kumi_unit "unit type" of **KUMI**. It prints as
    ``'none'``, and kumi::zip_max puts it in the place of each element that a shorter input lacks.

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Example}

    @godbolt{doc/infra/none.cpp}
  **/
  //====================================================================================================================
  inline constexpr kumi::unit none{};
}
