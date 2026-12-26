//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>
#include <tuple>

// build error: [KUMI] - Tuple index must be in range

int main()
{
  std::tuple_element_t<1, kumi::tuple<int>> v{};
  return v;
}
