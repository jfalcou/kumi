//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <compare>

namespace kumi
{
  //! @ingroup kumi_configuration
  //! @brief Library version number
  //!
  //! Two versions compare by their major numbers, then by their minor numbers. A version is an
  //! aggregate, built as `{major, minor}`.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <kumi/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/version.cpp,snippet}
  struct version_type
  {
    //! The major number
    int major;

    //! The minor number
    int minor;

    //! @brief Compares two versions, the major numbers first
    friend constexpr auto operator<=>(version_type, version_type) = default;
  };

  //====================================================================================================================
  //! @defgroup kumi_version kumi::version
  //! @ingroup kumi_configuration
  //! @brief The library's major and minor version numbers
  //====================================================================================================================
  //! @ingroup kumi_version
  //!
  //! The library version that this header belongs to.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <kumi/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/version.cpp,snippet}
  inline constexpr version_type version{5, 0};

  //====================================================================================================================
  //! @defgroup kumi_codename kumi::codename
  //! @ingroup kumi_configuration
  //! @brief The library release name
  //====================================================================================================================
  //! @ingroup kumi_codename
  //!
  //! The name of the release this header was built from.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <kumi/version.hpp>
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/version.cpp,snippet}
  inline constexpr char const* codename = "Gorgeous Garnet";
}
