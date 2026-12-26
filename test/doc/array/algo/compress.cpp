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
  auto t      = kumi::array{1, 2, 3};
  auto nest_1 = kumi::make_array(t);
  auto nest_2 = kumi::make_array(nest_1);
  auto t2     = kumi::array{nest_1, nest_1};

  std::cout << kumi::compress(nest_2) << "\n";
  std::cout << kumi::compress(t2) << "\n";
}
//! [snippet]
