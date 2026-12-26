//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: Element that is not a field in record definition

using namespace kumi::literals;

int main()
{
  auto r = kumi::record{"x"_id = 1, 2};
  return sizeof(r);
}
