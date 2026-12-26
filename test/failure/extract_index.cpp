//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Invalid index

int main()
{
  auto t = kumi::tuple{1, 2, 3};
  auto s = kumi::extract(t, kumi::index<4>);
  return kumi::size_v<decltype(s)>;
}
