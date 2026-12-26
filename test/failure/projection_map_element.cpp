//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: Invalid projections in projection_map definition

int main()
{
  kumi::projection_map<1.5> p{};
  return sizeof(p);
}
