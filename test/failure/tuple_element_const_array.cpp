//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>
#include <tuple>

// build error: [KUMI] - Array index must be in range

int main()
{
  std::tuple_element_t<2, kumi::array<int, 2> const> v{};
  return v;
}
