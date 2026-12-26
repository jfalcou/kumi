//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Index out of bounds

int main()
{
  auto t = kumi::tuple{1, 2, 3};
  auto r = kumi::reorder<2, 3>(t);
  return kumi::size_v<decltype(r)>;
}
