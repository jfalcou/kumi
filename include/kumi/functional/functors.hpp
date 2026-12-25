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
  namespace function
  {
    //==================================================================================================================//
    /**
      @ingroup kumi_functional
      @class identity_t
      @brief Callable object returning its argument unchanged.
    **/
    //==================================================================================================================//
    struct identity_t
    {
      template<typename T> KUMI_ABI constexpr T&& operator()(T&& t) const noexcept { return KUMI_FWD(t); }
    };

    KUMI_VARIABLE_ABI constexpr identity_t identity;

    //==================================================================================================================//
    /**
      @ingroup kumi_functional
      @class max_t
      @brief Callable object returning the greatest of its two arguments.
    **/
    //==================================================================================================================//
    struct max_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr decltype(auto) operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) > KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) > KUMI_FWD(u); }
      {
        return KUMI_FWD(t) > KUMI_FWD(u) ? KUMI_FWD(t) : KUMI_FWD(u);
      }
    };

    KUMI_VARIABLE_ABI constexpr max_t max;

    //==================================================================================================================//
    /**
      @ingroup kumi_functional
      @class min_t
      @brief Callable object returning the least of its two arguments.
    **/
    //==================================================================================================================//
    struct min_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr decltype(auto) operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) < KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) < KUMI_FWD(u); }
      {
        return KUMI_FWD(t) < KUMI_FWD(u) ? KUMI_FWD(t) : KUMI_FWD(u);
      }
    };

    KUMI_VARIABLE_ABI constexpr min_t min;

    //==================================================================================================================//
    /**
      @ingroup kumi_functional
      @class adressof_t
      @brief Callable object returning the address of its argument.
    **/
    //==================================================================================================================//
    struct adressof_t
    {
      template<typename T>
      requires(std::is_object_v<T>)
      KUMI_ABI constexpr T* operator()(T& t) const noexcept(noexcept(&t))
      {
        // This is invalid for overloaded operator&
        return &t;
      }

      template<typename T> constexpr T const* operator()(T const&&) = delete;
    };

    KUMI_VARIABLE_ABI constexpr adressof_t adressof;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class minus_t
      @brief Callable object matching the `-` operator.
    **/
    //====================================================================================================================
    struct minus_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr auto operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) - KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) - KUMI_FWD(u); }
      {
        return KUMI_FWD(t) - KUMI_FWD(u);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_minus kumi::function::minus
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `-` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_minus

      `kumi::function::minus(t, u)` returns the value of `t - u`.
      The call is valid only when the expression `t - u` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp minus
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr minus_t minus;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class divides_t
      @brief Callable object matching the `/` operator.
    **/
    //====================================================================================================================
    struct divides_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr auto operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) / KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) / KUMI_FWD(u); }
      {
        return KUMI_FWD(t) / KUMI_FWD(u);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_divides kumi::function::divides
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `/` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_divides

      `kumi::function::divides(t, u)` returns the value of `t / u`.
      The call is valid only when the expression `t / u` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp divides
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr divides_t divides;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class modulus_t
      @brief Callable object matching the `%` operator.
    **/
    //====================================================================================================================
    struct modulus_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr auto operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) % KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) % KUMI_FWD(u); }
      {
        return KUMI_FWD(t) % KUMI_FWD(u);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_modulus kumi::function::modulus
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `%` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_modulus

      `kumi::function::modulus(t, u)` returns the value of `t % u`.
      The call is valid only when the expression `t % u` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp modulus
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr modulus_t modulus;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class shift_left_t
      @brief Callable object matching the `<<` operator.
    **/
    //====================================================================================================================
    struct shift_left_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr auto operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) << KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) << KUMI_FWD(u); }
      {
        return KUMI_FWD(t) << KUMI_FWD(u);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_shift_left kumi::function::shift_left
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `<<` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_shift_left

      `kumi::function::shift_left(t, u)` returns the value of `t << u`.
      The call is valid only when the expression `t << u` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp shift_left
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr shift_left_t shift_left;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class shift_right_t
      @brief Callable object matching the `>>` operator.
    **/
    //====================================================================================================================
    struct shift_right_t
    {
      template<typename T, typename U>
      KUMI_ABI constexpr auto operator()(T&& t, U&& u) const noexcept(noexcept(KUMI_FWD(t) >> KUMI_FWD(u)))
      requires requires { KUMI_FWD(t) >> KUMI_FWD(u); }
      {
        return KUMI_FWD(t) >> KUMI_FWD(u);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_shift_right kumi::function::shift_right
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `>>` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_shift_right

      `kumi::function::shift_right(t, u)` returns the value of `t >> u`.
      The call is valid only when the expression `t >> u` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp shift_right
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr shift_right_t shift_right;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class negate_t
      @brief Callable object matching the unary `-` operator.
    **/
    //====================================================================================================================
    struct negate_t
    {
      template<typename T>
      KUMI_ABI constexpr auto operator()(T&& t) const noexcept(noexcept(-KUMI_FWD(t)))
      requires requires { -KUMI_FWD(t); }
      {
        return -KUMI_FWD(t);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_negate kumi::function::negate
    //! @ingroup kumi_functional
    //! @brief Callable object matching the unary `-` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_negate

      `kumi::function::negate(t)` returns the value of `-t`.
      The call is valid only when the expression `-t` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp negate
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr negate_t negate;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class unary_plus_t
      @brief Callable object matching the unary `+` operator.
    **/
    //====================================================================================================================
    struct unary_plus_t
    {
      template<typename T>
      KUMI_ABI constexpr auto operator()(T&& t) const noexcept(noexcept(+KUMI_FWD(t)))
      requires requires { +KUMI_FWD(t); }
      {
        return +KUMI_FWD(t);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_unary_plus kumi::function::unary_plus
    //! @ingroup kumi_functional
    //! @brief Callable object matching the unary `+` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_unary_plus

      `kumi::function::unary_plus(t)` returns the value of `+t`.
      The call is valid only when the expression `+t` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp unary_plus
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr unary_plus_t unary_plus;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class logical_not_t
      @brief Callable object matching the `!` operator.
    **/
    //====================================================================================================================
    struct logical_not_t
    {
      template<typename T>
      KUMI_ABI constexpr auto operator()(T&& t) const noexcept(noexcept(!KUMI_FWD(t)))
      requires requires { !KUMI_FWD(t); }
      {
        return !KUMI_FWD(t);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_logical_not kumi::function::logical_not
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `!` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_logical_not

      `kumi::function::logical_not(t)` returns the value of `!t`.
      The call is valid only when the expression `!t` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp logical_not
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr logical_not_t logical_not;

    //====================================================================================================================
    /**
      @ingroup kumi_functional
      @class bit_not_t
      @brief Callable object matching the `~` operator.
    **/
    //====================================================================================================================
    struct bit_not_t
    {
      template<typename T>
      KUMI_ABI constexpr auto operator()(T&& t) const noexcept(noexcept(~KUMI_FWD(t)))
      requires requires { ~KUMI_FWD(t); }
      {
        return ~KUMI_FWD(t);
      }
    };

    //====================================================================================================================
    //! @defgroup kumi_function_bit_not kumi::function::bit_not
    //! @ingroup kumi_functional
    //! @brief Callable object matching the `~` operator.
    //====================================================================================================================
    //==================================================================================================================//
    /**
      @ingroup kumi_function_bit_not

      `kumi::function::bit_not(t)` returns the value of `~t`.
      The call is valid only when the expression `~t` is valid, and is `noexcept` when that expression is.

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Example}
      @snippet{trimleft} doc/functional/functors.cpp bit_not
    **/
    //==================================================================================================================//
    KUMI_VARIABLE_ABI constexpr bit_not_t bit_not;
  }

  namespace _
  {
    template<typename T, typename>
    extern T common_product_type; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename T, std::size_t... I>
    extern kumi::common_product_type_t<std::remove_cvref_t<kumi::element_t<I, T>>...>
      common_product_type<T, std::index_sequence<I...>>; // NOSONAR - S5421: Extern template partial specialization
                                                         // cannot be const

    template<typename T> using common_product_type_t = decltype(common_product_type<T, kumi::function::indexes_for<T>>);

    struct builder_t
    {
      template<kumi::concepts::product_type T, std::size_t... I>
      KUMI_HIDDEN_ABI constexpr auto operator()(T&& t, std::index_sequence<I...>) const
      {
        return kumi::_::build_as<T, kumi::element_t<I, T>...>{}(get<I>(KUMI_FWD(t))...);
      }

      template<typename T, std::size_t N, std::size_t... I>
      KUMI_HIDDEN_ABI constexpr auto operator()(T&& t,
                                                std::integral_constant<std::size_t, N>,
                                                std::index_sequence<I...>) const
      {
        using U = kumi::_::common_product_type_t<T>;
        return kumi::_::build_as<U, kumi::element_t<N, kumi::element_t<I, T>>...>{}(get<N>(get<I>(KUMI_FWD(t)))...);
      }

      template<typename T, std::size_t... E, std::size_t... I>
      KUMI_HIDDEN_ABI constexpr auto operator()(T&& t, std::index_sequence<E...>, std::index_sequence<I...>) const
      {
        using U = kumi::_::common_product_type_t<T>;
        return kumi::_::build_as<U, kumi::element_t<E, kumi::element_t<I, T>>...>{}(get<E>(get<I>(KUMI_FWD(t)))...);
      }
    };

    KUMI_VARIABLE_ABI constexpr builder_t builder{};
  }
}
