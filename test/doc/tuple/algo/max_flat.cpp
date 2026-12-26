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
  auto f0 = kumi::tuple {2., kumi::tuple {1., 'u', 3. }, 3.f };

  std::cout << kumi::max_flat (f0 , [](auto m) { return sizeof(m); }) << "\n";
}
//! [snippet]
