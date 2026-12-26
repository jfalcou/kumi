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
  auto t1 = kumi::array{2, 5, 3, 4};
  auto t2 = kumi::array{2, 1, 55, 32};

  auto times_two = [](auto e) { return 2 * e; };
  std::cout << kumi::map_reduce(times_two, kumi::function::multiplies, t1) << "\n";

  auto is_even = [](auto e) { return e % 2 == 0; };
  std::cout << kumi::map_reduce(is_even, kumi::function::plus, t2) << "\n";
}
//! [snippet]
