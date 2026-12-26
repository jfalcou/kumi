//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

using namespace kumi::literals;

int main()
{
  // Make the element-wise operators visible.
  using namespace kumi::elementwise;

  auto lhs = kumi::record{"x"_id = 1, "y"_id = 2};
  auto rhs = kumi::record{"x"_id = 10, "y"_id = 20};

  auto res = lhs + rhs;

  std::cout << "lhs + rhs = " << res << "\n";
  std::cout << "+lhs      = " << (+lhs) << "\n";

  lhs *= rhs;

  std::cout << "lhs *= rhs = " << lhs << "\n";
}
//! [snippet]
