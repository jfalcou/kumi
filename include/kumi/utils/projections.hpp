//======================================================================================================================
/*
  SPDX-FileCopyrightText: KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

namespace kumi
{
  namespace _
  {
    template<std::size_t I, typename T>
    extern std::size_t value_at; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<std::size_t I, auto Head, auto... Tail>
    inline constexpr auto value_at<I, kumi::projection_map<Head, Tail...>> =
      kumi::_::value_at<I - 1, kumi::projection_map<Tail...>>;

    template<std::size_t I, auto... Vs>
    inline constexpr auto value_at<I, kumi::projection_map<Vs...> const> =
      kumi::_::value_at<I, kumi::projection_map<Vs...>>;

    template<auto Head, auto... Tail> inline constexpr auto value_at<0, kumi::projection_map<Head, Tail...>> = Head;
  }

  //====================================================================================================================
  /**
    @ingroup kumi_utility
    @class   projection_map
    @brief   A stateless, compile-time schema for product type transformation.

    kumi::projection_map reifies the act of indexing or member access into a first-class
    type-level entity. It defines a sequence of accessors (projections) that can be applied
    to any kumi::product_type to extract, reorder, or reshape its components.

    Because it is a "Meta-Product Type" (a product of accessors), it allows for complex
    data manipulations (like zipping or partitioning) to be expressed as a single
    Non-Type Template Parameter (NTTP).

    @note This type is stateless and carries zero runtime data.
    @tparam V A pack of elements modeling kumi::concepts::projection.

    ## Examples:
    @godbolt{doc/infra/projections.cpp,snippet}
  **/
  //====================================================================================================================
  template<auto... V> struct projection_map
  {
    static_assert((kumi::concepts::projection<decltype(V)> && ...), "Invalid projections in projection_map definition");

    static constexpr bool is_projection_map = true;

    consteval projection_map() noexcept = default;

    consteval explicit projection_map(auto...) noexcept {}

    //==================================================================================================================
    /**
      @name Properties
      @{
    **/
    //==================================================================================================================

    /// Returns the number of elements in a kumi::projection_map
    [[nodiscard]] static consteval auto size() noexcept { return sizeof...(V); }

    /// Returns `true` if a kumi::projection_map contains 0 elements
    [[nodiscard]] static consteval bool empty() noexcept { return sizeof...(V) == 0; }

    //==================================================================================================================
    //! @}
    //==================================================================================================================

    //==================================================================================================================
    /**
      @name Accessors
      @{
    **/
    //==================================================================================================================
    template<std::size_t I>
    requires(I < sizeof...(V))
    constexpr decltype(auto) operator[]([[maybe_unused]] kumi::index_t<I> i) const noexcept
    {
      return kumi::_::value_at<I, projection_map>;
    }

    //==================================================================================================================
    /**
      @brief Extracts the Ith element from a kumi::projection_map

      @note Does not participate in overload resolution if `I` is not in [0, sizeof...(V)).
      @tparam  I Compile-time index of the element to access
      @return A copy of the value of the selected element of current projection_map.
    **/
    //==================================================================================================================
    template<std::size_t I>
    requires(I < sizeof...(V))
    [[nodiscard]] friend constexpr decltype(auto) get(projection_map const& pm) noexcept
    {
      return pm[kumi::index<I>];
    }

    //==================================================================================================================
    //! @}
    //==================================================================================================================
    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
                                                         projection_map const&) noexcept
    {
      std::size_t p = 0;
      os << '[';
      ((os << V << (++p < sizeof...(V) ? ", " : "")), ...);
      os << ']';
      return os;
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_projection_map kumi::projection_map
  //! @ingroup kumi_utility
  //! @brief kumi::projection_map deduction guide
  //====================================================================================================================
  /**
    @ingroup kumi_projection_map
    @tparam Ts  Type lists to build the projections with.
  **/
  //====================================================================================================================
  template<kumi::concepts::projection... Ts> projection_map(Ts...) -> projection_map<Ts{}...>;

  //====================================================================================================================
  //! @defgroup kumi_indexes kumi::indexes
  //! @ingroup kumi_utility
  //! @brief Creates a kumi::projection_map object, deducing the target type from the types of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_indexes

    @note The arguments should model kumi::index

    @tparam Ts	Zero or more indexes to construct the projection from.
    @return A kumi::projection_map constructed from the ts

    ## Examples:
    @godbolt{doc/infra/projections.cpp,snippet}
  **/
  //====================================================================================================================
  template<kumi::concepts::index... Ts> [[nodiscard]] consteval auto indexes(Ts...) noexcept
  {
    return kumi::projection_map<Ts{}...>{};
  }

  //====================================================================================================================
  //! @defgroup kumi_make_indexes kumi::make_indexes
  //! @ingroup kumi_utility
  //! @brief Creates a kumi::projection_map object, deducing the target type from the types of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_make_indexes

    @note The arguments should model kumi::index

    @tparam vs	Zero or more values convertible to size_t to construct the projection from.
    @return A kumi::projection_map constructed from the vs

    ## Examples:
    @godbolt{doc/infra/projections.cpp,snippet}
  **/
  //====================================================================================================================
  template<std::convertible_to<std::size_t> auto... vs> [[nodiscard]] consteval auto make_indexes() noexcept
  {
    return kumi::projection_map<kumi::index<vs>...>{};
  }

  //====================================================================================================================
  //! @defgroup kumi_identifiers kumi::identifiers
  //! @ingroup kumi_utility
  //! @brief Creates a kumi::projection_map object, deducing the target type from the types of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_identifiers

    @note The arguments should model kumi::identifier

    @tparam Ts	Zero or more identifiers to construct the projection from.
    @return A kumi::projection_map constructed from the ts

    ## Examples:
    @godbolt{doc/infra/projections.cpp,snippet}
  **/
  //====================================================================================================================
  template<kumi::concepts::identifier... Ts>
  requires(kumi::all_uniques_v<Ts...>)
  [[nodiscard]] consteval auto identifiers(Ts...) noexcept
  {
    return kumi::projection_map<Ts{}...>{};
  }
}
