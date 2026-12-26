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
    // T, without reference, is a possibly cv-qualified std::reference_wrapper if unwrapping it changes it
    template<typename T>
    inline constexpr bool is_reference_wrapper_v =
      !std::is_same_v<std::unwrap_reference_t<std::remove_cv_t<T>>, std::remove_cv_t<T>>;

    // Calls through a member pointer, selected by whether it points to a member function, and whether the object is
    // given directly, through a std::reference_wrapper, or through a pointer, smart or not
    template<bool Function, bool Object, bool Wrapped> struct invoke_fn;

    template<> struct invoke_fn<false, true, false>
    {
      // EDG (nvc++, nvcc) does not see KUMI_FWD(t) as dependent on T before .*, so the object is cast to T&& by name
      template<typename M, typename T>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T&& t) const noexcept(noexcept(static_cast<T&&>(t).*m))
        -> decltype((static_cast<T&&>(t).*m))
      {
        return (static_cast<T&&>(t).*m);
      }
    };

    template<> struct invoke_fn<false, false, true>
    {
      template<typename M, typename T>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T t) const noexcept(noexcept(t.get().*m)) -> decltype((t.get().*m))
      {
        return (t.get().*m);
      }
    };

    template<> struct invoke_fn<false, false, false>
    {
      template<typename M, typename T>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T&& t) const noexcept(noexcept((*KUMI_FWD(t)).*m))
        -> decltype(((*KUMI_FWD(t)).*m))
      {
        return ((*KUMI_FWD(t)).*m);
      }
    };

    template<> struct invoke_fn<true, true, false>
    {
      // EDG (nvc++, nvcc) does not see KUMI_FWD(t) as dependent on T before .*, so the object is cast to T&& by name
      template<typename M, typename T, typename... Ts>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T&& t, Ts&&... ts) const
        noexcept(noexcept((static_cast<T&&>(t).*m)(KUMI_FWD(ts)...)))
          -> decltype((static_cast<T&&>(t).*m)(KUMI_FWD(ts)...))
      {
        return (static_cast<T&&>(t).*m)(KUMI_FWD(ts)...);
      }
    };

    template<> struct invoke_fn<true, false, true>
    {
      template<typename M, typename T, typename... Ts>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T t, Ts&&... ts) const
        noexcept(noexcept((t.get().*m)(KUMI_FWD(ts)...))) -> decltype((t.get().*m)(KUMI_FWD(ts)...))
      {
        return (t.get().*m)(KUMI_FWD(ts)...);
      }
    };

    template<> struct invoke_fn<true, false, false>
    {
      template<typename M, typename T, typename... Ts>
      KUMI_HIDDEN_ABI constexpr auto operator()(M m, T&& t, Ts&&... ts) const
        noexcept(noexcept(((*KUMI_FWD(t)).*m)(KUMI_FWD(ts)...))) -> decltype(((*KUMI_FWD(t)).*m)(KUMI_FWD(ts)...))
      {
        return ((*KUMI_FWD(t)).*m)(KUMI_FWD(ts)...);
      }
    };

    template<typename P, typename C, typename T>
    using invoke_fn_t = invoke_fn<std::is_function_v<P>,
                                  std::is_base_of_v<C, std::remove_reference_t<T>>,
                                  is_reference_wrapper_v<std::remove_reference_t<T>>>;
  }

  //====================================================================================================================
  /**
    @brief Concept satisfied when a direct call to an object with an argument pack is valid.

    `kumi::callable<F, Args...>` holds if an object of type `F` can be called directly with arguments of types
    `Args...`, without going through a member pointer. `kumi::nothrow_callable<F, Args...>` also requires that call
    to not throw. `kumi::callable_result_t<F, Args...>` is the type that call returns.

    @groupheader{Header file}
    @code
    #include <kumi/functional/invoke.hpp>
    @endcode

    @groupheader{Examples}

    @godbolt{doc/functional/callable.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename F, typename... Args>
  concept callable = requires(F&& f, Args&&... args) { KUMI_FWD(f)(KUMI_FWD(args)...); };

  /// @brief Concept satisfied when a direct call to an object with an argument pack is `noexcept`.
  /// @see kumi::callable
  template<typename F, typename... Args>
  concept nothrow_callable = requires(F&& f, Args&&... args) {
    { KUMI_FWD(f)(KUMI_FWD(args)...) } noexcept;
  };

  //====================================================================================================================
  //! @defgroup kumi_callable_result_t kumi::callable_result_t
  //! @ingroup kumi_functional
  //! @brief Type returned by a direct call to an object with an argument pack.
  //====================================================================================================================
  /**
    @ingroup kumi_callable_result_t

    @see kumi::callable
  **/
  //====================================================================================================================
  template<typename F, typename... Args>
  using callable_result_t = decltype(kumi::declval<F>()(kumi::declval<Args>()...));

  //====================================================================================================================
  //! @defgroup kumi_invoke kumi::invoke
  //! @ingroup kumi_functional
  //! @brief Invoke the Callable object c with a pack of arguments.
  //====================================================================================================================
  /**
    @ingroup kumi_invoke

    @var invoke
    @brief Callable object invoking the Callable object `c` with a pack of arguments.

    `kumi::invoke` is a replacement for `std::invoke` that avoids depending on `<functional>`.
    It supports free functions, member function pointers, member object pointers, and callable
    objects. When a member is invoked, the object can be a plain object, a smart pointer, or a
    `std::reference_wrapper`, which are transparently unwrapped.

    @note This function does not take part in overload resolution if `c` can't be invoked
          with the given arguments.

    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/functional/invoke.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      template<typename C, typename... Ts>
      constexpr decltype(auto) invoke(C && c, Ts && ... ts) noexcept
    @endcode

    @subgroupheader{Parameters}

      - `c`: Callable object to be invoked
      - `ts`: Arguments to be passed to `c`

    @subgroupheader{Return value}

      - The value returned by `c`.

    @groupheader{Helper type}

    @snippet include/kumi/functional/invoke.hpp invoke_t

    The alias and the trait of `kumi::result` give the return type of kumi::invoke.

    @groupheader{Examples}

    @godbolt{doc/functional/invoke.cpp,snippet}
  **/
  //====================================================================================================================
  struct invoke_t
  {
    template<typename C, typename... Ts>
    KUMI_ABI constexpr kumi::callable_result_t<C, Ts...> operator()(C&& c, Ts&&... ts) const
      noexcept(kumi::nothrow_callable<C, Ts...>)
    requires(kumi::callable<C, Ts...>)
    {
      return KUMI_FWD(c)(KUMI_FWD(ts)...);
    }

    template<typename P, typename C, typename T, typename... Ts>
    KUMI_ABI constexpr kumi::callable_result_t<kumi::_::invoke_fn_t<P, C, T>, P C::*, T, Ts...> operator()(
      P C::* m, T&& t, Ts&&... ts) const
      noexcept(kumi::nothrow_callable<kumi::_::invoke_fn_t<P, C, T>, P C::*, T, Ts...>)
    requires(kumi::callable<kumi::_::invoke_fn_t<P, C, T>, P C::*, T, Ts...>)
    {
      return kumi::_::invoke_fn_t<P, C, T>{}(m, KUMI_FWD(t), KUMI_FWD(ts)...);
    }
  };

  KUMI_VARIABLE_ABI constexpr invoke_t invoke{};

  //====================================================================================================================
  //! @defgroup kumi_invoke_r kumi::invoke_r
  //! @ingroup kumi_functional
  //! @brief Invoke the Callable object c with a pack of arguments with return type R.
  //====================================================================================================================
  /**
    @ingroup kumi_invoke_r

    @var invoke_r
    @brief Callable object invoking the Callable object `c` with a pack of arguments and returning a value of type `R`.

    `kumi::invoke_r` is a replacement for `std::invoke_r` that avoids depending on `<functional>`.
    It invokes `c` but returns a value of type `R` rather than the actual return type of `c`.
    If `R` is `void`, the return value of `c` is discarded.

    @note This function does not take part in overload resolution if `c` can't be invoked
          with the given arguments or if the result can't be converted to `R`.

    @qualifier inline
    @qualifier constexpr
    @qualifier noexcept

    @groupheader{Header file}
    @code
    #include <kumi/functional/invoke.hpp>
    @endcode

    @groupheader{Call Signature}

    @code
      template<typename R, typename C, typename... Ts>
      constexpr R invoke_r(C && c, Ts && ... ts) noexcept
    @endcode

    @subgroupheader{Parameters}

      - `R`: The type of the returned value
      - `c`: Callable object to be invoked
      - `ts`: Arguments to be passed to `c`

    @subgroupheader{Return value}

      - The value returned by `c`, converted to type `R`.

    @groupheader{Helper type}

    @snippet include/kumi/functional/invoke.hpp invoke_r_t

    The alias and the trait of `kumi::result` give the return type of kumi::invoke_r.

    @groupheader{Example}

    @godbolt{doc/functional/invoke.cpp,snippet}
  **/
  //====================================================================================================================
  template<typename R> struct invoke_r_t
  {
    template<typename C, typename... Ts>
    KUMI_ABI constexpr R operator()(C&& c, Ts&&... ts) const noexcept(std::is_nothrow_invocable_r_v<R, C, Ts...>)
    requires(std::is_invocable_r_v<R, C, Ts...>)
    {
      if constexpr (std::is_void_v<R>) kumi::invoke(KUMI_FWD(c), KUMI_FWD(ts)...);
      else return kumi::invoke(KUMI_FWD(c), KUMI_FWD(ts)...);
    }
  };

  template<typename R> KUMI_VARIABLE_ABI constexpr invoke_r_t<R> invoke_r{};

  namespace result
  {
    //! [invoke_t]
    template<typename C, typename... Ts>
    using invoke_t = decltype(kumi::invoke(kumi::declval<C>(), kumi::declval<Ts>()...));

    template<typename C, typename... Ts> struct invoke
    {
      using type = kumi::result::invoke_t<C, Ts...>;
    };

    //! [invoke_t]

    //! [invoke_r_t]
    template<typename R, typename C, typename... Ts>
    using invoke_r_t = decltype(kumi::invoke_r<R>(kumi::declval<C>(), kumi::declval<Ts>()...));

    template<typename R, typename C, typename... Ts> struct invoke_r
    {
      using type = kumi::result::invoke_r_t<R, C, Ts...>;
    };

    //! [invoke_r_t]
  }

  namespace _
  {
    // Calls f on the element K of each product type. The call for one element needs its own function: in a single
    // expression, the expansion over the product types would also expand K
    template<auto K, typename F, typename... Ts> KUMI_HIDDEN_ABI constexpr decltype(auto) call_at(F& f, Ts&&... ts)
    {
      return kumi::invoke(f, get<K>(KUMI_FWD(ts))...);
    }

    template<auto K, typename F, typename P, typename... Ts>
    KUMI_HIDDEN_ABI constexpr decltype(auto) call_with_at(F& f, P p, Ts&&... ts)
    {
      return kumi::invoke(f, p, get<K>(KUMI_FWD(ts))...);
    }
  }
}
