//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Invalid tile size

int main()
{
  auto t = kumi::tuple{1, 2, 3};
  auto r = kumi::tiles<4, 1>(t);
  return kumi::size_v<decltype(r)>;
}
