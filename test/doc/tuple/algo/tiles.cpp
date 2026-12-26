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
  auto t = kumi::tuple{1, 'y', 3.f, short{55}, -8, 66., 7u};

  auto w = kumi::tiles<2,3>(t); 
  std::cout << "  Standard Tiles" << "\n";
  std::cout << w << "\n";

  kumi::for_each([&](auto tile)
  {
    get<0>(tile)++;
  },w);
  std::cout << t << "\n";

  auto w2 = kumi::tiles<2,3>(kumi::to_ref(t)); 
  std::cout << "  Tiles with references " << "\n";
  std::cout << w2 << "\n";

  kumi::for_each([&](auto tile)
  {
    get<0>(tile)++;
  },w2);
  std::cout << t << "\n";   
}
//! [snippet]
