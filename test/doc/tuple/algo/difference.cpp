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
  auto r = kumi::tuple{1, 2.f, 3, 'x', 4.0};
  auto result = kumi::left_difference(r, kumi::tuple{int{}, double{}});
  auto right = kumi::right_difference(kumi::tuple{int{}, double{}}, r);

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
