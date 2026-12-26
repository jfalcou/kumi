//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>

int main()
{
  using namespace kumi::literals;

  auto t = kumi::record{ "a"_id = 1, "b"_id = 2.3, "c"_id = 0.43f };

  kumi::for_each( [](auto& m) { m *= 10; }
                , t
                );

  std::cout << t << "\n";
}
//! [snippet]
