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
  auto t = [](auto p){ return 42.63 + p; };
  std::cout << kumi::generate<7>(t) << "\n";

  // kumi::as selects the product type of the result
  std::cout << kumi::generate<3>(t, kumi::as<kumi::tuple<>>{}) << "\n";
}
//! [snippet]
