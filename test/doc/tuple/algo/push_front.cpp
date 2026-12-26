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
  std::cout << kumi::push_front( kumi::tuple{}, 63.21)  << "\n";

  kumi::tuple t{1,2.,3.4f};
  std::cout << t                          << "\n";
  std::cout << kumi::push_front(t, 'Z')   << "\n";
}
//! [snippet]
