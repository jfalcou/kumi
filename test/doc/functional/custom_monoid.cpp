//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>
#include <limits>

struct maximum
{
  static constexpr int identity = std::numeric_limits<int>::min();

  constexpr int operator()(int a, int b) const { return a < b ? b : a; }
};

static_assert(kumi::concepts::monoid<maximum>);

int main()
{
  std::cout << kumi::reduce(maximum{}, kumi::tuple{3, 9, 4}) << " " << kumi::reduce(maximum{}, kumi::tuple{}) << "\n";
}
//! [snippet]
