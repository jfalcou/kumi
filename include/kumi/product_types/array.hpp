//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <kumi/product_types/shared.hpp>

namespace kumi
{
  //====================================================================================================================
  /**
    @class array
    @headerfile array.hpp <kumi/array.hpp>
    @ingroup kumi_array_related
    @brief Fixed-size collection of values of one type.

    kumi::array differs from std::array in these ways:
    - its elements can be references.
    - its elements are indexed at compile time only, and it has no iterators and no member such as `data()` or `at()`.
    - `kumi::array{}` deduces to `kumi::array<>`, which is `kumi::array<void, 0>`. This empty power type, concatenated
      with a power type, gives that power type.

    An algorithm whose result has elements of different types returns a kumi::tuple, by the
    [power type](@ref kumi_power_type) rule. No implicit conversion exists between kumi::array and kumi::tuple:
    kumi::to_tuple and kumi::to_array convert them.

    @note `kumi::array<T, 0>` is an empty array of element type `T`, distinct from `kumi::array<>`.

    kumi::array is an aggregate. It supports the tuple protocol and structured bindings.

    @tparam T Type stored inside kumi::array.
    @tparam N Size of the sequence

    ## Example:
    @godbolt{doc/array/api/introduction.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T, std::size_t N> struct array
  {
    using binder_t = kumi::_::make_binder_t<std::make_index_sequence<N>, T>;

    /// Element type, without reference and cv-qualifiers
    using value_type = std::remove_cvref_t<T>;

    binder_t impl;

    //==================================================================================================================
    /**
      @brief Extracts the Ith element from a kumi::array

      @note Does not participate in overload resolution if `I` is not in [0, N).
      @param  i Compile-time index of the element to access
      @return A reference to the selected element of current array.

      ## Example:
      @godbolt{doc/array/api/subscript.cpp,snippet}
    **/
    //==================================================================================================================
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[]([[maybe_unused]] kumi::index_t<I> i) & noexcept
    requires(I < N)
    {
      return impl.template get<I>();
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) && noexcept
    requires(I < N)
    {
      return static_cast<binder_t&&>(impl).template get<I>();
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) const&& noexcept
    requires(I < N)
    {
      return static_cast<binder_t const&&>(impl).template get<I>();
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) const& noexcept
    requires(I < N)
    {
      return impl.template get<I>();
    }

    //==================================================================================================================
    /**
      @name Properties
      @{
    **/
    //==================================================================================================================
    static constexpr bool is_homogeneous = true;

    /// Returns the number of elements, `N`
    static constexpr auto size() noexcept { return N; }

    /// Returns `false`, since `N` is at least 1. It returns `true` on `kumi::array<T, 0>` and `kumi::array<>`.
    static constexpr auto empty() noexcept { return false; }

    //==================================================================================================================
    //! @}
    //==================================================================================================================

    //==================================================================================================================
    /**
      @name Conversions
      @{
    **/
    //==================================================================================================================

    //==================================================================================================================
    /**
      @brief  Converts a kumi::array<T, N> to a kumi::array<U, N>, explicitly when the conversion of `T` to `U` is
              explicit.
      @tparam U Type of the elements of the destination array

      @note This function does not participate in overload resolution unless `U` differs from `T` and can be
            constructed from a `T const&`.

      @note EDG current implementation of explicit(bool) is broken so all conversions are implicit

      Zip-like code, such as an iterator over a structure of arrays, uses the conversion from a `kumi::array<T, N>&` to
      a `kumi::array<T&, N>`.

      ## Example :
      @godbolt{doc/array/api/cast.cpp,snippet}
    **/
    //==================================================================================================================
    template<typename U>
    KUMI_ABI
#if !defined(KUMI_FRONTEND_EDG)
      explicit(!std::convertible_to<T const&, U>)
#endif
        constexpr operator array<U, N>() const noexcept(std::is_nothrow_constructible_v<U, T const&>)
    requires(!std::same_as<T, U>) && (std::is_constructible_v<U, T const&>)
    {
      return kumi::_::static_cast_<array<U, N>>(*this, std::make_index_sequence<N>{});
    }

