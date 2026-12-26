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
  std::cout << "kumi " << kumi::version.major << '.' << kumi::version.minor << ", " << kumi::codename << "\n";
}
//! [snippet]
