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

template<kumi::concepts::product_type T>
void check_contains(T const&)
{
  if constexpr(kumi::contains_only(T{}, "value"_id, "active"_id))
    std::cout << "Correct product_type\n";
  else
    std::cout << "Incorrect product type\n";
}

int main()
{
  check_contains( kumi::record{"value"_id = 9  });
  check_contains( kumi::record{"malus"_id = 6.5, "value"_id = 17} );
  check_contains( kumi::record{"active"_id = std::bool_constant<true>{}     });
  check_contains( kumi::record{"active"_id = std::bool_constant<true>{}, "value"_id = 17} );
  check_contains( kumi::record{"active"_id = std::bool_constant<true>{}, "value"_id = 17, "other"_id = false});
}
//! [snippet]
