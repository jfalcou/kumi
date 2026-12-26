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
  auto t = kumi::array{1, 2, 0, 3, 7};

  std::cout << kumi::locate(t, [](auto e) { return e == 0; }) << "\n";
  std::cout << kumi::locate(t, [](auto e) { return e > 3; }) << "\n";
}
//! [snippet]
