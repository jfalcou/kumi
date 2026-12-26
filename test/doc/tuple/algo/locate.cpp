//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>
#include <type_traits>

int main()
{
  auto t = kumi::tuple{1, 2., 0ULL, 3.f, 'z'};

  std::cout << kumi::locate( t, kumi::predicate<std::is_floating_point>() ) << "\n";

  std::cout << kumi::locate( t, [](auto e) { return e > 3; } ) << "\n";
}
//! [snippet]
