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
  kumi::array x{2,3,4,5};

  std::cout << kumi::front(x) << "\n";
  std::cout << kumi::back(x)  << "\n";

  kumi::front(x) = 98;
  kumi::back(x)  = 66;

  std::cout << x << "\n";
}
//! [snippet]
