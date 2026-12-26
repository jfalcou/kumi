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
  auto t = kumi::tuple{2.,1,short{55},' '};

  std::cout << kumi::sum(t, 100) << "\n";
  std::cout << kumi::sum(t) << "\n";
}
//! [snippet]
