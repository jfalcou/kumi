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
#define KUMI_OPERATOR_DETAIL_BINOP_EXPR_(op, T, U, I)                                                                  \
  (kumi::field_value_of(get<I>(kumi::declval<T>()))                                                                    \
     op kumi::field_value_of(kumi::declval<kumi::_::paired_member_t<I, T, U>>()))

#define KUMI_OPERATOR_DETAIL_BINOP_(name, op)                                                                          \
  template<typename T, typename U, std::size_t... I>                                                                   \
  KUMI_HIDDEN_ABI constexpr auto name##_(T&& t, U&& u, std::index_sequence<I...>)                                      \
    noexcept((noexcept(KUMI_OPERATOR_DETAIL_BINOP_EXPR_(op, T, U, I)) && ...))                                         \
    requires((requires { (KUMI_OPERATOR_DETAIL_BINOP_EXPR_(op, T, U, I)); } && ...))                                   \
  {                                                                                                                    \
    if constexpr (kumi::concepts::record_type<T>)                                                                      \
    {                                                                                                                  \
      return kumi::builder<T>::make(                                                                                   \
        kumi::capture_field<kumi::_::identifier_of_t<kumi::element_t<I, T>>{}>(                                        \
          kumi::field_value_of(get<I>(KUMI_FWD(t)))                                                                    \
            op get<kumi::_::member_at<I, T>{}>(KUMI_FWD(u)))...);                                                      \
    }                                                                                                                  \
    else                                                                                                               \
      return kumi::builder<T>::make((get<I>(KUMI_FWD(t)) op get<I>(KUMI_FWD(u)))...);                                  \
  }
  KUMI_OPERATOR_DETAIL_BINOP_(plus, +)
  KUMI_OPERATOR_DETAIL_BINOP_(minus, -)
  KUMI_OPERATOR_DETAIL_BINOP_(multiplies, *)
  KUMI_OPERATOR_DETAIL_BINOP_(divides, /)
  KUMI_OPERATOR_DETAIL_BINOP_(modulus, %)
  KUMI_OPERATOR_DETAIL_BINOP_(shift_left, <<)
  KUMI_OPERATOR_DETAIL_BINOP_(shift_right, >>)
  KUMI_OPERATOR_DETAIL_BINOP_(bit_and, &)
  KUMI_OPERATOR_DETAIL_BINOP_(bit_or, |)
  KUMI_OPERATOR_DETAIL_BINOP_(bit_xor, ^)
  KUMI_OPERATOR_DETAIL_BINOP_(logical_and, &&)
  KUMI_OPERATOR_DETAIL_BINOP_(logical_or, ||)

#undef KUMI_OPERATOR_DETAIL_BINOP_
#undef KUMI_OPERATOR_DETAIL_BINOP_EXPR_
}

namespace kumi::elementwise
{
#define KUMI_OPERATOR_BINOP_(name, op)                                                                                 \
  template<kumi::concepts::product_type T, kumi::concepts::sized_product_type<kumi::size_v<T>> U>                      \
  KUMI_ABI constexpr auto operator op(T&& t, U&& u)                                                                    \
    noexcept(noexcept(kumi::_::name##_(KUMI_FWD(t), KUMI_FWD(u), kumi::function::indexes_for<T>{})))                   \
  requires(kumi::concepts::compatible_product_types<T, U> &&                                                           \
           requires { kumi::_::name##_(KUMI_FWD(t), KUMI_FWD(u), kumi::function::indexes_for<T>{}); })                 \
  {                                                                                                                    \
    return kumi::_::name##_(KUMI_FWD(t), KUMI_FWD(u), kumi::function::indexes_for<T>{});                               \
  }
  KUMI_OPERATOR_BINOP_(plus, +)
  KUMI_OPERATOR_BINOP_(minus, -)
  KUMI_OPERATOR_BINOP_(multiplies, *)
  KUMI_OPERATOR_BINOP_(divides, /)
  KUMI_OPERATOR_BINOP_(modulus, %)
  KUMI_OPERATOR_BINOP_(shift_left, <<)
  KUMI_OPERATOR_BINOP_(shift_right, >>)
  KUMI_OPERATOR_BINOP_(bit_and, &)
  KUMI_OPERATOR_BINOP_(bit_or, |)
  KUMI_OPERATOR_BINOP_(bit_xor, ^)
  KUMI_OPERATOR_BINOP_(logical_and, &&)
  KUMI_OPERATOR_BINOP_(logical_or, ||)

#undef KUMI_OPERATOR_BINOP_
}
