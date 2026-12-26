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
  // left_intersection keeps the elements of the first argument whose types
  // are present in the second argument
  auto result = kumi::left_intersection(kumi::tuple{1, 2.f, 3, 'x', 4.0}, kumi::tuple{int{}, double{}});
  // right_intersection keeps the elements of the second argument whose types
  // are present in the first one
  auto right = kumi::right_intersection(kumi::tuple{int{}, double{}}, kumi::tuple{1, 2.f, 3, 'x', 4.0});

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
