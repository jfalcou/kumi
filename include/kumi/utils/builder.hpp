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

    - The builder of a record type outputs a kumi::record.
    - The builder of a power type outputs a kumi::array when the components have the same type, and a kumi::tuple
      otherwise.
    - The builder of any other product type outputs a kumi::tuple.

    One can specialize the builder for a user-defined type that models kumi::concepts::product_type, and partially
    specialize it for a class template. An algorithm then returns the product type that the builder makes when the
    builder accepts its components.

    An algorithm instantiates the builder for its input type, without reference or cv-qualifier. A
    specialization for a type thus applies to its lvalues, its rvalues, and its `const` objects. With several inputs,
    kumi::map uses the builder of its first input, while kumi::cat and kumi::zip use the builder of their
    kumi::common_product_type.

    The algorithms use two members of a builder:
    - `to<Us...>`, an alias template naming the product type built from components of types `Us...`.
    - `make`, a static member function returning the product type built from its arguments.

    When a specialization lacks the member an algorithm calls, the algorithm falls back on the **KUMI** builders, which
    build a kumi::array or a kumi::tuple.

    The **KUMI** builders also define a static member function `build` and an alias `type`. `kumi::builder_t<T>` is
    the alias `type` of `kumi::builder<T>`. No algorithm uses either of them, and a specialization needs neither.

    An algorithm builds a product type in two ways:
    - from components taken from its input or cast, as in kumi::reverse or kumi::member_cast: it initializes
      `to<Us...>` with these components by braces, `Us...` being their types.
    - from other components: it passes these components to `make`, which can be called with a component
      convertible to its parameter type.

    On a record type, the components are kumi::field objects.

    The builder accepts the components when:
    - the constraints of `to` and the braces, or the parameters and the constraints of `make`, accept them.
    - the product type built has one element per component.

    When it does not, the algorithm uses `kumi::builder<kumi::array<>>` for a power type, and
    `kumi::builder<kumi::tuple<>>` otherwise. On a record type, this fallback builds a kumi::tuple of kumi::field
    objects, which is not a record type.

    In the example, `cplx` is a power type whose builder takes two components.

    ## Example
    @godbolt{doc/infra/builder.cpp}

    @tparam T Product type given to an algorithm
  **/
  //====================================================================================================================
  template<typename T> struct builder;

  template<typename T> using builder_t = typename builder<std::remove_cvref_t<T>>::type;

  template<typename T, typename... Args>
  using builder_make_t = typename builder<std::remove_cvref_t<T>>::template to<Args...>;

  namespace _
  {
    template<typename T>
    using fallback_t = std::conditional_t<kumi::concepts::power_type<T>, kumi::array<>, kumi::tuple<>>;

    template<typename T, typename... Vs>
    concept makes_from = requires(Vs&&... vs) {
      { kumi::builder<T>::make(KUMI_FWD(vs)...) } -> kumi::concepts::sized_product_type<sizeof...(Vs)>;
    };

    template<typename T, typename... Us>
    concept has_to = requires { typename kumi::builder<T>::template to<Us...>; };

    template<typename T, typename... Vs>
    concept accepts = requires(Vs&&... vs) {
      { T{KUMI_FWD(vs)...} } -> kumi::concepts::sized_product_type<sizeof...(Vs)>;
    };

    template<typename T> struct make_as
    {
      template<typename... Vs> KUMI_HIDDEN_ABI constexpr auto operator()(Vs&&... vs) const
      {
        using type = std::remove_cvref_t<T>;
        if constexpr (kumi::_::makes_from<type, Vs...>) return kumi::builder<type>::make(KUMI_FWD(vs)...);
        else return kumi::builder<kumi::_::fallback_t<type>>::make(KUMI_FWD(vs)...);
      }
    };

    template<typename T, typename... Us> struct build_as
    {
      template<typename... Vs> KUMI_HIDDEN_ABI constexpr auto operator()(Vs&&... vs) const
      {
        using type = std::remove_cvref_t<T>;
        if constexpr (!kumi::_::has_to<type, Us...>)
          return kumi::builder_make_t<kumi::_::fallback_t<type>, Us...>{KUMI_FWD(vs)...};
        else if constexpr (kumi::_::accepts<kumi::builder_make_t<type, Us...>, Vs...>)
          return kumi::builder_make_t<type, Us...>{KUMI_FWD(vs)...};
        else return kumi::builder_make_t<kumi::_::fallback_t<type>, Us...>{KUMI_FWD(vs)...};
      }
    };
  }
}
