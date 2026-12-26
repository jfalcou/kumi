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
  auto t1 = kumi::tuple{2.,5,short{3},'\4'};
  auto t2 = kumi::tuple{2,1,short{55},' '};

  auto times_two = [&](auto e){ return 2*e; };
  std::cout << kumi::map_reduce(times_two, kumi::function::multiplies, t1) << "\n";

  auto is_pair = [&](auto e){ return e%2==0; };
  std::cout << kumi::map_reduce(is_pair, kumi::function::plus, t2)        << "\n";
}
//! [snippet]
