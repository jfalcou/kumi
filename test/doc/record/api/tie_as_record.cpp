//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

using namespace kumi::literals;

auto generate()
{
  return kumi::record{"i"_id = 1,"d"_id = 2.3,"f"_id = 4.56f};
}

int main()
{
  int    i;
  double d;
  float  f;

  kumi::tie_as_record<"i"_id, "d"_id, "f"_id>( i,d,f ) = generate();

  std::cout << i << " " << d << " " << f << "\n";
}
//! [snippet]
