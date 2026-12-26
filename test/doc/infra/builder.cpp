//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <concepts>
#include <iostream>

struct cplx
{
  using value_type = float;
  float re;
  float im;
};

template<std::size_t I> constexpr float& get(cplx& c) noexcept
{
  if constexpr (I == 0) return c.re;
  else return c.im;
}

template<std::size_t I> constexpr float const& get(cplx const& c) noexcept
{
  if constexpr (I == 0) return c.re;
  else return c.im;
}

template<> struct std::tuple_size<cplx> : std::integral_constant<std::size_t, 2>
{
};

template<std::size_t I> struct std::tuple_element<I, cplx>
{
  using type = float;
};

template<> struct kumi::builder<cplx>
{
  using type = cplx;

  template<std::floating_point... Us>
  requires(sizeof...(Us) == 2)
  using to = cplx;

  static constexpr auto make(float r, float i) { return cplx{r, i}; }

  static constexpr auto build(float r, float i) { return cplx{r, i}; }
};

int main()
{
  cplx c{1.f, 2.f};

  // Two components: the builder of cplx builds the result
  cplx twice = kumi::map([](float x) { return 2 * x; }, c);
  std::cout << twice.re << " " << twice.im << "\n";

  // Three components, then one: kumi::builder<kumi::array<>> builds the result
  std::cout << kumi::push_back(c, 3.f) << " " << kumi::pop_front(c) << "\n";
}
//! [snippet]
