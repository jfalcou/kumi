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
  auto lhs = kumi::array{1, 2, 3};
  auto rhs = kumi::array{2.4, 4.6, 6.8};

  auto res = kumi::map_index( [](auto i, auto l, auto r) { return 1000 * (i + 1) + (l * r); }
                            , lhs, rhs
                            );
  std::cout << res << "\n";
}
//! [snippet]
