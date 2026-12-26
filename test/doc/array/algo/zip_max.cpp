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
  auto lhs = kumi::array{1, 2, 3};
  auto rhs = kumi::array{10, 20};

  auto r = kumi::zip_max(lhs, rhs);
  std::cout << r << "\n";
}
//! [snippet]
