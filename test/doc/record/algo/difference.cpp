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
  auto result = kumi::left_difference(r, kumi::record{"a"_id = int{}, "e"_id = double{}});
  auto right = kumi::right_difference(kumi::record{"a"_id = int{}, "e"_id = double{}}, r);

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