    /// @overload
    template<typename U>
    KUMI_ABI
#if !defined(KUMI_FRONTEND_EDG)
      explicit(!std::convertible_to<T&, U>)
#endif
        constexpr operator array<U, N>() noexcept(std::is_nothrow_constructible_v<U, T&>)
    requires(!std::same_as<T, U>) && (std::is_constructible_v<U, T&>)
    {
      return kumi::_::static_cast_<array<U, N>>(*this, std::make_index_sequence<N>{});
    }

    //==================================================================================================================
    //! @}
    //==================================================================================================================

    //==================================================================================================================
    /**
      @brief Replaces the contents of the array with the contents of another array.
      @param other kumi::array to copy or move from
      @return `*this`

      @note This function does not participate in overload resolution if the members from the source array cannot
            be converted to the members of the current array.
    **/
    //==================================================================================================================
    template<typename U>
    KUMI_ABI constexpr array& operator=(array<U, N> const& other) noexcept(std::is_nothrow_assignable_v<T&, U const&>)
    requires(std::is_assignable_v<T&, U const&>)
    {
      kumi::_::assign(*this, other, std::make_index_sequence<N>{});
      return *this;
    }

    /// @overload
    template<typename U>
    KUMI_ABI constexpr array& operator=(array<U, N>&& other) noexcept(std::is_nothrow_assignable_v<T&, U&&>)
    requires(std::is_assignable_v<T&, U&&>)
    {
      kumi::_::assign(*this, KUMI_MOVE(other), std::make_index_sequence<N>{});
      return *this;
    }
  };

  //====================================================================================================================
  /**
    @related kumi::array
    @brief Swaps the elements of two kumi::array objects.

    The `using std::swap; swap(a, b)` idiom finds this function by argument-dependent lookup.

    @note Does not participate in overload resolution if an element is not swappable.
  **/
  //====================================================================================================================
  template<typename T, std::size_t N>
  KUMI_ABI constexpr void swap(array<T, N>& a, array<T, N>& b) // NOSONAR - S5018: an element may throw on swap
    noexcept(std::is_nothrow_swappable_v<T>)
  requires(N > 0 && std::is_swappable_v<T>)
  {
    kumi::_::swap(a, b, std::make_index_sequence<N>{});
  }

  //====================================================================================================================
  /**
    @name Comparison operators
    @related kumi::array
    @{
  **/
  //====================================================================================================================

  /// @brief Compares an array with another for equality
  /// @return `(get<0>(self) == get<0>(other)) && ...`, a `bool` when each comparison gives a `bool`
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator==(array<T, N> const& self, array<U, N> const& other) noexcept
  requires(N == 0) || (kumi::is_comparable_v<T, U>)
  {
    if constexpr (N == 0) return true;
    else return kumi::_::compare(self, other, std::make_index_sequence<N>{});
  }

  /// @brief Compares an array with another for inequality
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator!=(array<T, N> const& self, array<U, N> const& other) noexcept
  requires(N == 0) || (kumi::is_comparable_v<T, U>)
  {
    return !(self == other);
  }

  /// @brief Compares arrays for the lexicographical less-than relation
  /// @note This function does not participate in overload resolution unless `N` is 0 or
  /// `kumi::is_ordered_v<T, U>` is true.
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator<(array<T, N> const& lhs, array<U, N> const& rhs) noexcept
  requires(N == 0) || (kumi::is_ordered_v<T, U>)
  {
    if constexpr (N == 0) return false;
    else return kumi::_::lexicographic_compare(lhs, rhs, std::make_index_sequence<N>{});
  }

  /// @brief Compares arrays for the lexicographical less-than-or-equal relation
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator<=(array<T, N> const& lhs, array<U, N> const& rhs) noexcept
  requires requires { rhs < lhs; }
  {
    return !(rhs < lhs);
  }

  /// @brief Compares arrays for the lexicographical greater-than relation
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator>(array<T, N> const& lhs, array<U, N> const& rhs) noexcept
  requires requires { rhs < lhs; }
  {
    return rhs < lhs;
  }

  /// @brief Compares arrays for the lexicographical greater-than-or-equal relation
  template<typename T, typename U, std::size_t N>
  KUMI_ABI constexpr auto operator>=(array<T, N> const& lhs, array<U, N> const& rhs) noexcept
  requires requires { lhs < rhs; }
  {
    return !(lhs < rhs);
  }

  //====================================================================================================================
  //! @}
  //====================================================================================================================

  //====================================================================================================================
  /**
    @related kumi::array
    @brief Inserts a kumi::array in an output stream

    The elements are written with `operator<<`, separated by commas and enclosed in brackets:
    `kumi::array{1, 2, 3}` prints `[ 1, 2, 3 ]`.
  **/
  //====================================================================================================================
  template<typename CharT, typename Traits, typename T, std::size_t N>
  requires(N > 0)
  std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, array<T, N> const& a) noexcept
  {
    return kumi::_::print(os, a, '[', ',', ']', std::make_index_sequence<N - 1>{});
  }

  //====================================================================================================================
  // Empty power type: array<T, 0>
  // The canonical empty power type array<> is array<void, 0> which is isomorph to the unit type.
  //====================================================================================================================
  template<typename T> struct array<T, 0>
  {
    using value_type = std::remove_cvref_t<T>;

    static constexpr bool is_homogeneous = true;

    static constexpr auto size() noexcept { return 0; }

    static constexpr auto empty() noexcept { return true; }

    KUMI_ABI friend constexpr void swap(array<T, 0>&, array<T, 0>&) noexcept {}

    template<typename U>
    [[nodiscard]] KUMI_ABI constexpr explicit(false) operator U() const noexcept
    requires(kumi::concepts::unit_type<U>)
    {
      return {};
    }

    template<typename U>
    [[nodiscard]] KUMI_ABI constexpr explicit(false) operator U() noexcept
    requires(kumi::concepts::unit_type<U>)
    {
      return {};
    }

    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, array<T, 0>) noexcept
    {
      return os << "[]";
    }
  };

  //====================================================================================================================
  /**
    @name Array deduction guides
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @related kumi::array
    @brief kumi::array deduction guide

    `std::unwrap_ref_decay_t` gives the same type for every argument, and that type is the element type.

    @tparam T   First argument type
    @tparam Ts  Other argument types
  **/
  //====================================================================================================================
  template<typename T, typename... Ts>
  requires(kumi::_::all_the_same<std::unwrap_ref_decay_t<T>, std::unwrap_ref_decay_t<Ts>...>)
  array(T&&, Ts&&...) -> array<std::unwrap_ref_decay_t<T>, sizeof...(Ts) + 1>;

  /// @brief Deduction guide for the empty power type: `kumi::array{}` -> `kumi::array<>` (== array<void, 0>)
  array() -> array<void, 0>;

  //====================================================================================================================
  //! @}
  //====================================================================================================================

  struct forward_as_array_t
  {
    [[nodiscard]] KUMI_ABI constexpr auto operator()() const -> kumi::array<> { return {}; }

    template<typename T, typename... Ts>
    requires(kumi::_::all_the_same<T, Ts...>)
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Ts&&... ts) const -> kumi::array<T&&, sizeof...(Ts) + 1>
    {
      return {KUMI_FWD(t), KUMI_FWD(ts)...};
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_forward_as_array kumi::forward_as_array
  //! @ingroup kumi_array_related
  //! @brief Creates a kumi::array of forwarding references to its arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_forward_as_array

    @var forward_as_array

    Constructs an array of references to the arguments in ts suitable for forwarding as an
    argument to a function. The tuple has rvalue reference data members when rvalues are used as
    arguments, and otherwise has lvalue reference data members.

    @note If the arguments are temporaries, `forward_as_array` does not extend their lifetime;
          they have to be used before the end of the full expression.

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename... Ts>
        constexpr auto forward_as_array(Ts&&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Zero or more arguments to construct the array from.

    @subgroupheader{Return value}

      - A kumi::array constructed as `kumi::array<Implementation defined, sizeof...(Ts)>(std::forward<Ts>(ts)...)`

    @groupheader{Example}

    @godbolt{doc/array/api/forward_as_array.cpp,snippet}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr forward_as_array_t forward_as_array{};

  struct make_array_t
  {
    [[nodiscard]] KUMI_ABI constexpr auto operator()() const -> kumi::array<> { return {}; }

    template<typename T, typename... Ts>
    requires(kumi::_::all_the_same<std::unwrap_ref_decay_t<T>, std::unwrap_ref_decay_t<Ts>...>)
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Ts&&... ts) const
      -> kumi::array<std::unwrap_ref_decay_t<T>, sizeof...(Ts) + 1>
    {
      return {KUMI_FWD(t), KUMI_FWD(ts)...};
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_make_array kumi::make_array
  //! @ingroup kumi_array_related
  //! @brief Creates a array object, deducing the target type from the types of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_make_array

    @var make_array

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename... Ts>
        constexpr auto make_array(Ts&&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Zero or more arguments to construct the array from.

    @subgroupheader{Return value}

      - A kumi::array constructed from the arguments or their inner references when an argument
            is an instance of `std::reference_wrapper`.

    @groupheader{Example}

    @godbolt{doc/array/api/make_array.cpp,snippet}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr make_array_t make_array{};

  namespace _
  {
    template<typename Type, typename T, std::size_t N, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto from_array_(kumi::array<T, N> const& a, std::index_sequence<I...>)
    {
      return Type{get<I>(a)...};
    }

    template<typename T, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto to_array_(T&& t, std::index_sequence<I...>)
    {
      return kumi::array{get<I>(KUMI_FWD(t))...};
    }

    template<typename S, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto container_to_array_(S&& s, std::index_sequence<I...>)
    {
      return kumi::array{KUMI_FWD(s)[I]...};
    }
  }

  template<typename Type> struct from_array_t
  {
    template<typename T, std::size_t N>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(kumi::array<T, N> const& a) const
    requires(!kumi::concepts::product_type<Type>) //&& kumi::_::implicit_constructible<Type, Ts...>)
    {
      return kumi::_::from_array_<Type>(a, std::make_index_sequence<N>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_from_array kumi::from_array
  //! @ingroup kumi_array_related
  //! @brief Converts a kumi::array to an instance of an arbitrary type
  //====================================================================================================================
  /**
    @ingroup kumi_from_array

    @var from_array

    Constructs an instance of `Type` by passing elements of `t` to the appropriate constructor.

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Type, concepts::product_type T>
        constexpr auto from_array(T&& t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `Type` : Type to generate
      - `t`: kumi::array to convert.

    @subgroupheader{Return value}

      -  An instance of `Type` constructed from each element of `t` in order.

    @groupheader{Example}

    @godbolt{doc/array/api/from_array.cpp,snippet}
   **/
  //====================================================================================================================
  template<typename Type> KUMI_VARIABLE_ABI constexpr from_array_t<Type> from_array{};

  struct to_array_t
  {
    template<kumi::concepts::homogeneous_product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::array{};
      else return kumi::_::to_array_(KUMI_FWD(t), std::make_index_sequence<kumi::size_v<T>>{});
    }

    /// @overload
    template<kumi::concepts::static_container S>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(S&& s) const
    requires(!kumi::concepts::product_type<S>)
    {
      constexpr std::size_t N = kumi::container_size_v<S>;
      if constexpr (N == 0) return kumi::array{};
      else return kumi::_::container_to_array_(KUMI_FWD(s), std::make_index_sequence<N>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_to_array kumi::to_array
  //! @ingroup kumi_array_related
  //! @brief Converts a kumi::concepts::product_type to an instance of kumi::array
  //====================================================================================================================
  /**
    @ingroup kumi_to_array

    @var to_array

    Constructs an instance of kumi::array from the elements of the kumi::concepts::product_type parameters

    @note An overload is provided for kumi::concepts::static_container.

    @qualifier inline
    @qualifier constexpr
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
        constexpr auto to_array(T&& t);
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: kumi::concepts::product_type to convert

    @subgroupheader{Return value}

      -  An instance of kumi::array constructed from each element of `t` in order.

    @groupheader{Example}

    @godbolt{doc/array/api/to_array.cpp,snippet}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr to_array_t to_array{};

  //====================================================================================================================
  /**
    @ingroup kumi_array_related
    @brief Generate a kumi::array type from a type

    If `T` is a @ref kumi::concepts::product_type, returns the kumi::array type containing the same element
    as `T`. Otherwise, it returns `kumi::array<T>`.

    A template meta-function can be optionally passed to be applied to each of those types when
    types are computed.

    @tparam T     Type to transform
    @tparam Meta  Unary template meta-function to apply to each types.
                  Defaults to `std::type_identity`

    ## Helper type
    @code
    namespace kumi
    {
      template<typename T, template<typename...> class Meta = std::type_identity>
      using as_array_t = typename as_array<T, Meta>::type;
    }
    @endcode

    ## Example:
    @godbolt{doc/array/api/as_array.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename T, template<typename...> class Meta = std::type_identity> struct as_array;

  template<typename T, template<typename...> class Meta>
  requires(kumi::concepts::homogeneous_product_type<T>)
  struct as_array<T, Meta>
  {
    using type = kumi::array<typename Meta<kumi::element_t<0, T>>::type, kumi::size_v<T>>;
  };

  template<typename T, template<typename...> class Meta>
  requires(!kumi::concepts::homogeneous_product_type<T>)
  struct as_array<T, Meta>
  {
    using type = kumi::array<typename Meta<T>::type, 0>;
  };

  template<typename T, template<typename...> class Meta = std::type_identity>
  using as_array_t = typename kumi::as_array<T, Meta>::type;

  //====================================================================================================================
  /**
    @name array Accessors
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @related array
    @brief Extracts the Ith element from a kumi::array

    @note Does not participate in overload resolution if `I` is not in [0, N).
    @tparam   I Compile-time index of the element to access
    @param    t array to index
    @return   A reference to the selected element of t.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    ## Example:
    @godbolt{doc/array/api/get.cpp,snippet}
  **/
  //====================================================================================================================
  template<std::size_t I, typename T, std::size_t N>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(array<T, N>& t) noexcept
  requires(I < N)
  {
    return t.impl.template get<I>();
  }

  /// @related array
  /// @overload
  template<std::size_t I, typename T, std::size_t N>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(array<T, N>&& arg) noexcept
  requires(I < N)
  {
    return static_cast<array<T, N>&&>(arg).impl.template get<I>();
  }

  /// @related array
  /// @overload
  template<std::size_t I, typename T, std::size_t N>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(array<T, N> const& arg) noexcept
  requires(I < N)
  {
    return arg.impl.template get<I>();
  }

  /// @related array
  /// @overload
  template<std::size_t I, typename T, std::size_t N>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(array<T, N> const&& arg) noexcept
  requires(I < N)
  {
    return static_cast<array<T, N> const&&>(arg).impl.template get<I>();
  }

  //====================================================================================================================
  //! @}
  //====================================================================================================================

#ifndef KUMI_DOXYGEN_INVOKED
  /// Improves diagnostic for out of bounds index
  template<std::size_t I, typename T>
  requires(kumi::is_kumi_array_v<std::remove_cvref_t<T>> && (I >= kumi::size_v<T>))
  constexpr auto get(T&& r) = delete;
#endif

  namespace _
  {
    template<typename... Us>
    extern kumi::tuple<Us...> array_result; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename... Ts>
    requires(sizeof...(Ts) == 0)
    extern kumi::array<> array_result<Ts...>; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename U, typename... Us>
    requires(kumi::_::all_the_same<U, Us...>)
    extern kumi::array<U, sizeof...(Us) + 1>
      array_result<U, Us...>; // NOSONAR - S5421: Extern template partial specialization cannot be const
  }

  template<kumi::concepts::power_type T> struct builder<T>
  {
    using type = T;

    // A kumi::array is homogeneous, so rebuild it with the element type and the element count.
    template<typename... Us> using to = decltype(kumi::_::array_result<Us...>);

    [[nodiscard]] KUMI_ABI static constexpr auto make() { return kumi::make_array(); }

    [[nodiscard]] KUMI_ABI static constexpr auto build() { return kumi::array{}; }

    template<typename Arg, typename... Args>
    [[nodiscard]] KUMI_ABI static constexpr auto make(Arg&& arg, Args&&... args)
    {
      if constexpr (kumi::_::all_the_same<std::unwrap_ref_decay_t<Arg>, std::unwrap_ref_decay_t<Args>...>)
        return kumi::make_array(KUMI_FWD(arg), KUMI_FWD(args)...);
      else return kumi::make_tuple(KUMI_FWD(arg), KUMI_FWD(args)...);
    }

    template<typename Arg, typename... Args>
    [[nodiscard]] KUMI_ABI static constexpr auto build(Arg&& arg, Args&&... args)
    {
      if constexpr (kumi::_::all_the_same<Arg, Args...>) return kumi::array{KUMI_FWD(arg), KUMI_FWD(args)...};
      else return kumi::tuple{KUMI_FWD(arg), KUMI_FWD(args)...};
    }
  };
}
