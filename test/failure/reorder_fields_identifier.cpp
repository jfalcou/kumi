//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: [KUMI] - Identifier not present in input type

using namespace kumi::literals;

int main()
{
  auto r = kumi::record{"x"_id = 1, "y"_id = 2};
  auto s = kumi::reorder_fields<"z"_id>(r);
  return kumi::size_v<decltype(s)>;
}
