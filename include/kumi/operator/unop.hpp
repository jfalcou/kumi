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
#define KUMI_OPERATOR_DETAIL_UNOP_EXPR_(op, T, I)                                                                      \
  (op kumi::field_value_of(get<I>(kumi::declval<T>())))

#define KUMI_OPERATOR_DETAIL_UNOP_(name, op)                                                                           \
  template<typename T, std::size_t... I>                                                                               \
  KUMI_HIDDEN_ABI constexpr auto name##_(T&& t, std::index_sequence<I...>)                                             \
    noexcept((noexcept(KUMI_OPERATOR_DETAIL_UNOP_EXPR_(op, T, I)) && ...))                                             \
    requires((requires { (KUMI_OPERATOR_DETAIL_UNOP_EXPR_(op, T, I)); } && ...))                                       \
  {                                                                                                                    \
    if constexpr (kumi::concepts::record_type<T>)                                                                      \
    {                                                                                                                  \
      return kumi::builder<T>::make(                                                                                   \
        kumi::capture_field<kumi::identifier_of<kumi::element_t<I, T>>()>(                                             \
          op get<kumi::identifier_of<kumi::element_t<I, T>>()>(KUMI_FWD(t)))...);                                      \
    }                                                                                                                  \
    else                                                                                                               \
      return kumi::builder<T>::make((op get<I>(KUMI_FWD(t)))...);                                                      \
  }
  KUMI_OPERATOR_DETAIL_UNOP_(unary_plus, +)
  KUMI_OPERATOR_DETAIL_UNOP_(negate, -)
  KUMI_OPERATOR_DETAIL_UNOP_(bit_not, ~)
  KUMI_OPERATOR_DETAIL_UNOP_(logical_not, !)

#undef KUMI_OPERATOR_DETAIL_UNOP_
#undef KUMI_OPERATOR_DETAIL_UNOP_EXPR_
}

namespace kumi::elementwise
{
#define KUMI_OPERATOR_UNOP_(name, op)                                                                                  \
  template<kumi::concepts::product_type T>                                                                             \
  KUMI_ABI constexpr auto operator op(T&& t)                                                                           \
    noexcept(noexcept(kumi::_::name##_(KUMI_FWD(t), kumi::function::indexes_for<T>{})))                                \
  requires(requires { kumi::_::name##_(KUMI_FWD(t), kumi::function::indexes_for<T>{}); })                              \
  {                                                                                                                    \
    return kumi::_::name##_(KUMI_FWD(t), kumi::function::indexes_for<T>{});                                            \
  }
  KUMI_OPERATOR_UNOP_(unary_plus, +)
  KUMI_OPERATOR_UNOP_(negate, -)
  KUMI_OPERATOR_UNOP_(bit_not, ~)
  KUMI_OPERATOR_UNOP_(logical_not, !)

#undef KUMI_OPERATOR_UNOP_
}
