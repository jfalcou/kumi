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
  kumi::array<int, 3> a{1, 2, 3};
  auto [x, y, z] = a;
  std::cout << a << " " << x + y + z << "\n";

  int i = 4, j = 5;
  kumi::array<int&, 2> refs{i, j};
  kumi::get<0>(refs) = 40;
  std::cout << i << " " << j << "\n";

  std::cout << kumi::map([](int v) { return v * 0.5; }, a) << "\n";
  std::cout << kumi::push_back(a, 'c') << "\n";
  std::cout << kumi::cat(a, kumi::array{}) << "\n";
}
//! [snippet]
