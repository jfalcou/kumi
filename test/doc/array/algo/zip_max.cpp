/**
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
**/
#include <kumi/kumi.hpp>
#include <iostream>

int main()
{
  auto nbrs  = kumi::array{1, 2, 3, 4, 5, 6};
  auto ltrs  = kumi::array{'a', 'b', 'c'};
  auto ratio = kumi::array{0.1, 0.01, 0.001, 0.0001};

  auto r = kumi::zip_max(nbrs, ltrs, ratio);
  std::cout << r << "\n";
}
