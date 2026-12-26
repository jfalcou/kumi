//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>
#include <tuple>

// build error: [KUMI] - Record index must be in range

using namespace kumi::literals;

int main()
{
  using record_t = decltype(kumi::record{"x"_id = 1});
  std::tuple_element_t<1, record_t> v{};
  return sizeof(v);
}
