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
  namespace _
  {
    struct reindex_case_t
    {
      template<typename T, template<auto> class C, auto Old, auto P>
      KUMI_HIDDEN_ABI constexpr auto operator()(T&& t, C<Old>, kumi::projection_map<P>) const
      {
        if constexpr (kumi::concepts::projection_map<decltype(P)>) return C<P>{}(KUMI_FWD(t));
        else
        {
          static_assert(requires { get<P>(kumi::declval<T>()); }, "[KUMI] - Invalid projection for input type");
          return get<P>(KUMI_FWD(t));
        }
      }
    };

    KUMI_VARIABLE_ABI constexpr reindex_case_t reindex_case{};

    template<typename T, typename S, auto... E>
    KUMI_HIDDEN_ABI constexpr auto reindex_(T&& t, S self, kumi::projection_map<E...>)
    {
      return kumi::_::make_as<T>{}(kumi::_::reindex_case(KUMI_FWD(t), self, kumi::projection_map<E>{})...);
    }
  }

  template<std::size_t... Idx> struct reorder_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      static_assert(((Idx < kumi::size_v<T>) && ...), "[KUMI] - Index out of bounds");
      return kumi::_::builder(KUMI_FWD(t), std::index_sequence<Idx...>{});
    }
  };

  template<kumi::concepts::identifier auto... Name> struct reorder_fields_t
  {
    template<kumi::concepts::product_type Tuple> [[nodiscard]] KUMI_ABI constexpr auto operator()(Tuple&& t) const
    {
      static_assert((requires { get<Name>(kumi::declval<Tuple>()); } && ...),
                    "[KUMI] - Identifier not present in input type");
      return kumi::_::make_as<Tuple>{}(Name = get<Name>(KUMI_FWD(t))...);
    }
  };

  template<kumi::concepts::projection_map auto Projections> struct reindex_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      using proj_t = std::remove_cvref_t<decltype(Projections)>;
      if constexpr (kumi::concepts::empty_product_type<T>) return kumi::_::make_as<T>{}();
      else if constexpr (proj_t::size() == 0) return kumi::_::make_as<T>{}();
      else return kumi::_::reindex_(KUMI_FWD(t), (*this), Projections);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_reorder kumi::reorder
  //! @ingroup kumi_index_projections
  //! @brief Callable object reordering elements of a product type
  //====================================================================================================================
  /**
    @ingroup kumi_reorder

    @var reorder

    This function will issue a compile time error if any Idx is outside [0, size_v<T>[.

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note The number of indexes may be lesser or greater than the size of `t`, and an index may appear several times,
          except on a record, where a repeated index fails to compile since a record holds each label once.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<std::size_t...Idx, concepts::product_type T>
        constexpr auto reorder(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Idx` Index of elements to reorder

    @subgroupheader{Parameters}

      - `t`: Product Type to reorder

    @subgroupheader{Return value}

      - A product type with the type of `t` with elements equal to get<Idx>(t) for each given index.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reorder.hpp reorder_t

    `kumi::result::reorder_t` and its trait `kumi::result::reorder` give the return type of kumi::reorder.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/reorder.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/reorder.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/reorder.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<std::size_t... I> inline constexpr reorder_t<I...> reorder{};

  //====================================================================================================================
  //! @defgroup kumi_reorder_fields kumi::reorder_fields
  //! @ingroup kumi_index_projections
  //! @brief Callable object reordering elements of a Record Type
  //====================================================================================================================
  /**
    @ingroup kumi_reorder_fields

    @var reorder_fields

    This function will issue a compile time error if the identifiers are not in `t`

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note The number of identifiers may be lesser or greater than the size of `t`. An identifier may appear several
          times on a kumi::tuple of fields, and a repeated identifier fails to compile on a record, since a record
          holds each label once.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<concepts::identifier auto...Ids, concepts::product_type T>
        constexpr auto reorder_fields(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Ids` Identifiers of the elements to reorder

    @subgroupheader{Parameters}

      - `t`: Product Type to reorder

    @subgroupheader{Return value}

      - A product type with the type of `t` with elements equal to get<Ids>(t) for each given identifier.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reorder.hpp reorder_fields_t

    `kumi::result::reorder_fields_t` and its trait `kumi::result::reorder_fields` give the return type of
    kumi::reorder_fields.

    @groupheader{Example}

    @godbolt{doc/record/algo/reorder_fields.cpp}
  **/
  //====================================================================================================================
  template<kumi::concepts::identifier auto... Name> inline constexpr reorder_fields_t<Name...> reorder_fields{};

  //====================================================================================================================
  //! @defgroup kumi_reindex kumi::reindex
  //! @ingroup kumi_restructurings
  //! @brief Callable object reindex elements of a Product Type
  //====================================================================================================================
  /**
    @ingroup kumi_reindex

    @var reindex

    This function will issue a compile time error if one of the identifiers is not in `t` or
    if any index is outside [0, size_v<T>[ at any given level of the input type.

    On record types, this function operates on elements as if they were ordered. The considered order is the order
    of declaration.

    @note Nothing prevents the number of reordered names from being lesser or greater than the size of t or
          from appearing multiple times if it is applied on a named tuple.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<concepts::projection_map auto Projections, concepts::product_type T>
        constexpr auto reindex(T && t);
      }
    @endcode

    @subgroupheader{Template Parameters}

      - `Projections`: kumi::projection_map of the indexes or identifiers to select, a nested map building a nested
        product type

    @subgroupheader{Parameters}

      - `t`: Product Type to reorder

    @subgroupheader{Return value}

      - A potentially nested product type corresponding to recursive applications of reorder. Its kind follows the
        [power type](@ref kumi_power_type) rule.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/reorder.hpp reindex_t

    `kumi::result::reindex_t` and its trait `kumi::result::reindex` give the return type of kumi::reindex.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/reindex.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/reindex.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/reindex.cpp}

    @tab_end
  **/
  //====================================================================================================================
  template<kumi::concepts::projection_map auto Projections> inline constexpr reindex_t<Projections> reindex{};

  namespace result
  {
    //! [reorder_t]
    template<kumi::concepts::product_type T, std::size_t... Idx>
    using reorder_t = decltype(kumi::reorder<Idx...>(kumi::declval<T>()));

    template<kumi::concepts::product_type T, std::size_t... Idx> struct reorder
    {
      using type = kumi::result::reorder_t<T, Idx...>;
    };

    //! [reorder_t]

    //! [reorder_fields_t]
    template<kumi::concepts::product_type Tuple, kumi::concepts::identifier auto... Name>
    using reorder_fields_t = decltype(kumi::reorder_fields<Name...>(kumi::declval<Tuple>()));

    template<kumi::concepts::product_type Tuple, kumi::concepts::identifier auto... Name> struct reorder_fields
    {
      using type = kumi::result::reorder_fields_t<Tuple, Name...>;
    };

    //! [reorder_fields_t]

    //! [reindex_t]
    template<kumi::concepts::product_type T, kumi::concepts::projection_map auto Indexes>
    using reindex_t = decltype(kumi::reindex<Indexes>(kumi::declval<T>()));

    template<kumi::concepts::product_type T, kumi::concepts::projection_map auto Indexes> struct reindex
    {
      using type = kumi::result::reindex_t<T, Indexes>;
    };

    //! [reindex_t]
  }
}
