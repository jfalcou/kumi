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
  using namespace kumi::literals;

  auto field = ( "x"_id = 1 ); 
  int standard = { 12 };

  std::cout << field << "\n";
  std::cout << kumi::identifier_of<decltype(field)>() << "\n";
  
  std::cout << standard << "\n";
  std::cout << kumi::identifier_of<decltype(standard)>() << "\n";
}
//! [snippet]
