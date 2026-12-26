Background {#background}
==========

# Type-Theoretic Foundations {#background-foundations}

[Type theory](https://en.wikipedia.org/wiki/Type_theory) studies type systems, the formal rules by which a language
assigns types to its terms and builds new types from existing ones.
[Product types](@ref kumi_product_type) are one family of these constructions. **KUMI** implements them and takes its
vocabulary from type theory. Tuples and their projections are written in the
[usual mathematical notation](https://en.wikipedia.org/wiki/Product_type), \f$ (x_1, \dots, x_n) \f$ and
\f$ \pi_i \f$. Records are written in [Pierce's notation](@ref bibliography-pierce),
\f$ \{l_1 = x_1, \dots, l_n = x_n\} \f$.

---

# Origin {#origin}

Bertrand Russell introduced the ramified theory of types in 1908 to avoid the paradoxes of naive
[set theory](https://en.wikipedia.org/wiki/Set_theory). Alonzo Church simplified it in 1940 into the simple theory of
types, on which the typed lambda calculi rest.

Two styles of typing have coexisted since then. In the Church style, every term has a type by construction. In the
Curry style, the terms are untyped and the type system assigns types to some of them.

---

# Curry-Howard Correspondence {#curry_howard}

The [Curry-Howard correspondence](https://en.wikipedia.org/wiki/Curry%E2%80%93Howard_correspondence) relates
intuitionistic logic to the typed lambda calculi: each connective of intuitionistic propositional logic has a
counterpart type former, and a proof of a formula corresponds to a term of the matching type. Types and terms then
have a logical reading:

+ a **type** reads as a proposition,
+ a **term** of that type reads as a proof of that proposition, whether the term is a value or a program.

Classical principles such as the excluded middle or Peirce's law have no closed term in the simply typed lambda
calculus with products, sums, and the empty type. [Griffin](@ref bibliography-griffin) showed in 1990 that control
operators such as `call/cc` receive the types of these principles.

Each type former of the correspondence has a nearest C++ construct, except the empty type, which C++ does not have:

<center>

| Logic name  | Logic notation      | Type notation       | Type name                  | C++ approximation                          |
|:------------|:--------------------|:--------------------|:---------------------------|:-------------------------------------------|
| Truth       | \f$ \top \f$        | \f$ 1 \f$           | Unit type                  | `std::monostate`, kumi::unit               |
| Falsity     | \f$ \bot \f$        | \f$ 0 \f$           | Empty type                 | none                                       |
| Implication | \f$ A \to B \f$     | \f$ A \to B \f$     | Function type              | the function type `B(A)`                   |
| Negation    | \f$ \neg A \f$      | \f$ A \to 0 \f$     | Function to the empty type | `[[noreturn]] void f(A)`                   |
| Conjunction | \f$ A \land B \f$   | \f$ A \times B \f$  | Product type               | `std::tuple<A, B>`, `kumi::tuple<A, B>`    |
| Disjunction | \f$ A \lor B \f$    | \f$ A + B \f$       | Sum type                   | `std::variant<A, B>`                       |

</center>

---

# Fundamentals {#fundamentals}

A type theory starts from base types, such as **nat** and **bool**, and builds every other type from them. The values of
**nat** are 0 and the iterated applications of the successor \f$ S : \mathrm{nat} \to \mathrm{nat} \f$, written 1, 2,
and so on. The values of **bool** are the constants true and false. The atomic terms are these constants together
with the variables.

A **formal variable** stands for an arbitrary term of a given type and has no computation rule of its own. It is
bound when an abstraction introduces it, as \f$ x \f$ is in \f$ \lambda x.\, x \f$, and free otherwise.

A **typing judgment** \f$ \Gamma \vdash t : T \f$ states that the term \f$ t \f$ has the type \f$ T \f$ under the
context \f$ \Gamma \f$. The context assigns a type to each free variable of \f$ t \f$. A constant is typed in the empty
context, and a free variable requires an assumption on its type:

\f[
  \vdash \mathrm{true} : \mathrm{bool} \qquad \vdash 42 : \mathrm{nat}
  \qquad x : \mathrm{bool} \vdash x : \mathrm{bool}
\f]

The type of the functions from \f$ \sigma \f$ to \f$ \tau \f$ is written \f$ \sigma \to \tau \f$. Every
function of the lambda calculus takes one argument, so the addition of two numbers is curried and takes them one at a
time. The arrow associates to the right by convention, so the parentheses are optional in the type of curried addition
on natural numbers:
\f[ \mathrm{add} : \mathrm{nat} \to (\mathrm{nat} \to \mathrm{nat}) \f]
Applied to one argument, the function add returns a function of type \f$ \mathrm{nat} \to \mathrm{nat} \f$.

A lambda term \f$ \lambda x.\, t \f$ defines a new function by abstraction over the variable \f$ x \f$ in the term
\f$ t \f$. It corresponds to an anonymous function in a programming language, such as a C++ lambda expression. The
identity function \f$ \lambda x.\, x \f$ has the type \f$ T \to T \f$ for any type \f$ T \f$.

---

# Type Cardinality {#cardinality}

The cardinality of a set is the number of its elements. A type is read as the set of its values, so its cardinality is
the number of distinct values that an object of that type can take. The type bool has cardinality 2, since its set of
values is \f$ \{\mathrm{true}, \mathrm{false}\} \f$, whereas nat has an infinite cardinality. An object of a finite
type of cardinality \f$ n \f$ contains at most \f$ \log_2 n \f$ bits of information. Each type construction corresponds
to an arithmetic operation, which computes the cardinality of the compound type from the cardinalities of its parts.

---

# Correspondence with KUMI {#kumi_correspondence}

A lambda term denotes a function, and a well-typed term denotes a value of its type. **KUMI** stores and decomposes
the values of product types. The types kumi::tuple, kumi::record, and kumi::array store such values and model the
concept kumi::concepts::product_type.

<center>

| Term                          | Type                                               | **KUMI**                                                    |
|:------------------------------|:---------------------------------------------------|:------------------------------------------------------------|
| \f$ \lambda x.\, x \f$        | \f$ T \to T \f$                                    | a callable, which kumi::map applies to each element of a product type |
| \f$ (x_1, \dots, x_n) \f$     | \f$ T_1 \times \dots \times T_n \f$                | kumi::tuple, and kumi::array when all the \f$ T_i \f$ are equal |
| projection \f$ \pi_i \f$      | \f$ T_1 \times \dots \times T_n \to T_i \f$        | %kumi::get at the index \f$ i - 1 \f$, which returns a reference to the component |

</center>

@note Pierce, Harper, Barendregt, and Wadler treat these notions in works listed in the
[Bibliography](@ref bibliography).

<div class="section_buttons">

|                               Next |
|-----------------------------------:|
| [Identity Elements](@ref identity) |

</div>
