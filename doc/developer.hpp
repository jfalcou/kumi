//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//! @defgroup kumi_developer Implementation Helpers
//! @brief Macros and helpers that a contributor uses in the **KUMI** implementation
//!
//! `KUMI_ABI` declares a public function, and `KUMI_HIDDEN_ABI` an implementation function. Under g++ and MSVC, both
//! macros force the inlining of the function, except in a build that defines `KUMI_DEBUG`. Neither macro is part of the
//! user-level API.
