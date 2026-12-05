/**
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
#include <kumi/kumi.hpp>
#include <iostream>

int main()
{
  auto status = kumi::array{true, false};
  auto id     = kumi::array{'a', 'b', 'c'};
  auto value  = kumi::array{1.0, 2.1, 4.2, 8.4};

  auto r = kumi::cartesian_product(status, id, value);

  kumi::for_each_index( [](auto i, auto e)
                        {
                          std::cout << "# " << i << ":" << std::boolalpha << e << "\n";
                        }
                      , r
                      );
}
