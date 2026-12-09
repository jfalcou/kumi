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

    KUMI_HIDDEN_ABI constexpr T& operator()(index) & noexcept { return value; }

    KUMI_HIDDEN_ABI constexpr T&& operator()(index) && noexcept { return static_cast<T&&>(value); }

    KUMI_HIDDEN_ABI constexpr T const&& operator()(index) const&& noexcept { return static_cast<T const&&>(value); }

    KUMI_HIDDEN_ABI constexpr T const& operator()(index) const& noexcept { return value; }

    KUMI_HIDDEN_ABI constexpr T& operator()(inner_type) & noexcept { return value; }

    KUMI_HIDDEN_ABI constexpr T&& operator()(inner_type) && noexcept { return static_cast<T&&>(value); }

    KUMI_HIDDEN_ABI constexpr T const&& operator()(inner_type) const&& noexcept
    {
      return static_cast<T const&&>(value);
    }

    KUMI_HIDDEN_ABI constexpr T const& operator()(inner_type) const& noexcept { return value; }
  };

  // Empty Base Optimization
  template<std::size_t N, typename T>
  requires(std::is_empty_v<T> && (!std::is_final_v<T>) && (!kumi::_::field<T>))
  struct leaf<N, T> : std::remove_cvref_t<T>
  {
    using base = std::remove_cvref_t<T>;
    using index = std::integral_constant<std::size_t, N>;
    using inner_type = std::type_identity<base>;

    KUMI_HIDDEN_ABI constexpr base& operator()(index) & noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base&& operator()(index) && noexcept { return static_cast<base&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const&& operator()(index) const&& noexcept
    {
      return static_cast<base const&&>(*this);
    }

    KUMI_HIDDEN_ABI constexpr base const& operator()(index) const& noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base& operator()(inner_type) & noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base&& operator()(inner_type) && noexcept { return static_cast<base&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const&& operator()(inner_type) const&& noexcept
    {
      return static_cast<base const&&>(*this);
    }

    KUMI_HIDDEN_ABI constexpr base const& operator()(inner_type) const& noexcept { return *this; }
  };

  template<std::size_t N, kumi::_::field T> struct leaf<N, T> : std::remove_cvref_t<T>
  {
    using base = std::remove_cvref_t<T>;
    using base::operator();
    using index = std::integral_constant<std::size_t, N>;

    KUMI_HIDDEN_ABI constexpr base& operator()(index) & noexcept { return *this; }

    KUMI_HIDDEN_ABI constexpr base&& operator()(index) && noexcept { return static_cast<base&&>(*this); }

    KUMI_HIDDEN_ABI constexpr base const&& operator()(index) const&& noexcept
    {
      return static_cast<base const&&>(*this);
    }

    KUMI_HIDDEN_ABI constexpr base const& operator()(index) const& noexcept { return *this; }
  };

  // Specializable binder type constructor
  template<typename ISeq, typename... Ts> struct KUMI_STRUCT_ABI binder;

  // General N-case
  template<std::size_t... Is, typename... Ts>
  struct KUMI_STRUCT_ABI binder<std::index_sequence<Is...>, Ts...> : kumi::_::leaf<Is, Ts>...
  {
    static constexpr bool is_homogeneous = false;
    using kumi::_::leaf<Is, Ts>::operator()...;
  };

  // Specific case for a single type
  template<std::size_t... Is, typename T>
  struct KUMI_STRUCT_ABI binder<std::index_sequence<Is...>, T> : kumi::_::leaf<Is, T>...
  {
    static constexpr bool is_homogeneous = true;
    using kumi::_::leaf<Is, T>::operator()...;
  };

  template<typename ISeq, typename... Ts> using make_binder_t = kumi::_::binder<ISeq, Ts...>;

  // Record binder, a record is unordered which implies no need for leaf tagging with integers. All types are also
  // necessarily unique.
  template<typename... Ts> using make_set_t = kumi::_::set<Ts...>;
}
