//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

struct point3
{
  int x;
  int y;
  int z;
};

int main()
{
  kumi::array<int, 3> a = { 1, 2, 3 };
  auto p = kumi::from_array<point3>( a );

  std::cout << p.x << ' ' << p.y << ' ' << p.z << "\n";
}
//! [snippet]
