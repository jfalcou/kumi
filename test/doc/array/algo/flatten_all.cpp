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
  auto row    = kumi::array{1, 2};
  auto matrix = kumi::array{row, row};
  auto cube   = kumi::array{matrix, matrix};

  auto r = kumi::flatten_all(cube);
  std::cout << r << "\n";

  auto sq = kumi::flatten_all(cube, [](auto e) { return e * e; });
  std::cout << sq << "\n";
}
//! [snippet]
