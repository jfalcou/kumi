Identity Elements {#identity}
=================

An [identity element](https://en.wikipedia.org/wiki/Identity_element), or neutral element, of a binary operation
\f$ \ast \f$ on a set is an element \f$ e \f$ such that \f$ e \ast a = a \ast e = a \f$ for every element \f$ a \f$,
as 0 is for the addition of the natural numbers and 1 for their multiplication. The sum of types has the empty type 0
as its identity element, and the product of types has the unit type 1. The laws \f$ A + 0 \cong A \f$ and
\f$ A \times 1 \cong A \f$ hold up to isomorphism rather than equality.

---

# Empty Type {#kumi_empty}

The **empty type** 0 has no value. It is the identity element of the sum, \f$ A + 0 \cong A \f$, since a choice
between a value of \f$ A \f$ and a value that cannot exist amounts to a value of \f$ A \f$. It is also the
absorbing element of the product, since a pair whose second component cannot exist cannot exist either:
\f$ A \times 0 \cong 0 \f$.

- **Cardinality**: 0, since no value of the type can be constructed.
- **Logic**: the empty type corresponds to falsity \f$ \bot \f$, and the function type \f$ A \to 0 \f$ corresponds to
  the negation \f$ \neg A \f$.
- **Computation**: in a total calculus, a closed term of type \f$ A \to 0 \f$ exists only when \f$ A \f$ is itself
  empty. In a language with general recursion or effects, a function whose return type is empty never returns: it
  loops, throws, or terminates the program. The code after its call is therefore unreachable.

C++ has no complete object type without values. The type `void` has an empty set of values, but it is an incomplete
type that no object has, and a function returning `void` returns normally. A class whose default constructor is
deleted keeps its copy and move constructors, so a value of the class can still be produced, for example by
`std::bit_cast`.

The attribute `[[noreturn]]` marks a function that never returns. Such a function is the runtime counterpart of a
function to the empty type, although the attribute is not part of its type:

@godbolt{doc/glossary/identity_empty.cpp,snippet}

The empty type has no counterpart in **KUMI**, since the library provides no sum type and C++ provides no empty
type.

---

# Unit Type {#kumi_unit}

The **unit type** 1 has exactly one value, often written \f$ () \f$. It is the identity element of the product,
\f$ A \times 1 \cong A \f$, since the second component of a pair whose second type has a single value carries no
information. The unit type is also the product of zero types, and its only value is the empty tuple.

- **Cardinality**: 1, since every object of the type has the same value.
- **Logic**: the unit type corresponds to truth \f$ \top \f$, whose proof is the single value of the type.
- **Information**: an object of the unit type carries no information, \f$ \log_2 1 = 0 \f$ bits.

The unit type of **KUMI** is kumi::unit, whose value is the constant [kumi::none](@ref kumi_none). The concept
kumi::concepts::unit_type defines which types are unit types for the library: a product type of size 0, such as
`kumi::tuple<>`, and `std::nullptr_t`.

@godbolt{doc/glossary/identity_unit.cpp,snippet}

An empty class such as `struct unit {};` has a single value as well, yet it models no product-type concept of the
library, since neither `std::tuple_size` nor `std::tuple_element` is specialized for it:

@godbolt{doc/glossary/identity_not_unit.cpp,snippet}

<div class="section_buttons">

| Previous                       |                           Next |
|:-------------------------------|-------------------------------:|
| [Background](@ref background)  |  [Product Types](@ref product) |

</div>
