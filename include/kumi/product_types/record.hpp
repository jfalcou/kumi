//======================================================================================================================
//! @file
/*
  KUMI - Compact Tuple Tools
  Copyright : KUMI Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <kumi/product_types/tuple.hpp>

namespace kumi
{
  namespace _
  {
    template<typename R, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto values_(R& r, std::index_sequence<I...>) noexcept
    {
      return kumi::tuple<kumi::stored_member_t<I, R&>...>{kumi::field_value_of(get<I>(r))...};
    }
  }

  //====================================================================================================================
  /**
    @class record
    @headerfile record.hpp <kumi/record.hpp>
    @ingroup kumi_record_related
    @brief Fixed-size collection of fields with distinct labels and possibly different types.

    kumi::record provides an aggregate based implementation of a record. It provides algorithms and
    functions designed to facilitate record's handling and transformations.

    kumi::record specializes `std::tuple_size` and `std::tuple_element`, and supports structured bindings, which give
    its fields. An access by label gives the value of a field, and an access by index gives the field itself, a
    kumi::field whose member `value` is that value.

    The comparison and the assignment of a kumi::record match its fields by
    [identifier](@ref kumi_nomenclature_identifier), whatever their order, while a kumi::tuple with fields matches them
    by position.

    @tparam Ts Sequence of fields stored inside kumi::record.

    @see @ref kumi_record_type

    ## Example:
    @include doc/record/api/introduction.cpp
  **/
  //====================================================================================================================
  template<typename... Ts> struct record
  {
    using is_record_type = void;
    using set_t = kumi::_::make_set_t<Ts...>;

    static constexpr bool is_homogeneous = false;

    set_t impl;

    //==================================================================================================================
    /**
      @name Accessors
      @{
    **/
    //==================================================================================================================

    //==================================================================================================================
    /**
      @brief Extracts the Ith field from a kumi::record

      @note   Does not participate in overload resolution if `I` is not in [0, sizeof...(Ts)).
      @param i Compile-time index of the field to access
      @return A reference to the selected field of current record.

      ## Example:
      @include doc/record/api/subscript.cpp
    **/
    //==================================================================================================================
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[]([[maybe_unused]] kumi::index_t<I> i) & noexcept
    requires(I < sizeof...(Ts))
    {
      using T = kumi::element_t<I, tuple<Ts...>>;
      return static_cast<T&>(impl);
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) && noexcept
    requires(I < sizeof...(Ts))
    {
      using T = kumi::element_t<I, tuple<Ts...>>;
      return static_cast<T&&>(static_cast<set_t&&>(impl));
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) const&& noexcept
    requires(I < sizeof...(Ts))
    {
      using T = kumi::element_t<I, tuple<Ts...>>;
      return static_cast<T const&&>(static_cast<set_t const&&>(impl));
    }

    /// @overload
    template<std::size_t I>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::index_t<I>) const& noexcept
    requires(I < sizeof...(Ts))
    {
      using T = kumi::element_t<I, tuple<Ts...>>;
      return static_cast<T const&>(impl);
    }

    //==================================================================================================================
    /**
      @brief Extracts the element with type T from a kumi::record

      @note Does not participate in overload resolution if `T` is not present in the record or if
            the record contains duplicate types

      @param type The type to access in the record
      @return A reference to the selected element of current record.

      ## Example:
      @include doc/record/api/typed_subscript.cpp
    **/
    //==================================================================================================================
    template<typename T>
    KUMI_ABI constexpr decltype(auto) operator[]([[maybe_unused]] kumi::as<T> type) & noexcept
    requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
             kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
    {
      return impl(std::type_identity<T>{});
    }

    /// @overload
    template<typename T>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::as<T>) && noexcept
    requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
             kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
    {
      return static_cast<set_t&&>(impl)(std::type_identity<T>{});
    }

    /// @overload
    template<typename T>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::as<T>) const&& noexcept
    requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
             kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
    {
      return static_cast<set_t const&&>(impl)(std::type_identity<T>{});
    }

    /// @overload
    template<typename T>
    KUMI_ABI constexpr decltype(auto) operator[](kumi::as<T>) const& noexcept
    requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
             kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
    {
      return impl(std::type_identity<T>{});
    }

    //==================================================================================================================
    /**
      @brief Extracts the element whose identifier matches Id from a kumi::record

      @note Does not participate in overload resolution if no field whose identifier matches Id is present in
            the record.
      @tparam Id Identifier of the element to access
      @return A reference to the selected element of current record.

      ## Example:
      @include doc/record/api/named_subscript.cpp
    **/
    //==================================================================================================================
    template<kumi::concepts::identifier Id>
    KUMI_ABI constexpr decltype(auto) operator[](Id const&) & noexcept
    requires(kumi::concepts::contains_identifier<Id, Ts...>)
    {
      return impl(kumi::_::tag_of_t<Id>{});
    }

    /// @overload
    template<kumi::concepts::identifier Id>
    KUMI_ABI constexpr decltype(auto) operator[](Id const&) && noexcept
    requires(kumi::concepts::contains_identifier<Id, Ts...>)
    {
      return static_cast<set_t&&>(impl)(kumi::_::tag_of_t<Id>{});
    }

    /// @overload
    template<kumi::concepts::identifier Id>
    KUMI_ABI constexpr decltype(auto) operator[](Id const&) const&& noexcept
    requires(kumi::concepts::contains_identifier<Id, Ts...>)
    {
      return static_cast<set_t const&&>(impl)(kumi::_::tag_of_t<Id>{});
    }

    /// @overload
    template<kumi::concepts::identifier Id>
    KUMI_ABI constexpr decltype(auto) operator[](Id const&) const& noexcept
    requires(kumi::concepts::contains_identifier<Id, Ts...>)
    {
      return impl(kumi::_::tag_of_t<Id>{});
    }

    //==================================================================================================================
    //! @}
    //==================================================================================================================

    //==================================================================================================================
    /**
      @name Properties
      @{
    **/
    //==================================================================================================================

    /// @brief Returns the number of elements in a kumi::record
    [[nodiscard]] KUMI_ABI static constexpr auto size() noexcept { return sizeof...(Ts); }

    /// @brief Returns `true` if a kumi::record contains 0 elements
    [[nodiscard]] KUMI_ABI static constexpr bool empty() noexcept { return sizeof...(Ts) == 0; }

    /// Returns the identifiers associated to the elements of a kumi::record
    [[nodiscard]] KUMI_ABI static constexpr auto identifiers() noexcept { return tuple{kumi::identifier_of<Ts>()...}; }

    /// Returns the labels associated to the elements of a kumi::record
    [[nodiscard]] KUMI_ABI static constexpr auto labels() noexcept { return tuple{kumi::label_of<Ts>()...}; }

    /// Returns references to the values of the elements in a kumi::record
    [[nodiscard]] KUMI_ABI constexpr auto values() noexcept
    {
      return kumi::_::values_(*this, std::make_index_sequence<sizeof...(Ts)>{});
    }

    /// @overload
    [[nodiscard]] KUMI_ABI constexpr auto values() const noexcept
    {
      return kumi::_::values_(*this, std::make_index_sequence<sizeof...(Ts)>{});
    }

    //==================================================================================================================
    //! @}
    //==================================================================================================================

    //==================================================================================================================
    /**
      @brief Replaces the content of the record with the content of another record.
      @param other kumi::record to copy or move from
      @return `*this`

      @note This function does not participate in overload resolution unless both records have the same identifiers
            and each value of `other` is assignable to the value of `*this` under the same identifier.
    **/
    //==================================================================================================================
    template<typename... Us>
    KUMI_ABI constexpr record& operator=(record<Us...> const& other)
      noexcept((std::is_nothrow_assignable_v<typename Ts::type&,
                                             std::remove_reference_t<kumi::field_of_t<Ts, record<Us...>>> const&> &&
                ...))
    requires(
      kumi::concepts::equivalent<record, record<Us...>> &&
      (std::is_assignable_v<typename Ts::type&, std::remove_reference_t<kumi::field_of_t<Ts, record<Us...>>> const&> &&
       ...))
    {
      ((get<kumi::identifier_of<Ts>()>(*this) = get<kumi::identifier_of<Ts>()>(KUMI_FWD(other))), ...);
      return *this;
    }

    /// @overload
    template<typename... Us>
    KUMI_ABI constexpr record& operator=(record<Us...>&& other)
      noexcept((std::is_nothrow_assignable_v<typename Ts::type&,
                                             std::remove_reference_t<kumi::field_of_t<Ts, record<Us...>>>&&> &&
                ...))
    requires(
      kumi::concepts::equivalent<record, record<Us...>> &&
      (std::is_assignable_v<typename Ts::type&, std::remove_reference_t<kumi::field_of_t<Ts, record<Us...>>>&&> && ...))
    {
      ((get<kumi::identifier_of<Ts>()>(*this) = get<kumi::identifier_of<Ts>()>(KUMI_FWD(other))), ...);
      return *this;
    }
  };

  //====================================================================================================================
  /**
    @related kumi::record
    @brief Swaps the fields of two kumi::record objects.
    @note Does not participate in overload resolution if a field is not swappable.
  **/
  //====================================================================================================================
  template<typename... Ts>
  KUMI_ABI constexpr void swap(record<Ts...>& a, record<Ts...>& b) // NOSONAR - S5018: an element may throw on swap
    noexcept((std::is_nothrow_swappable_v<kumi::_::type_of_t<Ts>> && ...))
  requires(sizeof...(Ts) > 0) && ((std::is_swappable_v<kumi::_::type_of_t<Ts>> && ...))
  {
    using std::swap;
    ((swap(get<kumi::identifier_of<Ts>()>(a), get<kumi::identifier_of<Ts>()>(b))), ...);
  }

  //==================================================================================================================
  /**
    @name Comparison operators
    @related kumi::record
    @{
  **/
  //==================================================================================================================

  /// @brief Compares a record with another for equality
  /// @return The conjunction of the `==` comparisons between the two values under each identifier, a `bool` when
  ///         each comparison gives a `bool`
  /// @note Does not participate in overload resolution unless both records have the same identifiers and the two values
  ///       under each identifier are comparable with `==`.
  template<typename... Ts, typename... Us>
  KUMI_ABI constexpr auto operator==(record<Ts...> const& self, record<Us...> const& other) noexcept
  requires(kumi::concepts::equality_comparable<record<Ts...>, record<Us...>>)
  {
    return ((get<kumi::identifier_of<Ts>()>(self) == get<kumi::identifier_of<Ts>()>(other)) && ...);
  }

  /// @brief Compares a record with another for inequality
  /// @return The negation of the result of `==`
  /// @note Does not participate in overload resolution unless both records have the same identifiers and the two values
  ///       under each identifier are comparable with `==`.
  template<typename... Ts, typename... Us>
  KUMI_ABI constexpr auto operator!=(record<Ts...> const& self, record<Us...> const& other) noexcept
  requires(kumi::concepts::equality_comparable<record<Ts...>, record<Us...>>)
  {
    return !(self == other);
  }

  //==================================================================================================================
  //! @}
  //==================================================================================================================

  //==================================================================================================================
  /**
    @related kumi::record
    @brief Inserts a kumi::record in an output stream

    Each field is written as its label in single quotes, a colon, and its value. The fields are separated by commas
    and enclosed in braces: `kumi::record{"a"_id = 1, "b"_id = 'x'}` prints `{ 'a' : 1, 'b' : x }`.
  **/
  //==================================================================================================================
  template<typename CharT, typename Traits, typename... Ts>
  std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, record<Ts...> const& t) noexcept
  {
    return kumi::_::print(os, t, '{', ',', '}', std::make_index_sequence<sizeof...(Ts) - 1>{});
  }

  template<> struct record<>
  {
    using is_record_type = void;
    static constexpr bool is_homogeneous = false;

    [[nodiscard]] KUMI_ABI static constexpr auto size() noexcept { return std::size_t{0}; }

    [[nodiscard]] KUMI_ABI static constexpr auto empty() noexcept { return true; }

    [[nodiscard]] KUMI_ABI static constexpr auto names() noexcept { return kumi::tuple{}; }

    [[nodiscard]] KUMI_ABI static constexpr auto values() noexcept { return kumi::tuple{}; }

    KUMI_ABI friend constexpr auto operator<=>(record<>, record<>) noexcept = default;

    KUMI_ABI friend constexpr void swap(record<>&, record<>&) noexcept {}

    template<typename T>
    [[nodiscard]] KUMI_ABI constexpr explicit(false) operator T() const noexcept
    requires(kumi::concepts::unit_type<T>)
    {
      return {};
    }

    template<typename T>
    [[nodiscard]] KUMI_ABI constexpr explicit(false) operator T() noexcept
    requires(kumi::concepts::unit_type<T>)
    {
      return {};
    }

    template<typename CharT, typename Traits>
    friend std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os, record<>) noexcept
    {
      return os << "{}";
    }
  };

  //====================================================================================================================
  // Specialisation to clearly signal errors due to duplicate fields
  //====================================================================================================================
  template<typename... Ts>
  requires(!kumi::concepts::uniquely_named<Ts...> || !kumi::concepts::fully_named<Ts...> ||
           !kumi::concepts::uniquely_labeled<Ts...>)
  struct record<Ts...>
  {
    static_assert(kumi::concepts::fully_named<Ts...>, "Element that is not a field in record definition");
    static_assert(kumi::concepts::uniquely_named<Ts...>, "Duplicate identifier in record definition");
    static_assert(kumi::concepts::uniquely_labeled<Ts...>, "Duplicate label in record definition");
    record(Ts&&...) = delete;
  };

  //====================================================================================================================
  /**
    @name Record Deduction Guides
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @related kumi::record
    @brief kumi::record deduction guide
    @tparam Ts  Argument types
  **/
  //====================================================================================================================
  template<typename... Ts> record(Ts&&...) -> record<std::unwrap_ref_decay_t<Ts>...>;

  //====================================================================================================================
  //! @}
  //====================================================================================================================

  template<kumi::concepts::identifier auto... Fields> struct tie_as_record_t
  {
    template<typename... Ts> [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&... ts) const
    {
      return kumi::record<kumi::field<decltype(Fields), Ts&>...>{ts...};
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_tie_as_record kumi::tie_as_record
  //! @ingroup kumi_record_related
  //! @brief Creates a kumi::record of lvalue references to its arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_tie_as_record

    @var tie_as_record

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<kumi::concepts::identifier auto... Fields, typename... Ts>
        constexpr auto tie_as_record(Ts&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `Fields` : Distinct identifiers, one for each argument, passed as non-type template parameters.
      - `ts`: Zero or more lvalue arguments to construct the record from.

    @subgroupheader{Return value}

      - A kumi::record object containing lvalue references.

    @groupheader{Example}

    @godbolt{doc/record/api/tie_as_record.cpp}

  **/
  //====================================================================================================================
  template<kumi::concepts::identifier auto... Fields>
  KUMI_VARIABLE_ABI constexpr tie_as_record_t<Fields...> tie_as_record{};

  template<kumi::concepts::identifier auto... Fields> struct forward_as_record_t
  {
    template<typename... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const
    requires(sizeof...(Fields) == sizeof...(Ts))
    {
      return kumi::record<kumi::field<decltype(Fields), Ts&&>...>{KUMI_FWD(ts)...};
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_forward_as_record kumi::forward_as_record
  //! @ingroup kumi_record_related
  //! @brief Creates a kumi::record of forwarding references to its arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_forward_as_record

    @var forward_as_record

    Constructs a record of references to the arguments in ts suitable for forwarding as an
    argument to a function. The record has rvalue reference data members when rvalues are used as
    arguments, and otherwise has lvalue reference data members.

    @note If the arguments are temporaries, `forward_as_record` does not extend their lifetime;
          they have to be used before the end of the full expression.

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename... Ts>
        constexpr auto forward_as_record(Ts&&... ts);
      }
    @endcode

    @subgroupheader{Parameters}
      - `Fields`: Non type template parameters names to associate with each element.
      - `ts`: Zero or more lvalue arguments to construct the record from.

    @subgroupheader{Return value}

      - A kumi::record constructed as `kumi::record<kumi::field<decltype(Fields),Ts&&>...>(std::forward<Ts>(ts)...)`

    @groupheader{Example}

    @godbolt{doc/record/api/forward_as_record.cpp}

  **/
  //====================================================================================================================
  template<kumi::concepts::identifier auto... Fields>
  KUMI_VARIABLE_ABI constexpr forward_as_record_t<Fields...> forward_as_record{};

  struct make_record_t
  {
    template<typename... Ts>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(Ts&&... ts) const -> kumi::record<std::unwrap_ref_decay_t<Ts>...>
    requires(kumi::concepts::uniquely_named<Ts...> && kumi::concepts::fully_named<Ts...>)
    {
      return {KUMI_FWD(ts)...};
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_make_record kumi::make_record
  //! @ingroup kumi_record_related
  //! @brief Creates a record object, deducing the target type from the types of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_make_record

    @var make_record

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename... Ts>
        constexpr auto make_record(Ts&&... ts);
      }
    @endcode

    @subgroupheader{Parameters}

      - `ts`: Zero or more arguments to construct the record from.

    @subgroupheader{Return value}

      - A kumi::record constructed from the arguments or their inner references when an argument
            is an instance of `std::reference_wrapper`.

    @groupheader{Example}

    @godbolt{doc/record/api/make_record.cpp}

  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr make_record_t make_record{};

  template<kumi::concepts::record_type Type> struct from_record_t
  {
  private:
    template<typename... Ts, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr Type impl(record<Ts...> const& r, std::index_sequence<I...>) const
    {
      return Type{get<kumi::identifier_of<kumi::element_t<I, Type>>()>(r)...};
    }

  public:
    template<typename... Ts>
    [[nodiscard]] KUMI_ABI constexpr Type operator()(record<Ts...> const& r) const
    requires(
      kumi::concepts::equivalent<typename kumi::_::as_tuple<Type, std::make_index_sequence<kumi::size_v<Type>>>::type,
                                 kumi::tuple<Ts...>>)
    {
      return impl(r, std::make_index_sequence<sizeof...(Ts)>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_from_record kumi::from_record
  //! @ingroup kumi_record_related
  //! @brief Converts a kumi::record to an instance of an arbitrary type that models kumi::record_type
  //====================================================================================================================
  /**
    @ingroup kumi_from_record

    @var from_record


    Constructs an instance of `Type` by passing elements of `r` to the appropriate constructor.

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<typename Type, concepts::record_type R>
        constexpr auto from_record(R&& r);
      }
    @endcode

    @subgroupheader{Parameters}

      - `Type` : Type to generate
      - `r`: kumi::record to convert.

    @subgroupheader{Return value}

      -  An instance of `Type` constructed from each element of `r` in order.

    @groupheader{Example}

    @godbolt{doc/record/api/from_record.cpp}

  **/
  //====================================================================================================================
  template<kumi::concepts::record_type Type> KUMI_VARIABLE_ABI constexpr from_record_t<Type> from_record{};

  struct to_record_t
  {
  private:
    template<typename R, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto impl(R&& r, std::index_sequence<I...>) const
    {
      if constexpr (sizeof...(I) == 0) return kumi::record{};
      else
        return kumi::record{kumi::capture_field<kumi::identifier_of<kumi::element_t<I, R>>()>(
          get<kumi::identifier_of<kumi::element_t<I, R>>()>(KUMI_FWD(r)))...};
    }

  public:
    template<kumi::concepts::record_type Type> [[nodiscard]] KUMI_ABI constexpr auto operator()(Type&& r) const
    {
      return impl(KUMI_FWD(r), std::make_index_sequence<kumi::size_v<Type>>{});
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_to_record kumi::to_record
  //! @ingroup kumi_record_related
  //! @brief Converts a kumi::concepts::record_type to an instance of kumi::record
  //====================================================================================================================
  /**
    @ingroup kumi_to_record

    @var to_record

    Constructs an instance of kumi::record from the elements of the kumi::concepts::record_type parameters

    @qualifier inline
    @qualifier constexpr
    @qualifier nodiscard

    @groupheader{Header file}
    @code
    #include <kumi/kumi.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      namespace kumi
      {
        template<concepts::record_type R>
        constexpr auto to_record(R&& r);
      }
    @endcode

    @subgroupheader{Parameters}

      - `r`: kumi::concepts::record_type to convert

    @subgroupheader{Return value}

      -  An instance of kumi::record constructed from each element of `r` in order.

    @groupheader{Example}

    @godbolt{doc/record/api/to_record.cpp}

  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr to_record_t to_record{};

  //====================================================================================================================
  /**
    @name Record accessors
    @{
  **/
  //====================================================================================================================

  //====================================================================================================================
  /**
    @related record
    @brief Extracts the Ith field from a kumi::record

    @note Does not participate in overload resolution if `I` is not in [0, sizeof...(Ts)).
    @tparam   I Compile-time index of the field to access
    @param    r Record to index
    @return   A reference to the selected field of r.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    ## Example:
    @include doc/record/api/get.cpp
  **/
  //====================================================================================================================
  template<std::size_t I, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>& r) noexcept
  requires(I < sizeof...(Ts))
  {
    return static_cast<kumi::element_t<I, kumi::tuple<Ts...>>&>(r.impl);
  }

  /// @related record
  /// @overload
  template<std::size_t I, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>&& r) noexcept
  requires(I < sizeof...(Ts))
  {
    return static_cast<kumi::element_t<I, kumi::tuple<Ts...>>&&>(static_cast<record<Ts...>&&>(r).impl);
  }

  /// @related record
  /// @overload
  template<std::size_t I, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const& r) noexcept
  requires(I < sizeof...(Ts))
  {
    return static_cast<kumi::element_t<I, kumi::tuple<Ts...>> const&>(r.impl);
  }

  /// @related record
  /// @overload
  template<std::size_t I, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const&& r) noexcept
  requires(I < sizeof...(Ts))
  {
    return static_cast<kumi::element_t<I, kumi::tuple<Ts...>> const&&>(static_cast<record<Ts...> const&&>(r).impl);
  }

  //====================================================================================================================
  /**
    @related record
    @brief Extracts the element of the field labeled L from a kumi::record if it exists

    @note Does not participate in overload resolution if no field is labeled L or if several fields are labeled L
    @tparam   L Non type template parameter label of the field to access
    @param    r Record to index
    @return   A reference to the element of the selected field of r.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    ## Example:
    @include doc/record/api/labeled_get.cpp
  **/
  //====================================================================================================================
  template<kumi::str L, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>& r) noexcept
  requires(kumi::_::contains_identifier<L, Ts...>())
  {
    using id = kumi::_::identifier_of_label<std::integral_constant<kumi::str<L.size()>, L>, Ts...>;
    return r[id{}];
  }

  /// @related record
  /// @overload
  template<kumi::str L, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>&& r) noexcept
  requires(kumi::_::contains_identifier<L, Ts...>())
  {
    using id = kumi::_::identifier_of_label<std::integral_constant<kumi::str<L.size()>, L>, Ts...>;
    return static_cast<record<Ts...>&&>(r)[id{}];
  }

  /// @related record
  /// @overload
  template<kumi::str L, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const& r) noexcept
  requires(kumi::_::contains_identifier<L, Ts...>())
  {
    using id = kumi::_::identifier_of_label<std::integral_constant<kumi::str<L.size()>, L>, Ts...>;
    return r[id{}];
  }

  /// @related record
  /// @overload
  template<kumi::str L, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const&& r) noexcept
  requires(kumi::_::contains_identifier<L, Ts...>())
  {
    using id = kumi::_::identifier_of_label<std::integral_constant<kumi::str<L.size()>, L>, Ts...>;
    return static_cast<record<Ts...> const&&>(r)[id{}];
  }

  //====================================================================================================================
  /**
    @related record
    @brief Extracts the element of the field identified by Id from a kumi::record if it exists

    @note     Does not participate in overload resolution if the names are not unique
    @tparam   Id Non type template parameter identifier of the element to access
    @param    r Record to index
    @return   A reference to the selected element of r.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    ## Example:
    @include doc/record/api/named_get.cpp
  **/
  //====================================================================================================================
  template<kumi::concepts::identifier auto Id, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>& r) noexcept
  requires(kumi::concepts::contains_identifier<decltype(Id), Ts...>)
  {
    return r[Id];
  }

  /// @related record
  /// @overload
  template<kumi::concepts::identifier auto Id, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>&& r) noexcept
  requires(kumi::concepts::contains_identifier<decltype(Id), Ts...>)
  {
    return static_cast<record<Ts...>&&>(r)[Id];
  }

  /// @related record
  /// @overload
  template<kumi::concepts::identifier auto Id, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const& r) noexcept
  requires(kumi::concepts::contains_identifier<decltype(Id), Ts...>)
  {
    return r[Id];
  }

  /// @related record
  /// @overload
  template<kumi::concepts::identifier auto Id, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const&& r) noexcept
  requires(kumi::concepts::contains_identifier<decltype(Id), Ts...>)
  {
    return static_cast<record<Ts...> const&&>(r)[Id];
  }

  //====================================================================================================================
  /**
    @related record
    @brief Extracts the element of the field whose underlying type is T from a kumi::record if it exists

    @note     Does not participate in overload resolution if the types are not unique
    @tparam   T Type of the element to access
    @param    r Record to index
    @return   A reference to the selected element of r.

    @qualifier nodiscard
    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    ## Example:
    @include doc/record/api/typed_get.cpp
  **/
  //====================================================================================================================
  template<typename T, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>& r) noexcept
  requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
           kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
  {
    return r[kumi::as<T>{}];
  }

  /// @related record
  /// @overload
  template<typename T, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...>&& r) noexcept
  requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
           kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
  {
    return static_cast<record<Ts...>&&>(r)[kumi::as<T>{}];
  }

  /// @related record
  /// @overload
  template<typename T, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const& r) noexcept
  requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
           kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
  {
    return r[kumi::as<T>{}];
  }

  /// @related record
  /// @overload
  template<typename T, typename... Ts>
  [[nodiscard]] KUMI_ABI constexpr decltype(auto) get(record<Ts...> const&& r) noexcept
  requires(kumi::concepts::uniquely_typed<kumi::_::type_of_t<Ts>...> &&
           kumi::concepts::contains_type<T, kumi::_::type_of_t<Ts>...>)
  {
    return static_cast<record<Ts...> const&&>(r)[kumi::as<T>{}];
  }

  //====================================================================================================================
  //! @}
  //====================================================================================================================
