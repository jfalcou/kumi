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
  auto t = kumi::array{1, 2, 3};

  kumi::for_each([](auto& m) { m *= 10; }, t);

  std::cout << t << "\n";
}
//! [snippet]
