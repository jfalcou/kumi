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
  auto t = kumi::array{2, 5, 3, 4};

  std::cout << kumi::prod(t, 10) << "\n";
  std::cout << kumi::prod(t) << "\n";
}
//! [snippet]
