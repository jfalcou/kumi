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
  std::cout << std::boolalpha;

  //! [plus]
  std::cout << kumi::function::plus(2, 3) << " " << kumi::reduce(kumi::function::plus, kumi::tuple{1, 2, 3}) << " "
            << kumi::reduce(kumi::function::plus, kumi::tuple{}) << "\n";
  //! [plus]

  //! [multiplies]
  std::cout << kumi::function::multiplies(2, 3) << " "
            << kumi::reduce(kumi::function::multiplies, kumi::tuple{1, 2, 3, 4}) << " "
            << kumi::reduce(kumi::function::multiplies, kumi::tuple{}) << "\n";
  //! [multiplies]

  //! [bit_and]
  std::cout << kumi::function::bit_and(6, 3) << " " << kumi::reduce(kumi::function::bit_and, kumi::tuple{7, 6, 3})
            << "\n";
  //! [bit_and]

  //! [bit_or]
  std::cout << kumi::function::bit_or(6, 3) << " " << kumi::reduce(kumi::function::bit_or, kumi::tuple{1, 2, 4})
            << "\n";
  //! [bit_or]

  //! [bit_xor]
  std::cout << kumi::function::bit_xor(6, 3) << " " << kumi::reduce(kumi::function::bit_xor, kumi::tuple{1, 3, 7})
            << "\n";
  //! [bit_xor]

  //! [logical_and]
  std::cout << kumi::function::logical_and(true, false) << " "
            << kumi::reduce(kumi::function::logical_and, kumi::tuple{true, 1, 'a'}) << " "
            << kumi::reduce(kumi::function::logical_and, kumi::tuple{}) << "\n";
  //! [logical_and]

  //! [logical_or]
  std::cout << kumi::function::logical_or(true, false) << " "
            << kumi::reduce(kumi::function::logical_or, kumi::tuple{false, 0, nullptr}) << " "
            << kumi::reduce(kumi::function::logical_or, kumi::tuple{}) << "\n";
  //! [logical_or]
}
