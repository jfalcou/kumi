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
  auto lhs = kumi::array{1, 2, 3};
  auto rhs = kumi::array{2.5, 3.6, 4.7};

  auto res = kumi::map([](auto l, auto r) { return l * r; }, lhs, rhs);
  std::cout << res << "\n";
}
//! [snippet]
