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
  using namespace kumi::literals;

  auto v = 42_c;
  auto w = kumi::index<63>;

  std::cout << v << "\n";
  std::cout << w << "\n";
}
//! [snippet]
