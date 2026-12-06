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

    Helper structure to build the correct output product type based on the given template parameter.

    - The builder of a record type outputs a kumi::record.
    - The builder of a kumi::array or of another power type outputs a kumi::array when the components have the same
      type, which is neither a reference nor `const`, and a kumi::tuple otherwise.
    - The builder of any other product type outputs a kumi::tuple.

    One can specialize the builder for its own type matching the product type semantic. A type for which the builder
    has been specialized is then suitable to be used as the return type from any algorithm.

    An algorithm instantiates the builder for the type of its input, or for the common product type of its inputs,
    without reference or cv-qualifier. A specialization for a type thus applies to its lvalues, its rvalues, and its
    `const` objects.

    An algorithm builds a product type in two ways:
    - from components taken from its input or cast, as in kumi::reverse or kumi::member_cast: it initializes
      `to<Us...>` with these components by braces, `Us...` being their types.
    - from other components: it passes these components to the `make` function of the builder, which accepts a
      component convertible to the type of its parameter.

    The builder accepts the components when:
    - the constraints of `to` and the braces, or the parameters and the constraints of `make`, accept them.
    - the product type built has one element per component.

    When it does not, the algorithm uses `kumi::builder<kumi::array<>>` for a power type, and
    `kumi::builder<kumi::tuple<>>` otherwise. For example, with the builder below, `kumi::push_back(c, 1.f)` on a
    `cplx` returns a `kumi::array<float, 3>` when `cplx` models kumi::concepts::power_type, and a
    `kumi::tuple<float, float, float>` otherwise, since its `make` takes two components. `kumi::pop_front(c)` returns
    a `kumi::array<float, 1>` or a `kumi::tuple<float>` in the same way, since its `to` takes two.

    ## Example
    @code
    struct cplx { float re, im; };

    template<> struct kumi::builder<cplx>
    {
      using type = cplx;

      template<std::floating_point... Us> requires (sizeof...(Us) == 2) using to = cplx;

      static constexpr auto make(float r, float i) { return cplx{r,i}; }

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
