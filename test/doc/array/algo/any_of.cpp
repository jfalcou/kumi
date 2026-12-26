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
  auto t = kumi::array{1,2,3};
  std::cout << std::boolalpha << kumi::any_of( t, [](auto e) { return e == 2; }) << "\n";

  auto u = kumi::array{true,false,true,false};
  std::cout << std::boolalpha << kumi::any_of(u) << "\n";
}
//! [snippet]
