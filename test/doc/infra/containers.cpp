//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <kumi/kumi.hpp>
#include <iostream>
#include <array>
#include <span>
#include <vector>

static_assert(kumi::concepts::static_container<std::array<int,10>>);
static_assert(kumi::concepts::product_type<std::array<int,10>>);

static_assert(kumi::concepts::static_container<std::span<int,10>>);
static_assert(!kumi::concepts::product_type<std::span<int,10>>);

static_assert(!kumi::concepts::static_container<std::span<int>>);
static_assert(!kumi::concepts::static_container<std::vector<int>>);

int main()
{
  auto data = std::array{1,2,3,4,5,6,7,8,9,10};
  kumi::for_each([](auto elt){ std::cout << elt << ", "; }, data);
  std::cout << "\n";
    
  auto my_span = std::span(data);
  kumi::for_each([](auto elt){ std::cout << elt << ", "; }, kumi::to_tuple(my_span));
}
//! [snippet]
