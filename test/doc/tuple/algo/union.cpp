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
  // left_union keeps all elements of t, plus elements of u whose types aren't in t
  auto result = kumi::left_union(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0});
  // right_union keeps the elements of t whose types aren't in u, plus all elements of u
  auto right = kumi::right_union(kumi::tuple{1, 'x'}, kumi::tuple{1, 2.f, 'x', 4.0});

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
