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
  std::cout << kumi::none << "\n";

  // kumi::none completes the shorter tuple
  std::cout << kumi::zip_max(kumi::tuple{1, 2, 3}, kumi::tuple{'a', 'b'}) << "\n";
}
//! [snippet]
