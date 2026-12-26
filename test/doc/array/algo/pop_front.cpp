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
  std::cout << kumi::pop_front(kumi::array<int, 0>{}) << "\n";

  kumi::array t{1, 2, 3};
  std::cout << t                 << "\n";
  std::cout << kumi::pop_front(t) << "\n";
}
//! [snippet]
