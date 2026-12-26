//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Cannot transpose given product type

int main()
{
  auto t = kumi::tuple{kumi::tuple{1, 2}, kumi::tuple{3}};
  auto r = kumi::transpose(t);
  return kumi::size_v<decltype(r)>;
}
