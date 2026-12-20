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
    struct flatten_all_case_t
    {
      template<typename T, typename V, typename F, typename Self>
      KUMI_HIDDEN_ABI constexpr auto operator()(T&&, V&& v, F f, Self s) const
      {
        using FV = kumi::result::field_value_of_t<V>;
        if constexpr (kumi::concepts::record_type<FV> && kumi::concepts::record_type<T>)
          return kumi::capture_field<kumi::identifier_of<V>()>(s(kumi::field_value_of(KUMI_FWD(v)), f));
        else if constexpr (kumi::concepts::follows_same_semantic<T, V>) return s(KUMI_FWD(v), f);
        else if constexpr (kumi::concepts::record_type<T> && kumi::concepts::field<V>)
          return kumi::capture_field<kumi::identifier_of<V>()>(kumi::invoke(f, kumi::field_value_of(KUMI_FWD(v))));
        else return kumi::invoke(f, KUMI_FWD(v));
      }
    };

    KUMI_VARIABLE_ABI constexpr flatten_all_case_t flatten_all_case{};

    struct flatten_case_t
    {
      template<typename T, typename V> KUMI_HIDDEN_ABI constexpr auto operator()(T&&, V&& v, auto J) const
      {
        using FV = kumi::result::field_value_of_t<V>;
        if constexpr (kumi::concepts::record_type<FV> && kumi::concepts::record_type<T>)
        {
          constexpr auto new_name = kumi::label_of<V>() + kumi::label_of<kumi::element_t<J, FV>>();
          return (
            kumi::capture_field<name<new_name>{}>(kumi::field_value_of(get<J>(kumi::field_value_of(KUMI_FWD(v))))));
        }
        else if constexpr (kumi::concepts::follows_same_semantic<T, V>) return get<J>(KUMI_FWD(v));
        else return KUMI_FWD(v);
      }
    };

    KUMI_VARIABLE_ABI constexpr flatten_case_t flatten_case{};

    template<typename T, typename V, std::size_t... J, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto flatten_intern_(T&& t,
                                                   V visitor,
                                                   std::index_sequence<J...>,
                                                   std::index_sequence<I...>)
    {
      if constexpr (sizeof...(I) == 0) return kumi::_::make_as<T>{}();
      else return kumi::_::make_as<T>{}(visitor(KUMI_FWD(t), get<I>(KUMI_FWD(t)), kumi::index<J>)...);
    }

    template<typename T, typename V, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto flatten_(T&& t, V visitor, std::index_sequence<I...>)
    {
      using inner = kumi::function::cat_index_sequence<
        std::make_index_sequence<kumi::function::size_or_v<kumi::stored_element_t<I, T>, 1>>...>;
      using outer = kumi::function::cat_index_sequence<
        kumi::function::fill_index_sequence<I, kumi::function::size_or_v<kumi::stored_element_t<I, T>, 1>>...>;

      return flatten_intern_(KUMI_FWD(t), visitor, inner{}, outer{});
    }

    template<typename T, typename V, typename F, typename S, std::size_t... I>
    KUMI_HIDDEN_ABI constexpr auto flatten_all_(T&& t, V visitor, F f, S self, std::index_sequence<I...>)
    {
      return kumi::_::make_as<T>{}(visitor(KUMI_FWD(t), get<I>(KUMI_FWD(t)), f, self)...);
    }

    template<typename E, std::size_t... I> KUMI_HIDDEN_ABI constexpr auto compress_(E&& e, std::index_sequence<I...>)
    {
      using V = kumi::result::field_value_of_t<E>;
      if constexpr (sizeof...(I) == 0 || kumi::concepts::empty_product_type<V>) return kumi::_::make_as<V>{}();
      else
      {
        constexpr auto outer = kumi::label_of<E>();
        return kumi::_::make_as<V>{}(kumi::capture_field<kumi::name<outer + kumi::label_of<kumi::element_t<I, V>>()>{}>(
          kumi::field_value_of(get<I>(kumi::field_value_of(KUMI_FWD(e)))))...);
      }
    }
  }

  struct compress_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else
      {
        using V = kumi::result::field_value_of_t<kumi::element_t<0, T>>;
        if constexpr (kumi::concepts::sized_product_type<T, 1> && kumi::concepts::follows_same_semantic<T, V>)
        {
          if constexpr (kumi::concepts::record_type<T>)
            return (*this)(kumi::_::compress_(get<0>(KUMI_FWD(t)), kumi::function::indexes_for<V>{}));
          else return (*this)(get<0>(KUMI_FWD(t)));
        }
        else return KUMI_FWD(t);
      }
    }
  };

  struct flatten_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else return kumi::_::flatten_(KUMI_FWD(t), kumi::_::flatten_case, kumi::function::indexes_for<T>{});
    }
  };

  struct flatten_all_t : private kumi::flatten_t
  {
    template<kumi::concepts::product_type T, typename Func>
    [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t, Func f) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else
      {
        return this->flatten_t::operator()(
          kumi::_::flatten_all_(KUMI_FWD(t), kumi::_::flatten_all_case, f, (*this), kumi::function::indexes_for<T>{}));
      }
    }

    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI constexpr auto operator()(T&& t) const
    {
      if constexpr (kumi::concepts::empty_product_type<T>) return KUMI_FWD(t);
      else return (*this)(KUMI_FWD(t), kumi::function::identity);
    }
  };

  struct as_flat_ptr_t : private kumi::flatten_all_t
  {
    template<kumi::concepts::product_type T> [[nodiscard]] KUMI_ABI auto operator()(T&& t) const noexcept
    {
      return this->flatten_all_t::operator()(KUMI_FWD(t), kumi::function::adressof);
    }
  };

  //====================================================================================================================
  //! @defgroup kumi_compress kumi::compress
  //! @ingroup kumi_restructurings
  //! @brief Callable object converting a product type of product type into a single product type recursively, or
  //!   returns the input.
  //====================================================================================================================
  /**
    @ingroup kumi_compress

    @var compress

    This construction naturally arises from the definition of product types, a product type of the form T(T(x...)) is
    strictly equivalent to T(x...) as long as the T is the same type.

    On record types, the names of the outer record are concatenated to the inner ones ultimately constructing names
    such as "outer.inner". If the input is a product type containing record types or vice versa only the inner types
    matching the outer semantic will be compressed. Thus a record inside a tuple will not be compressed.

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
        template<concepts::product_type T>
        constexpr auto compress(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to process

    @subgroupheader{Return value}

      - The resulting value of the application of `T0(...(Tn(values))) => T(values)`

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/flatten.hpp compress_t

    `kumi::result::compress_t` and its trait `kumi::result::compress` give the return type of kumi::compress.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/compress.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/compress.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/compress.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr compress_t compress{};

  //====================================================================================================================
  //! @defgroup kumi_flatten kumi::flatten
  //! @ingroup kumi_restructurings
  //! @brief Callable object converting a product type of product types into a product type of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_flatten

    @var flatten

    On record types, the names of the outer record are concatenated to the inner ones ultimately constructing names
    such as "outer.inner". If the input is a product type containing record types or vice versa only the inner types
    matching the outer semantic will be flattened. Thus a record inside a tuple will not be flattened.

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
        template<concepts::product_type T>
        constexpr auto flatten(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to process

    @subgroupheader{Return value}

      - A product type composed of all elements of `t` flattened non-recursively

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/flatten.hpp flatten_t

    `kumi::result::flatten_t` and its trait `kumi::result::flatten` give the return type of kumi::flatten.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/flatten.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/flatten.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/flatten.cpp}

    @tab_end

    @compile_time{flatten}
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr flatten_t flatten{};

  //====================================================================================================================
  //! @defgroup kumi_flatten_all kumi::flatten_all
  //! @ingroup kumi_restructurings
  //! @brief Callable object converting recursively a product type of product types into a product type of all elements.
  //====================================================================================================================
  /**
    @ingroup kumi_flatten_all

    @var flatten_all

    Recursively converts a product type of product types `t` into a product type of all elements of
    said product types.

    If the Callable object f is provided, non-product type elements are processed by `f` before
    being inserted.

    On record types, the names of the outer record are concatenated to the inner ones ultimately constructing names
    such as "outer.inner". If the input is a product type containing record types or vice versa only the inner types
    matching the outer semantic will be flattened. Thus a record inside a tuple will not be flattened.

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
        template<concepts::product_type T, typename Function>
        constexpr auto flatten_all(T && t, Function && f) noexcept;   // 1

        template<concepts::product_type T>
        constexpr auto flatten_all(T && t) noexcept;                  // 2
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to process
      - `f`: Optional Callable object to apply when a sub-tuple is flattened

    @subgroupheader{Return value}

      - A product type composed of all elements of `t` flattened recursively

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/flatten.hpp flatten_all_t

    `kumi::result::flatten_all_t` and its trait `kumi::result::flatten_all` give the return type of kumi::flatten_all.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/flatten_all.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/flatten_all.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/flatten_all.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr flatten_all_t flatten_all{};

  //====================================================================================================================
  //! @defgroup kumi_as_flat_ptr kumi::as_flat_ptr
  //! @ingroup kumi_restructurings
  //! @brief Callable object converting recursively a product type of product types into a flat product type of pointers
  //!   to each of its components.
  //====================================================================================================================
  /**
    @ingroup kumi_as_flat_ptr

    @var as_flat_ptr

    On record types, the names of the outer record are concatenated to the inner ones ultimately constructing names
    such as "outer.inner". If the input is a product type containing record types or vice versa only the inner types
    matching the outer semantic will be flattened. Thus a record inside a tuple will not be flattened.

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
        template<concepts::product_type T>
        constexpr auto as_flat_ptr(T && t) noexcept;
      }
    @endcode

    @subgroupheader{Parameters}

      - `t`: Product type to process

    @subgroupheader{Return value}

      - A flat product type composed of pointers to each element of `t`.

    @groupheader{Helper type}

    @snippet include/kumi/algorithm/flatten.hpp as_flat_ptr_t

    `kumi::result::as_flat_ptr_t` and its trait `kumi::result::as_flat_ptr` give the return type of kumi::as_flat_ptr.

    @groupheader{Examples}

    @tab_begin

    @tab{Tuple}
    @godbolt{doc/tuple/algo/as_flat_ptr.cpp}

    @tab{Record}
    @godbolt{doc/record/algo/as_flat_ptr.cpp}

    @tab{Array}
    @godbolt{doc/array/algo/as_flat_ptr.cpp}

    @tab_end
  **/
  //====================================================================================================================
  KUMI_VARIABLE_ABI constexpr as_flat_ptr_t as_flat_ptr{};

  namespace result
  {
    //! [compress_t]
    template<kumi::concepts::product_type T> using compress_t = decltype(kumi::compress(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct compress
    {
      using type = kumi::result::compress_t<T>;
    };

    //! [compress_t]

    //! [flatten_t]
    template<kumi::concepts::product_type T> using flatten_t = decltype(kumi::flatten(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct flatten
    {
      using type = kumi::result::flatten_t<T>;
    };

    //! [flatten_t]

    //! [flatten_all_t]
    template<kumi::concepts::product_type T, typename... Func>
    requires((sizeof...(Func) == 0) || (sizeof...(Func) == 1))
    using flatten_all_t = decltype(kumi::flatten_all(kumi::declval<T>(), kumi::declval<Func>()...));

    template<kumi::concepts::product_type T, typename... Func>
    requires((sizeof...(Func) == 0) || (sizeof...(Func) == 1))
    struct flatten_all
    {
      using type = kumi::result::flatten_all_t<T>;
    };

    //! [flatten_all_t]

    //! [as_flat_ptr_t]
    template<kumi::concepts::product_type T> using as_flat_ptr_t = decltype(kumi::as_flat_ptr(kumi::declval<T>()));

    template<kumi::concepts::product_type T> struct as_flat_ptr
    {
      using type = kumi::result::as_flat_ptr_t<T>;
    };

    //! [as_flat_ptr_t]
  }
}
