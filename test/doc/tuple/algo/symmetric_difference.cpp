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
  auto t = kumi::tuple{1, 2.f, 'x'};
  auto u = kumi::tuple{1, 3.0, 'x'};
  auto result = kumi::left_symmetric_difference(t, u);
  auto right = kumi::right_symmetric_difference(t, u);

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
