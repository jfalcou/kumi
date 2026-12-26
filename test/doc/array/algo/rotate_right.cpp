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
  auto values = kumi::array{'A', 'B', 'C', 'D', 'E', 'F'};

  std::cout << values << "\n";
  std::cout << kumi::rotate_right<1>(values) << "\n";
  std::cout << kumi::rotate_right<3>(values) << "\n";
}
//! [snippet]
