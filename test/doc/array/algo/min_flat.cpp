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
  auto t = kumi::array{ kumi::array{1, -9}, kumi::array{4, 3} };
  std::cout << kumi::min_flat(t, [](auto m) { return m < 0 ? -m : m; }) << "\n";
}
//! [snippet]
