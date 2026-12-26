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
    // Whether the type E is one of the stored element types of the product type P, at the positions of Seq.
    template<typename E, typename P, typename Seq> inline constexpr bool present_in_v = false;

    template<typename E, typename P, std::size_t... I>
    inline constexpr bool present_in_v<E, P, std::index_sequence<I...>> =
      (std::is_same_v<E, kumi::stored_element_t<I, P>> || ...);

    // The number of the sources at the positions of Seq in List that store the type E.
    template<typename E, typename List, typename Seq> inline constexpr std::size_t present_in_list_v = 0;

    template<typename E, typename List, std::size_t... K>
    inline constexpr std::size_t present_in_list_v<E, List, std::index_sequence<K...>> =
      (kumi::_::present_in_v<E, kumi::element_t<K, List>, kumi::function::indexes_for<kumi::element_t<K, List>>> + ... +
       0);

    template<typename T, bool... Bs>
    extern T unique_index_sequence; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<std::size_t... I, bool... Bs>
    extern std::index_sequence<kumi::_::nth_pos_v<I, Bs...>...>
      unique_index_sequence<std::index_sequence<I...>,
                            Bs...>; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename T, bool... Bs>
    extern T select_index_sequence; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<std::size_t... I, bool... Bs>
    extern std::index_sequence<kumi::_::nth_pos_v<I, Bs...>...>
      select_index_sequence<std::index_sequence<I...>,
                            Bs...>; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename T, bool... Bs>
    extern T adjacent_index_sequence; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<std::size_t... I, bool... Bs>
    extern std::index_sequence<0,
                               (kumi::_::nth_pos_v<I, Bs...> +
                                1)...> // NOSONAR - S5421: Extern template partial specialization cannot be const
      adjacent_index_sequence<std::index_sequence<I...>, Bs...>;
  }

  namespace function
  {
    //==================================================================================================================
    //! @defgroup kumi_function_unique_index_sequence kumi::function::unique_index_sequence
    //! @ingroup kumi_functional
    //! @brief A helper alias template generating the index map associated to the unique operations.
    //==================================================================================================================
    /**
      @ingroup kumi_function_unique_index_sequence

      @typedef unique_index_sequence

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Call Signature}
      @code
        namespace kumi::function
        {
          template<bool... Bs>
          using unique_index_sequence = kumi_implementation_defined;
        }
      @endcode

      @subgroupheader{Template Parameters}
        - `Bs`: Compile-time flags, one per input element, set to `true` when the element is kept

      @subgroupheader{Return value}
        A `std::index_sequence` containing, in increasing order, the positions of the `true` flags in `Bs`.
        For `Bs = <true, false, true, true>`, the result is `std::index_sequence<0, 2, 3>`.
    **/
    //==================================================================================================================
    template<bool... Bs>
    using unique_index_sequence =
      decltype(kumi::_::unique_index_sequence<std::make_index_sequence<(Bs + ... + 0)>, Bs...>);

    //==================================================================================================================
    //! @defgroup kumi_function_select_index_sequence kumi::function::select_index_sequence
    //! @ingroup kumi_functional
    //! @brief A helper alias template generating the positions of the `true` flags in a pack of booleans.
    //==================================================================================================================
    /**
      @ingroup kumi_function_select_index_sequence

      @typedef select_index_sequence

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Call Signature}
      @code
        namespace kumi::function
        {
          template<bool... Bs>
          using select_index_sequence = kumi_implementation_defined;
        }
      @endcode

      @subgroupheader{Template Parameters}
        - `Bs`: Compile-time flags, one per input element, set to `true` when the element is selected

      @subgroupheader{Return value}
        A `std::index_sequence` containing, in increasing order, the positions of the `true` flags.
        For `Bs = <true, false, true, true>`, the result is `std::index_sequence<0, 2, 3>`.
    **/
    //==================================================================================================================
    template<bool... Bs>
    using select_index_sequence =
      decltype(kumi::_::select_index_sequence<std::make_index_sequence<(Bs + ... + 0)>, Bs...>);

    //==================================================================================================================
    //! @defgroup kumi_function_adjacent_index_sequence kumi::function::adjacent_index_sequence
    //! @ingroup kumi_functional
    //! @brief A helper alias template generating the index map associated to the adjacent unicity operation.
    //==================================================================================================================
    /**
      @ingroup kumi_function_adjacent_index_sequence

      @typedef adjacent_index_sequence

      @groupheader{Header file}
      @code
      #include <kumi/kumi.hpp>
      @endcode

      @groupheader{Call Signature}
      @code
        namespace kumi::function
        {
          template<bool... Bs>
          using adjacent_index_sequence = kumi_implementation_defined;
        }
      @endcode

      @subgroupheader{Template Parameters}
        - `Bs`: Compile-time flags, one per adjacent pair, set to `true` when the pair differs

      @subgroupheader{Return value}
        A `std::index_sequence` made of `0` followed by the position of each `true` flag shifted by one,
        i.e. the index of each element that differs from its predecessor.
        For `Bs = <false, true, true>`, the result is `std::index_sequence<0, 2, 3>`.
    **/
    //==================================================================================================================
    template<bool... Bs>
    using adjacent_index_sequence =
      decltype(kumi::_::adjacent_index_sequence<std::make_index_sequence<(Bs + ... + 0)>, Bs...>);
  }

  // Index projections of the set algorithms
  namespace _
  {
    // Index projection of the target (position Tgt of List), keeping the elements whose types are found in a
    // single source: the target itself, since every element of the target is stored in the target.
    template<typename List, std::size_t Tgt, typename Seq>
    extern std::index_sequence<> diff_proj; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename List, std::size_t Tgt, std::size_t... I>
    extern kumi::function::select_index_sequence<(
      kumi::_::present_in_list_v<kumi::stored_element_t<I, kumi::element_t<Tgt, List>>,
                                 List,
                                 kumi::function::indexes_for<List>> == 1)...>
      diff_proj<List, Tgt, std::index_sequence<I...>>; // NOSONAR - S5421: Extern template partial specialization cannot
                                                       // be const

    template<typename List, std::size_t Tgt>
    using difference_proj_t =
      decltype(kumi::_::diff_proj<List, Tgt, kumi::function::indexes_for<kumi::element_t<Tgt, List>>>);

    // Index projection of the target (position Tgt of List), keeping the elements whose types are found in
    // every source: the target is one of them and stores every element of the target.
    template<typename List, std::size_t Tgt, typename Seq>
    extern std::index_sequence<>
      intersection_proj; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename List, std::size_t Tgt, std::size_t... I>
    extern kumi::function::select_index_sequence<(
      kumi::_::present_in_list_v<kumi::stored_element_t<I, kumi::element_t<Tgt, List>>,
                                 List,
                                 kumi::function::indexes_for<List>> == kumi::size_v<List>)...>
      intersection_proj<List, Tgt, std::index_sequence<I...>>; // NOSONAR - S5421: Extern template partial
                                                               // specialization cannot be const

    template<typename List, std::size_t Tgt>
    using intersection_proj_t =
      decltype(kumi::_::intersection_proj<List, Tgt, kumi::function::indexes_for<kumi::element_t<Tgt, List>>>);

    // True if the type of the element at position I of the source at position S of List is not stored
    // by the winning sources: the earlier ones for the left variant, the later ones for the right one.
    template<bool Right, typename List, std::size_t S, std::size_t I>
    inline constexpr bool union_kept_v =
      kumi::_::present_in_list_v<
        kumi::stored_element_t<I, kumi::element_t<S, List>>,
        List,
        kumi::function::slice_index_sequence<Right ? S + 1 : 0, Right ? kumi::size_v<List> : S>> == 0;

    // Index projection of the source at position S of List, keeping the elements whose types are not
    // stored by the winning sources.
    template<bool Right, typename List, std::size_t S, typename Seq>
    extern std::index_sequence<> union_proj; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<bool Right, typename List, std::size_t S, std::size_t... I>
    extern kumi::function::select_index_sequence<union_kept_v<Right, List, S, I>...>
      union_proj<Right, List, S, std::index_sequence<I...>>; // NOSONAR - S5421: Extern template partial specialization
                                                             // cannot be const

    template<bool Right, typename List, std::size_t S>
    using union_proj_t =
      decltype(kumi::_::union_proj<Right, List, S, kumi::function::indexes_for<kumi::element_t<S, List>>>);

    // Final index sequence of the kept elements of the sources of List visited at the positions of Seq.
    template<bool Right, typename List, typename Seq>
    extern std::index_sequence<> union_inner; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<bool Right, typename List, std::size_t... V>
    extern kumi::function::cat_index_sequence<union_proj_t<Right, List, V>...>
      union_inner<Right, List, std::index_sequence<V...>>; // NOSONAR - S5421: Extern template partial specialization
                                                           // cannot be const

    template<bool Right, typename List, typename Seq>
    using union_inner_t = decltype(kumi::_::union_inner<Right, List, Seq>);

    // Source position of each kept element of the sources of List visited at the positions of Seq.
    template<bool Right, typename List, typename Seq>
    extern std::index_sequence<> union_outer; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<bool Right, typename List, std::size_t... V>
    extern kumi::function::cat_index_sequence<
      kumi::function::fill_index_sequence<V, union_proj_t<Right, List, V>::size()>...>
      union_outer<Right, List, std::index_sequence<V...>>; // NOSONAR - S5421: Extern template partial specialization
                                                           // cannot be const

    template<bool Right, typename List, typename Seq>
    using union_outer_t = decltype(kumi::_::union_outer<Right, List, Seq>);

    // True if the type of the element at position I of the source at position S of List is found in an
    // odd number of the sources.
    template<typename List, std::size_t S, std::size_t I>
    inline constexpr bool symdiff_kept_v =
      kumi::_::present_in_list_v<kumi::stored_element_t<I, kumi::element_t<S, List>>,
                                 List,
                                 kumi::function::indexes_for<List>> %
        2u !=
      0u;

    // Index projection of the source at position S of List, keeping the elements whose types are
    // found in an odd number of the sources.
    template<typename List, std::size_t S, typename Seq>
    extern std::index_sequence<>
      symdiff_proj; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename List, std::size_t S, std::size_t... I>
    extern kumi::function::select_index_sequence<symdiff_kept_v<List, S, I>...>
      symdiff_proj<List, S, std::index_sequence<I...>>; // NOSONAR - S5421: Extern template partial specialization
                                                        // cannot be const

    template<typename List, std::size_t S>
    using symdiff_proj_t =
      decltype(kumi::_::symdiff_proj<List, S, kumi::function::indexes_for<kumi::element_t<S, List>>>);

    // Final index sequence of the kept elements of the sources of List visited at the positions of Seq.
    template<typename List, typename Seq>
    extern std::index_sequence<>
      symdiff_inner; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename List, std::size_t... V>
    extern kumi::function::cat_index_sequence<symdiff_proj_t<List, V>...>
      symdiff_inner<List, std::index_sequence<V...>>; // NOSONAR - S5421: Extern template partial specialization
                                                      // cannot be const

    template<typename List, typename Seq> using symdiff_inner_t = decltype(kumi::_::symdiff_inner<List, Seq>);

    // Source position of each kept element of the sources of List visited at the positions of Seq.
    template<typename List, typename Seq>
    extern std::index_sequence<>
      symdiff_outer; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<typename List, std::size_t... V>
    extern kumi::function::cat_index_sequence<
      kumi::function::fill_index_sequence<V, symdiff_proj_t<List, V>::size()>...>
      symdiff_outer<List, std::index_sequence<V...>>; // NOSONAR - S5421: Extern template partial specialization
                                                      // cannot be const

    template<typename List, typename Seq> using symdiff_outer_t = decltype(kumi::_::symdiff_outer<List, Seq>);

    // Visit order of the right_ variant: the second argument is visited first, then the first one,
    // then the remaining ones in order. A single argument keeps its order.
    template<typename Seq>
    extern Seq symdiff_right_order; // NOSONAR - S5421: Extern template partial specialization cannot be const

    template<std::size_t... K>
    extern std::index_sequence<1, 0, K...>
      symdiff_right_order<std::index_sequence<0, 1, K...>>; // NOSONAR - S5421: Extern template partial specialization
                                                            // cannot be const

    template<typename Seq> using symdiff_right_order_t = decltype(kumi::_::symdiff_right_order<Seq>);
  }
}
