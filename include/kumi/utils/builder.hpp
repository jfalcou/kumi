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
    @class    builder
    @brief    kumi::builder provides a generic way of defining a product type.

    Helper structure to build the correct output product type based on the given template parameter. The builder
    of a record type outputs a kumi::record. The builder of a kumi::array or of another power type outputs a
    kumi::array when the components share one type that is neither a reference nor `const`, and a kumi::tuple
    otherwise. The builder of any other product type outputs a kumi::tuple.
    One can specialize the builder for its own type matching the product type semantic.

    An algorithm instantiates the builder on the type of its input, or on the common product type of its inputs,
    without reference or cv-qualifier, so a specialization for a type applies to its lvalues, its rvalues, and its
    `const` objects alike. A type for which
    the builder has been specialized is then suitable to be used as the return type from any algorithm.

    ## Example
    @code
    struct cplx { float re, im; };

    template<typename T>
    concept is_cplx = std::is_same_v<std::remove_cvref_t<T>,cplx>;

    // Builder protocol
    template<is_cplx T>
    struct builder<T>
    {
      using type = T;

      template<std::floating_point... Us> requires (sizeof...(Us) == 2) using to = cplx;

      static constexpr auto make(float r, float i)
      {
        return cplx{r,i};
      }

      static constexpr auto build(float r, float i) { return cplx{r,i}; }
    };

    @endcode

    @tparam T the template type to be built.
  **/
  //====================================================================================================================
  template<typename T> struct builder;

  template<typename T> using builder_t = typename builder<std::remove_cvref_t<T>>::type;

  template<typename T, typename... Args>
  using builder_make_t = typename builder<std::remove_cvref_t<T>>::template to<Args...>;
}
