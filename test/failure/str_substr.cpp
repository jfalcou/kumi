//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: Out of range

int main()
{
  constexpr kumi::str s{"abc"};
  auto r = s.substr(kumi::index<4>);
  return static_cast<int>(r.size());
}
