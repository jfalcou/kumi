//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi::function
{
  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class numeric_add
    @brief Addition monoid whose identity element is `0`.
  **/
  //====================================================================================================================
  struct numeric_add
  {
    /// Identity/neutral element of the monoid
    static constexpr auto identity{0};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const noexcept(noexcept(KUMI_FWD(a) + KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) + KUMI_FWD(b); }
    {
      return KUMI_FWD(a) + KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class numeric_prod
    @brief Multiplication monoid whose identity element is `1`.
  **/
  //====================================================================================================================
  struct numeric_prod
  {
    /// Identity/neutral element of the monoid
    static constexpr auto identity{1};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const noexcept(noexcept(KUMI_FWD(a) * KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) * KUMI_FWD(b); }
    {
      return KUMI_FWD(a) * KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class boolean_and
    @brief Bitwise AND monoid whose identity element is a value with all bits set.
  **/
  //====================================================================================================================
  struct boolean_and
  {
    /// Identity/neutral element of the monoid
    static constexpr auto identity{~0};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const noexcept(noexcept(KUMI_FWD(a) & KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) & KUMI_FWD(b); }
    {
      return KUMI_FWD(a) & KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class boolean_or
    @brief Bitwise OR monoid whose identity element is `false`.
  **/
  //====================================================================================================================
  struct boolean_or
  {
    /// Identity/neutral element of the monoid
    static constexpr bool identity{false};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const noexcept(noexcept(KUMI_FWD(a) | KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) | KUMI_FWD(b); }
    {
      return KUMI_FWD(a) | KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class boolean_xor
    @brief Bitwise XOR monoid whose identity element is `false`.
  **/
  //====================================================================================================================
  struct boolean_xor
  {
    /// Identity/neutral element of the monoid
    static constexpr bool identity{false};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const noexcept(noexcept(KUMI_FWD(a) ^ KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) ^ KUMI_FWD(b); }
    {
      return KUMI_FWD(a) ^ KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class logical_and_t
    @brief `logical and` monoid whose identity element is `true`.
  **/
  //====================================================================================================================
  struct logical_and_t
  {
    /// Identity/neutral element of the monoid
    static constexpr bool identity{true};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const
      noexcept(noexcept(KUMI_FWD(a) && KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) && KUMI_FWD(b); }
    {
      return KUMI_FWD(a) && KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  /**
    @ingroup kumi_functional
    @class logical_or_t
    @brief `logical or` monoid whose identity element is `false`.
  **/
  //====================================================================================================================
  struct logical_or_t
  {
    /// Identity/neutral element of the monoid
    static constexpr bool identity{false};

    template<typename T1, typename T2>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T1&& a, T2&& b) const
      noexcept(noexcept(KUMI_FWD(a) || KUMI_FWD(b)))
    requires requires { KUMI_FWD(a) || KUMI_FWD(b); }
    {
      return KUMI_FWD(a) || KUMI_FWD(b);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_function_plus kumi::function::plus
  //! @ingroup kumi_functional
  //! @brief Callable object of the kumi::function::numeric_add monoid.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_plus

    `kumi::function::plus` adds its two arguments with `+`, and its identity is `0`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp plus
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::numeric_add plus{};

  //====================================================================================================================
  //! @defgroup kumi_function_multiplies kumi::function::multiplies
  //! @ingroup kumi_functional
  //! @brief Callable object of the kumi::function::numeric_prod monoid.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_multiplies

    `kumi::function::multiplies` multiplies its two arguments with `*`, and its identity is `1`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp multiplies
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::numeric_prod multiplies{};

  //====================================================================================================================
  //! @defgroup kumi_function_bit_and kumi::function::bit_and
  //! @ingroup kumi_functional
  //! @brief Callable object of the bitwise AND monoid kumi::function::boolean_and.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_bit_and

    `kumi::function::bit_and` applies `&` to its two arguments, and has the identity of kumi::function::boolean_and.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp bit_and
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::boolean_and bit_and{};

  //====================================================================================================================
  //! @defgroup kumi_function_bit_or kumi::function::bit_or
  //! @ingroup kumi_functional
  //! @brief Callable object of the bitwise OR monoid kumi::function::boolean_or.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_bit_or

    `kumi::function::bit_or` applies `|` to its two arguments, and its identity is `false`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp bit_or
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::boolean_or bit_or{};

  //====================================================================================================================
  //! @defgroup kumi_function_bit_xor kumi::function::bit_xor
  //! @ingroup kumi_functional
  //! @brief Callable object of the bitwise XOR monoid kumi::function::boolean_xor.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_bit_xor

    `kumi::function::bit_xor` applies `^` to its two arguments, and its identity is `false`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp bit_xor
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::boolean_xor bit_xor{};

  //====================================================================================================================
  //! @defgroup kumi_function_logical_and kumi::function::logical_and
  //! @ingroup kumi_functional
  //! @brief Callable object of the kumi::function::logical_and_t monoid.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_logical_and

    `kumi::function::logical_and` applies `&&` to its two arguments, and its identity is `true`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp logical_and
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::logical_and_t logical_and{};

  //====================================================================================================================
  //! @defgroup kumi_function_logical_or kumi::function::logical_or
  //! @ingroup kumi_functional
  //! @brief Callable object of the kumi::function::logical_or_t monoid.
  //====================================================================================================================
  //==================================================================================================================//
  /**
    @ingroup kumi_function_logical_or

    `kumi::function::logical_or` applies `||` to its two arguments, and its identity is `false`.
    It models kumi::concepts::monoid, the kind of callable the reductions and the scans take.

    @groupheader{Example}
    @snippet{trimleft} doc/functional/monoid.cpp logical_or
  **/
  //==================================================================================================================//
  inline constexpr kumi::function::logical_or_t logical_or{};
}
