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
  auto t = kumi::array{2, 1, 55, 4};
  auto output = kumi::inclusive_scan_right( [](auto elt, auto acc) { return acc < elt ? elt : acc; }
                                          , t
                                          , 0
                                          );
  std::cout << output << "\n";

  auto u = kumi::array{1, 3, 2, 4, 0, 5, 9, 6, 7};
  std::cout << kumi::inclusive_scan_right(kumi::function::plus, u) << "\n";
}
//! [snippet]
