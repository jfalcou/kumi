//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>

// build error: User defined to_str(...) function is not constexpr

struct runtime_id : kumi::identifier<runtime_id>
{
  using kumi::identifier<runtime_id>::operator=;

  friend auto to_str(runtime_id) { return kumi::str{"runtime"}; }
};

inline constexpr runtime_id runtime{};

int main()
{
  auto f = (runtime = 1);
  return sizeof(f);
}
