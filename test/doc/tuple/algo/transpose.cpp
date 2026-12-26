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
  auto values = kumi::tuple { kumi::tuple{ 1, 'a', 0.1   }
                            , kumi::tuple{ 2, 'b', 0.01  }
                            };

  auto r = kumi::transpose( values );
  std::cout << r << "\n";

  // Each element which is not a product type becomes a product type of its own
  auto row = kumi::tuple{ 1, 'a', 0.1 };
  std::cout << kumi::transpose( row ) << "\n";
}
//! [snippet]
