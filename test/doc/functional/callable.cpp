//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>
#include <type_traits>

struct adder
{
  int operator()(int a, int b) const noexcept { return a + b; }
};

struct greeter
{
  double operator()(double x) const { return x / 2; }
};

int main()
{
  std::cout << std::boolalpha;
  std::cout << kumi::callable<adder, int, int> << "\n";
  std::cout << kumi::callable<adder, char const*> << "\n";
  std::cout << kumi::nothrow_callable<adder, int, int> << "\n";
  std::cout << kumi::nothrow_callable<greeter, double> << "\n";
  std::cout << std::is_same_v<kumi::callable_result_t<greeter, double>, double> << "\n";
}
//! [snippet]
