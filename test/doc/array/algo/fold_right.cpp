//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>
#include <vector>

int main()
{
  auto t = kumi::array{2, 1, 55, 4};

  auto output  = kumi::fold_right( [](auto m, auto a) { a.push_back(m); return a; }
                                 , t
                                 , std::vector<int>{}
                                 );

  for(auto s : output) std::cout << s << " ";
  std::cout << "\n";

  auto u = kumi::array{1, 3, 2, 4, 0, 5, 9, 6, 7};
  std::cout << kumi::fold_right( [](auto e, auto acc)
                                 {
                                     std::cout << '(' << acc << ',' << e << ")\n";
                                     return (e < acc) ? e : acc;
                                 }
                               , u
                               )
            << "\n";
}
//! [snippet]
