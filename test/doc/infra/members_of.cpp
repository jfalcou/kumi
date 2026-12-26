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

  kumi::tuple t = { "x"_id = 1, 2.3, 4.5f, "z"_id = '@' };
  kumi::record r = {"x"_id = 1, "y"_id = 2.f, "z"_id = '#', "t"_id = 12};

  std::cout << kumi::members_of(kumi::as(t)) << "\n";
  std::cout << kumi::members_of(kumi::as(r)) << "\n";
}
//! [snippet]
