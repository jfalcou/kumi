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
#define KUMI_OPERATOR_DETAIL_COMPOUND_EXPR_(op, T, U, I)                                                               \
  (kumi::field_value_of(get<I>(kumi::declval<T>()))                                                                    \
     op kumi::field_value_of(kumi::declval<kumi::_::paired_member_t<I, T, U>>()))

#define KUMI_OPERATOR_DETAIL_COMPOUND_(name, op)                                                                       \
  template<typename T, typename U, std::size_t... I>                                                                   \
  KUMI_HIDDEN_ABI constexpr T& name##_(T& t, U&& u, std::index_sequence<I...>)                                         \
    noexcept((noexcept(KUMI_OPERATOR_DETAIL_COMPOUND_EXPR_(op, T&, U, I)) && ...))                                     \
    requires((requires { (KUMI_OPERATOR_DETAIL_COMPOUND_EXPR_(op, T&, U, I)); } && ...))                               \
  {                                                                                                                    \
    if constexpr (kumi::concepts::record_type<T>)                                                                      \
      ((kumi::field_value_of(get<I>(t)) op get<kumi::_::member_at<I, T>{}>(KUMI_FWD(u))), ...);                        \
    else ((kumi::field_value_of(get<I>(t)) op kumi::field_value_of(get<I>(KUMI_FWD(u)))), ...);                        \
    return t;                                                                                                          \
  }
  KUMI_OPERATOR_DETAIL_COMPOUND_(plus_assign, +=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(minus_assign, -=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(multiplies_assign, *=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(divides_assign, /=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(modulus_assign, %=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(shift_left_assign, <<=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(shift_right_assign, >>=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(bit_and_assign, &=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(bit_or_assign, |=)
  KUMI_OPERATOR_DETAIL_COMPOUND_(bit_xor_assign, ^=)

#undef KUMI_OPERATOR_DETAIL_COMPOUND_
#undef KUMI_OPERATOR_DETAIL_COMPOUND_EXPR_
}

namespace kumi::elementwise
{
#define KUMI_OPERATOR_COMPOUND_(name, op)                                                                              \
  template<kumi::concepts::product_type T, kumi::concepts::sized_product_type<kumi::size_v<T>> U>                      \
  KUMI_ABI constexpr T& operator op(T& t, U&& u)                                                                       \
    noexcept(noexcept(kumi::_::name##_(t, KUMI_FWD(u), kumi::function::indexes_for<T>{})))                             \
  requires(kumi::concepts::compatible_product_types<T, U> &&                                                           \
           requires { kumi::_::name##_(t, KUMI_FWD(u), kumi::function::indexes_for<T>{}); })                           \
  {                                                                                                                    \
    return kumi::_::name##_(t, KUMI_FWD(u), kumi::function::indexes_for<T>{});                                         \
  }
  KUMI_OPERATOR_COMPOUND_(plus_assign, +=)
  KUMI_OPERATOR_COMPOUND_(minus_assign, -=)
  KUMI_OPERATOR_COMPOUND_(multiplies_assign, *=)
  KUMI_OPERATOR_COMPOUND_(divides_assign, /=)
  KUMI_OPERATOR_COMPOUND_(modulus_assign, %=)
  KUMI_OPERATOR_COMPOUND_(shift_left_assign, <<=)
  KUMI_OPERATOR_COMPOUND_(shift_right_assign, >>=)
  KUMI_OPERATOR_COMPOUND_(bit_and_assign, &=)
  KUMI_OPERATOR_COMPOUND_(bit_or_assign, |=)
  KUMI_OPERATOR_COMPOUND_(bit_xor_assign, ^=)

#undef KUMI_OPERATOR_COMPOUND_
}
