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
  auto values = kumi::array{ kumi::array{1, 2, 3}
                           , kumi::array{4, 5, 6}
                           };

  auto r = kumi::transpose(values);
  std::cout << r << "\n";
}
//! [snippet]
