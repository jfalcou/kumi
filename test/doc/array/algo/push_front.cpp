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
  std::cout << kumi::push_front(kumi::array<double, 0>{}, 63.21) << "\n";

  kumi::array t{1, 2, 3};
  std::cout << t                     << "\n";
  std::cout << kumi::push_front(t, 0) << "\n";
}
//! [snippet]
