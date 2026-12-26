//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

using namespace kumi::literals;

int main()
{
  auto r = kumi::record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x', "e"_id = 4.0};
  // left_intersection keeps the elements of the first argument whose types
  // are present in the second argument
  auto result = kumi::left_intersection(r, kumi::record{"x"_id = int{}, "y"_id = double{}});
  // right_intersection keeps the elements of the second argument whose types
  // are present in the first one
  auto right = kumi::right_intersection(kumi::record{"x"_id = int{}, "y"_id = double{}}, r);

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
