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
  auto t = kumi::array{1, -107, 99, 3};

  std::cout << kumi::max(t) << "\n";
  std::cout << kumi::max(t, [](auto m) { return m < 0 ? -m : m; }) << "\n";
}
//! [snippet]
