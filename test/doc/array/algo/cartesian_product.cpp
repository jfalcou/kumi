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
  auto rows = kumi::array{1, 2};
  auto cols = kumi::array{10, 20, 30};

  auto r = kumi::cartesian_product(rows, cols);
  std::cout << r << "\n";
}
//! [snippet]
