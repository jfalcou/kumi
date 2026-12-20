//======================================================================================================================
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  //====================================================================================================================
  //! @defgroup kumi_elementwise Element-wise operators
  //! @brief    Free operators applying a binary operation element-wise to two product types, a compound assignment
  //!           in place on the first one, or a unary one to a single product type
  //!
  //! The `kumi::elementwise` namespace provides the `+`, `-`, `*`, `/`, `%`, `<<`, `>>`, `&`, `|`, `^`, `&&` and
  //! `||` binary operators, the `+`, `-`, `~` and `!` unary ones, and the compound assignment forms of
  //! `+ - * / % << >> & | ^`. Each operator applies the underlying C++ operation on every pair of elements, paired by
  //! index for product types and by label for records, and rebuilds a product type with the layout — and, for
  //! records, the field order — of the first operand. The compound
  //! assignment forms instead apply in place to the first operand and return a reference to it.
  //!
  //! Operators are only visible after `using namespace kumi::elementwise;` and do not pollute `namespace kumi`.
  //!
  //! An operator does not participate in overload resolution if:
  //! - the operands are not product types of the same size and semantic (records must carry the same field names);
  //! - an element does not support the underlying operation, as in `tuple<double> % tuple<double>`.
  //!
  //! The result element type follows the usual arithmetic conversions of the underlying operation, and the
  //! resulting product type is the one kumi::builder produces for the first operand, exactly as kumi::map would.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <kumi/kumi.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/tuple/api/elementwise.cpp}
  //====================================================================================================================
}

#include <kumi/operator/binop.hpp>
#include <kumi/operator/unop.hpp>
#include <kumi/operator/compound.hpp>
