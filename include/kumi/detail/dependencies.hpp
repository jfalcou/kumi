//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <cstddef>
#include <concepts>
#include <iosfwd>
#include <type_traits>
#include <utility>

// Faster std::forward and std::move, avoid function calls.
#define KUMI_FWD(...) static_cast<decltype(__VA_ARGS__)&&>(__VA_ARGS__)
#define KUMI_MOVE(...) static_cast<std::remove_reference_t<decltype(__VA_ARGS__)>&&>(__VA_ARGS__)

// Faster std::declval
namespace kumi
{
  template<typename T> using declfn_t = auto (*)() noexcept -> T;
  //====================================================================================================================
  //! @defgroup kumi_declval kumi::declval
  //! @ingroup kumi_utility
  //! @brief Converts a type `T` to a reference type for use in unevaluated contexts.
  //====================================================================================================================
  /**
    @ingroup kumi_declval

    @var declval

    @groupheader{Call Signature}

    @code
    namespace kumi
    {
      template<typename T> constexpr std::add_rvalue_reference_t<T> declval() noexcept;
    }
    @endcode

    @groupheader{Examples}

    @code
    #include <kumi/kumi.hpp>

    struct Foo { int bar(); };

    // Determine the return type without constructing Foo
    using bar_type = decltype(kumi::declval<Foo>().bar()); // bar_type is int
    @endcode

    @note The function has no defined body because it is only used in unevaluated contexts.
    Attempting to call it results in a linker error.
  **/
  //====================================================================================================================
  template<typename T, typename...> extern kumi::declfn_t<T&&> declval;

  template<typename... Ts> extern kumi::declfn_t<void> declval<void, Ts...>;
}
