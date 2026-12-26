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
  auto t = kumi::array{1, 2, 3};
  std::cout << std::boolalpha << kumi::none_of(t, [](auto e) { return e > 10; }) << "\n";

  auto u = kumi::array{0, 0, 0};
  std::cout << std::boolalpha << kumi::none_of(u) << "\n";
}
//! [snippet]
