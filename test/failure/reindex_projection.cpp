//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Invalid projection for input type

using namespace kumi::literals;

int main()
{
  auto t = kumi::tuple{1, 2, 3};
  auto r = kumi::reindex<kumi::indexes(0_c, 3_c)>(t);
  return kumi::size_v<decltype(r)>;
}
