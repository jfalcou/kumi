//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! @defgroup kumi_tuple_related Tuple Types and associated Functions
//! @brief Definitions of kumi::tuple and associated functions

//! @defgroup kumi_record_related Record Types and associated Functions
//! @brief Definitions of kumi::record and associated functions

//! @defgroup kumi_array_related Power Types and associated Functions
//! @brief Definitions of kumi::array and associated functions

//! @defgroup kumi_algorithm Algorithms
//! @brief Algorithms for manipulating product types
//!
//! Each algorithm is a callable object: an `inline constexpr` variable whose class type has a call operator performing
//! the algorithm, such as `kumi::reduce` of type `kumi::reduce_t`. Unlike a function template, a callable object can be
//! passed to another function as it is.
//!
//! An algorithm builds its result with the [builder](@ref kumi::builder) of its input, so that the kind of the result
//! follows the [power type](@ref kumi_power_type) rule.
//!
//! `kumi::result::reduce_t` gives the result type of kumi::reduce, and each algorithm has such an alias. The two names
//! differ only in their namespace: `kumi::reduce_t` is the type of the callable object, and `kumi::result::reduce_t`
//! its result type.

//! @defgroup kumi_transforms Transformations
//! @ingroup kumi_algorithm
//! @brief Algorithms applying transformations to product types

//! @defgroup kumi_generic_transforms Element-wise Transformations
//! @ingroup kumi_transforms
//! @brief Algorithms applying a callable to the elements of any product type

//! @defgroup kumi_tuple_transforms Index-wise Transformations
//! @ingroup kumi_transforms
//! @brief Algorithms passing the index of each element to the callable, on product types other than records

//! @defgroup kumi_record_transforms Field-wise Transformations
//! @ingroup kumi_transforms
//! @brief Algorithms passing the name of each field to the callable, on record types

//! @defgroup kumi_projections Projections
//! @ingroup kumi_algorithm
//! @brief Algorithms returning components of a product type, selected, repeated, or reordered

//! @defgroup kumi_index_projections Index-wise Projections
//! @ingroup kumi_projections
//! @brief Algorithms selecting components by their position

//! @defgroup kumi_type_projections Type-wise Projections
//! @ingroup kumi_projections
//! @brief Algorithms selecting components by a predicate on their type or by the uniqueness of their type

//! @defgroup kumi_restructurings Restructurings
//! @ingroup kumi_algorithm
//! @brief Algorithms regrouping the components of product types across levels

//! @defgroup kumi_queries Queries
//! @ingroup kumi_algorithm
//! @brief Algorithms querying properties from product types

//! @defgroup kumi_generators Generators
//! @ingroup kumi_algorithm
//! @brief Algorithms building product types from values that no input product type contains

//! @defgroup kumi_reductions Generalized Reductions
//! @ingroup kumi_algorithm
//! @brief Algorithms performing reductions over product types

//! @defgroup kumi_traits Traits
//! @brief Traits and extension points for product types

//! @defgroup kumi_generic_traits Generic Traits
//! @ingroup kumi_traits
//! @brief Traits and extension points for any product type

//! @defgroup kumi_record_traits Record Related Traits
//! @ingroup kumi_traits
//! @brief Traits and extension points for kumi::record

//! @defgroup kumi_utility Utility Types and Functions
//! @brief Types and functions to adapt, build, name, index, and introspect product types

//! @defgroup kumi_functional Functional Helpers
//! @brief Utilities to manipulate functions and types in a functional way

//! @defgroup kumi_elementwise Element-wise operators
//! @brief Free operators applying unary, binary, and compound assignment operations element-wise to product types
//!
//! The `kumi::elementwise` namespace provides:
//! - the unary operators `+`, `-`, `~`, and `!`.
//! - the binary operators `+`, `-`, `*`, `/`, `%`, `<<`, `>>`, `&`, `|`, `^`, `&&`, and `||`.
//! - the compound assignment forms of `+`, `-`, `*`, `/`, `%`, `<<`, `>>`, `&`, `|`, and `^`.
//!
//! Each operator applies the underlying C++ operation to every element or pair of elements and rebuilds a product type
//! with the layout of the first operand. For records, the result also has the field names of the first operand. The
//! compound assignment forms instead apply in place to the first operand and return a reference to it.
//!
//! Operators are only visible after `using namespace kumi::elementwise;` and do not pollute `namespace kumi`.
//!
//! An operator does not participate in overload resolution if:
//! - the operands are not product types of the same size.
//! - only one operand is a record, or the operands are records with different field names.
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
//! @godbolt{doc/tuple/api/elementwise.cpp,snippet}

//! @defgroup kumi_configuration Configuration
//! @brief Values that describe the library build
