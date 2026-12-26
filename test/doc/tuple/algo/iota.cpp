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
  std::cout << kumi::iota<10>(3.57f) << "\n";

  // kumi::as selects the product type of the result
  std::cout << kumi::iota<3>(3.57f, kumi::as<kumi::tuple<>>{}) << "\n";
}
//! [snippet]
