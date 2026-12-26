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
  std::cout << kumi::fill<7>(42.63) << "\n";

  // kumi::as selects the product type of the result
  std::cout << kumi::fill<3>(42.63, kumi::as<kumi::tuple<>>{}) << "\n";
}
//! [snippet]
