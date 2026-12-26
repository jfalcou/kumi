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
  auto t = kumi::record{"x"_id = 1, "y"_id = 'a', "z"_id = short{3}};
  auto u = kumi::record{"a"_id = 1, "b"_id = 2.f, "c"_id = 'a', "d"_id = 3.0};
  auto result = kumi::left_symmetric_difference(t, u);
  auto right = kumi::right_symmetric_difference(t, u);

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
