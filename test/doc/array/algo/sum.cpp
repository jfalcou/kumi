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
  auto t = kumi::array{2, 1, 55, 32};

  std::cout << kumi::sum(t, 100) << "\n";
  std::cout << kumi::sum(t) << "\n";
}
//! [snippet]
