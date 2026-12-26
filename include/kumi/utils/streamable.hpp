//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#ifdef KUMI_DOXYGEN_INVOKED
//======================================================================================================================
//! @defgroup kumi_as_streamable as_streamable
//! @ingroup kumi_utility
//! @brief Provides an extension point to output types with no stream operator defined.
//======================================================================================================================
/**
  @ingroup kumi_as_streamable

  This function is found by Argument Dependent Lookup for user-defined types, and does not exist in the kumi namespace.

  The stream operators of product types and of kumi::field call it on an element whose type has no stream operator.
  An element whose type has neither is displayed as kumi::unknown.

  @param    e The value of the element to output.
  @return   A value that can be passed to an output stream.

  ## Example:
  @godbolt{doc/infra/as_streamable.cpp,snippet}
**/
//======================================================================================================================
auto as_streamable(auto e);

//======================================================================================================================
//! @defgroup kumi_to_str to_str
//! @ingroup kumi_utility
//! @brief Provides an extension point to define the textual representation of an identifier.
//======================================================================================================================
/**
  @ingroup kumi_to_str

  This function is found by Argument Dependent Lookup for user-defined types, and does not exist in the kumi namespace.

  The representation is the label of the identifier, displayed with its field and used to access the field by name.
  An identifier without this function is represented by the name of its type.

  A call to this function must be a constant expression. Otherwise, a kumi::field with this identifier does not compile.

  @param    e The identifier to represent.
  @return   A kumi::str representing the identifier

  ## Example:
  @godbolt{doc/infra/to_str.cpp,snippet}
**/
//======================================================================================================================
constexpr auto to_str(auto const& e);
#endif

namespace kumi::_
{
  template<typename T> auto make_streamable(T const& e)
  {
    if constexpr (requires(std::ostream& os) { os << e; }) return e;
    else if constexpr (requires { as_streamable(e); }) return as_streamable(e);
    else return kumi::unknown{};
  }

  template<kumi::_::valid_label T> consteval kumi::_::str_like auto make_str(T const& t)
  {
    if constexpr (requires { to_str(t); }) return to_str(t);
    else return kumi::typer<std::remove_cvref_t<T>>();
  }
}
