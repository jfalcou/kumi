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
  auto t = kumi::array{1, 2, 3, 4, 5};
  std::cout << kumi::count_if(t, [](auto e) { return e % 2 == 0; }) << "\n";
}
//! [snippet]
