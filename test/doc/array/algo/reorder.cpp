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
  auto values = kumi::array{1, 2, 3};

  std::cout << values << "\n";
  std::cout << kumi::reorder<2, 1, 0>(values) << "\n";
  std::cout << kumi::reorder<2, 1, 0, 1, 2>(values) << "\n";
  std::cout << kumi::reorder<1, 1>(values) << "\n";
}
//! [snippet]
