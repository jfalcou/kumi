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
  auto nbrs      = kumi::array{1, 2, 3};
  auto more_nbrs = kumi::array{4, 5, 6};

  auto r = kumi::flatten(kumi::array{nbrs, more_nbrs, nbrs});
  std::cout << r << "\n";
}
//! [snippet]
