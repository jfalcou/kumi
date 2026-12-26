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
  auto t = kumi::array{1ULL, 2ULL, 3ULL};

  kumi::for_each_index([](auto i, auto& m) { m += (i + 1) * 10; }, t);

  std::cout << t << "\n";
}
//! [snippet]
