//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi::_
{
  //====================================================================================================================
  // Tuple leaf binder tricks
  //====================================================================================================================
  template<std::size_t N, typename T> struct leaf
  {
    T value;
    using index = std::integral_constant<std::size_t, N>;
    using inner_type = std::type_identity<T>;

    KUMI_HIDDEN_ABI constexpr T& get() & noexcept { return value; }

    KUMI_HIDDEN_ABI constexpr T&& get() && noexcept { return static_cast<T&&>(value); }

    KUMI_HIDDEN_ABI constexpr T const&& get() const&& noexcept { return static_cast<T const&&>(value); }

    KUMI_HIDDEN_ABI constexpr T const& get() const& noexcept { return value; }
  };

#if !defined(_MSC_VER)
  // Empty Base Optimization
  template<std::size_t N, typename T>
  requires(std::is_empty_v<T> && (!std::is_final_v<T>) && (!kumi::_::field<T>))
  struct leaf<N, T> : std::remove_cvref_t<T>
  {
    using base = std::remove_cvref_t<T>;
    using index = std::integral_constant<std::size_t, N>;
    using inner_type = std::type_identity<base>;

    KUMI_HIDDEN_ABI constexpr base& get() & noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base&& get() && noexcept { return static_cast<base&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const&& get() const&& noexcept { return static_cast<base const&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const& get() const& noexcept { return *this; }
  };
#endif

  template<std::size_t N, kumi::_::field T> struct leaf<N, T> : std::remove_cvref_t<T>
  {
    using base = std::remove_cvref_t<T>;
    using base::operator();
    using index = std::integral_constant<std::size_t, N>;

    KUMI_HIDDEN_ABI constexpr base& get() & noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base&& get() && noexcept { return static_cast<base&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const&& get() const&& noexcept { return static_cast<base const&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const& get() const& noexcept { return *this; }
  };

  // Specializable binder type constructor
  template<typename ISeq, typename... Ts> struct binder;

  // General N-case
  template<std::size_t... Is, typename... Ts>
  struct binder<std::index_sequence<Is...>, Ts...> : kumi::_::leaf<Is, Ts>...
  {
    static constexpr bool is_homogeneous = false;

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() & noexcept
    {
      using leaf_t = kumi::_::leaf<I, kumi::_::tuple_element_t<I, kumi::tuple<Ts...>>>;
      return static_cast<leaf_t&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() const& noexcept
    {
      using leaf_t = kumi::_::leaf<I, kumi::_::tuple_element_t<I, kumi::tuple<Ts...>>>;
      return static_cast<leaf_t const&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() && noexcept
    {
      using leaf_t = kumi::_::leaf<I, kumi::_::tuple_element_t<I, kumi::tuple<Ts...>>>;
      return static_cast<leaf_t&&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() const&& noexcept
    {
      using leaf_t = kumi::_::leaf<I, kumi::_::tuple_element_t<I, kumi::tuple<Ts...>>>;
      return static_cast<leaf_t const&&>(*this).get();
    }
  };

  // Specific case for a single type
  template<std::size_t... Is, typename T> struct binder<std::index_sequence<Is...>, T> : kumi::_::leaf<Is, T>...
  {
    static constexpr bool is_homogeneous = true;

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() & noexcept
    {
      return static_cast<kumi::_::leaf<I, T>&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() const& noexcept
    {
      return static_cast<kumi::_::leaf<I, T> const&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() && noexcept
    {
      return static_cast<kumi::_::leaf<I, T>&&>(*this).get();
    }

    template<std::size_t I> KUMI_HIDDEN_ABI constexpr decltype(auto) get() const&& noexcept
    {
      return static_cast<kumi::_::leaf<I, T> const&&>(*this).get();
    }
  };

  template<typename ISeq, typename... Ts> using make_binder_t = kumi::_::binder<ISeq, Ts...>;

  // Record binder, a record is unordered which implies no need for leaf tagging with integers. All types are also
  // necessarily unique.
  template<typename... Ts> using make_set_t = kumi::_::set<Ts...>;
}
