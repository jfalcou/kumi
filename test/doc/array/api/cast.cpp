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
  kumi::array a = { 65, 66, 67 };
  auto b = static_cast<kumi::array<char, 3>>(a);

  std::cout << a << "\n";
  std::cout << b << "\n";
}
//! [snippet]
