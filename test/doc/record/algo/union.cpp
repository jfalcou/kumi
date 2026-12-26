//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

using namespace kumi::literals;

int main()
{
  auto r = kumi::record{"a"_id = 1, "b"_id = 2.f, "c"_id = 3, "d"_id = 'x'};
  // left_union keeps all elements of t, plus elements of u whose types aren't in t
  auto result = kumi::left_union(r, kumi::record{"x"_id = 2.f, "y"_id = 'x', "z"_id = 4.0});
  // right_union keeps the elements of t whose types aren't in u, plus all elements of u
  auto right = kumi::right_union(r, kumi::record{"x"_id = 2.f, "y"_id = 'x', "z"_id = 4.0});

  std::cout << result << "\n";
  std::cout << right << "\n";
}
//! [snippet]