#ifndef KUMI_DOXYGEN_INVOKED
  /// Improves diagnostic for out of bounds index
  template<std::size_t I, typename R>
  requires(kumi::is_kumi_record_v<std::remove_cvref_t<R>> && ((I >= kumi::size_v<R>) || (I < 0)))
  constexpr auto get(R&& r) = delete;

  /// Improves diagnostic for non present label
  template<kumi::str S, typename R>
  requires(kumi::is_kumi_record_v<std::remove_cvref_t<R>> && !kumi::_::contains_identifier<S, R>())
  constexpr auto get(R&& r) = delete;

  /// Improves diagnostic for non present identifier
  template<kumi::concepts::identifier auto S, typename R>
  requires(kumi::is_kumi_record_v<std::remove_cvref_t<R>> && !kumi::concepts::contains_identifier<decltype(S), R>)
  constexpr auto get(R&& r) = delete;

  /// Improves diagnostic for non present type
  template<typename U, typename R>
  requires(kumi::is_kumi_record_v<std::remove_cvref_t<R>> && !kumi::concepts::contains_type<U, R>)
  constexpr auto get(R&& r) = delete;
#endif

  // Builder protocol
  template<kumi::concepts::record_type R> struct builder<R>
  {
    using type = R;

    template<typename... Us> using to = kumi::record<Us...>;

    template<typename... Args>
    requires(kumi::concepts::uniquely_named<Args...> && kumi::concepts::fully_named<Args...>)
    [[nodiscard]] KUMI_ABI static constexpr auto make(Args&&... args)
    {
      return kumi::make_record(KUMI_FWD(args)...);
    }

    template<typename... Args> [[nodiscard]] KUMI_ABI static constexpr auto build(Args&&... args)
    {
      return kumi::record{KUMI_FWD(args)...};
    }
  };
}
