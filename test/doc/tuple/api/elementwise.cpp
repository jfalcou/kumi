//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

int main()
{
  // Make the element-wise operators visible.
  using namespace kumi::elementwise;

  auto lhs = kumi::tuple{1, 2, 3, 4};
  auto rhs = kumi::tuple{5, 6, 7, 8};

  std::cout << "lhs + rhs  = " << (lhs + rhs) << "\n";
  std::cout << "lhs * rhs  = " << (lhs * rhs) << "\n";
  std::cout << "rhs / lhs  = " << (rhs / lhs) << "\n";
  std::cout << "-lhs       = " << (-lhs) << "\n";
  std::cout << "+lhs       = " << (+lhs) << "\n";

  lhs += rhs;

  std::cout << "lhs += rhs = " << lhs << "\n";
}
//! [snippet]
