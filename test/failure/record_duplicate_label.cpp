//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: Duplicate label in record definition

using namespace kumi::literals;

struct other_x : kumi::identifier<other_x>
{
  using kumi::identifier<other_x>::operator=;

  friend constexpr auto to_str(other_x) { return kumi::str{"x"}; }
};

inline constexpr other_x x2{};

int main()
{
  auto r = kumi::record{"x"_id = 1, x2 = 2};
  return sizeof(r);
}
