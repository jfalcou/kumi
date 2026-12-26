//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include <kumi/kumi.hpp>
#include <iostream>

int main()
{
  //! [minus]
  std::cout << kumi::function::minus(5, 2) << " "
            << kumi::map(kumi::function::minus, kumi::tuple{5, 7.5}, kumi::tuple{2, 0.5}) << "\n";
  //! [minus]

  //! [divides]
  std::cout << kumi::function::divides(7, 2) << " "
            << kumi::map(kumi::function::divides, kumi::tuple{9, 7.5}, kumi::tuple{2, 2}) << "\n";
  //! [divides]

  //! [modulus]
  std::cout << kumi::function::modulus(7, 4) << " "
            << kumi::map(kumi::function::modulus, kumi::tuple{17, 9}, kumi::tuple{5, 4}) << "\n";
  //! [modulus]

  //! [shift_left]
  std::cout << kumi::function::shift_left(1, 4) << " "
            << kumi::map(kumi::function::shift_left, kumi::tuple{1, 3}, kumi::tuple{2, 3}) << "\n";
  //! [shift_left]

  //! [shift_right]
  std::cout << kumi::function::shift_right(16, 2) << " "
            << kumi::map(kumi::function::shift_right, kumi::tuple{40, 9}, kumi::tuple{3, 1}) << "\n";
  //! [shift_right]

  //! [negate]
  std::cout << kumi::function::negate(3) << " " << kumi::map(kumi::function::negate, kumi::tuple{2, -0.5}) << "\n";
  //! [negate]

  //! [unary_plus]
  std::cout << kumi::function::unary_plus('a') << " " << kumi::map(kumi::function::unary_plus, kumi::tuple{'b', -2.5})
            << "\n";
  //! [unary_plus]

  //! [logical_not]
  std::cout << std::boolalpha << kumi::function::logical_not(true) << " "
            << kumi::map(kumi::function::logical_not, kumi::tuple{true, 0, 'a'}) << "\n";
  //! [logical_not]

  //! [bit_not]
  std::cout << kumi::function::bit_not(5) << " " << kumi::map(kumi::function::bit_not, kumi::tuple{0, 7}) << "\n";
  //! [bit_not]
}
