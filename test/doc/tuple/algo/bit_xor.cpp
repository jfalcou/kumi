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
  auto t = kumi::tuple{1,short{8},' ', 4ULL};

  std::cout << kumi::bit_xor(t, 0) << "\n";
  std::cout << kumi::bit_xor(t) << "\n";
}
//! [snippet]
