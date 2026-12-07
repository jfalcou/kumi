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

    One can specialize the builder for a type of one's own that models kumi::concepts::product_type. An algorithm then
    returns that type when the builder accepts its components.

    An algorithm instantiates the builder for the type of its input, or for the kumi::common_product_type of its
    inputs, without reference or cv-qualifier. A specialization for a type thus applies to its lvalues, its rvalues,
    and its `const` objects.

    An algorithm builds a product type in two ways:
    - from components taken from its input or cast, as in kumi::reverse or kumi::member_cast: it initializes
      `to<Us...>` with these components by braces, `Us...` being their types.
    - from other components: it passes these components to the `make` function of the builder, which accepts a
      component convertible to the type of its parameter.

    The builder accepts the components when:
    - the constraints of `to` and the braces, or the parameters and the constraints of `make`, accept them.
    - the product type built has one element per component.

    When it does not, the algorithm uses `kumi::builder<kumi::array<>>` for a power type, and
    `kumi::builder<kumi::tuple<>>` otherwise.

    In the example, `cplx` is a power type whose builder takes two components.

    ## Example
    @godbolt{doc/infra/builder.cpp}

    @tparam T the template type to be built.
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
