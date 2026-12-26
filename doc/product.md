Product Types {#product}
=============

# Product Constructions {#product_construction}

A product combines several types into one, whose values contain a value of each combined type at once. Read as a
proposition, the product \f$ A \times B \f$ is the conjunction \f$ A \land B \f$, whose proof is a proof of
\f$ A \f$ together with a proof of \f$ B \f$. The product comes in two forms, which differ in how they
designate their components: by position in a tuple, and by [label](@ref kumi_nomenclature_label) in a record.

---

# Product Type {#kumi_product_type}

A **product type** \f$ T_1 \times \dots \times T_n \f$ has as values the
[tuples](https://en.wikipedia.org/wiki/Tuple) \f$ (x_1, \dots, x_n) \f$ whose component \f$ x_i \f$ has the type
\f$ T_i \f$, for a length \f$ n \f$ and component types fixed by the type:

\f[ (x_1, x_2, \dots, x_n) : T_1 \times T_2 \times \dots \times T_n \f]

The single introduction form of the product is the tuple, which takes exactly \f$ n \f$ components. The elimination
forms of the product are the projections. For \f$ 1 \le i \le n \f$, the projection \f$ \pi_i \f$ maps a value
\f$ x \f$ of the product to its \f$ i \f$-th component:

\f[ \pi_i : T_1 \times \dots \times T_n \to T_i, \qquad \pi_i(x) : T_i. \f]

Two equations relate the introduction form to the elimination forms. By the computation rule, a projection of a tuple
yields its component. By the uniqueness rule, a value of the product is the tuple of its projections:

\f[ \pi_i(x_1, \dots, x_n) = x_i, \qquad (\pi_1(x), \dots, \pi_n(x)) = x. \f]

For a sequence of indices \f$ i_1, \dots, i_k \f$ between 1 and \f$ n \f$, with \f$ k \ge 0 \f$, the projection onto
several indices maps a value of the product to the tuple of its components at these indices:
\f[ \pi_{i_1, \dots, i_k} : T_1 \times \dots \times T_n \to T_{i_1} \times \dots \times T_{i_k}, \qquad
    \pi_{i_1, \dots, i_k}(x) = (\pi_{i_1}(x), \dots, \pi_{i_k}(x)). \f]
Its codomain is the unit type 1 when \f$ k = 0 \f$, and the product of the single type \f$ T_{i_1} \f$, isomorphic
to \f$ T_{i_1} \f$, when \f$ k = 1 \f$. **KUMI** keeps `kumi::tuple<T>` and `T` distinct, so
the projection onto the single index \f$ i \f$ is \f$ \pi_i \f$ followed by the isomorphism. The map deletes
components when the indices omit some, permutes them when the indices change their order, and duplicates a component
when its index repeats.

The [projection](https://en.wikipedia.org/wiki/Projection_(relational_algebra)) of relational algebra is the image
of a relation under this map: it applies the map to every tuple of the relation and returns the set of the results,
in which two tuples equal at the chosen indices become one. In the unnamed perspective of
[Abiteboul, Hull, and Vianu](@ref bibliography-abiteboul), section 4.4, a tuple of arity \f$ n \f$ is an element of
\f$ \mathrm{dom}^n \f$, and projection indices can form any sequence, repetitions included. In their named
perspective, where a tuple maps attributes to values (section 3.2), the projection of section 4.4 takes a set of
attributes, without repetition and without order.

The product has two further properties:

- **Order**: the types \f$ A \times B \f$ and \f$ B \times A \f$ are distinct when \f$ A \ne B \f$, and isomorphic
  through the swap of the two components. A component is designated by its position, and the two components
  of \f$ A \times A \f$ differ in position.
- **Cardinality**: the cardinality of a type is the number of its values. The cardinality of the product is the
  product of the component cardinalities,
  \f$ \mathrm{Card}(A \times B) = \mathrm{Card}(A) \times \mathrm{Card}(B) \f$.

The library's positional product is the [aggregate](@ref glossary-aggregate-type) kumi::tuple (see
@ref kumi_tuple_related). It is initialized from a braced list, from which its deduction guide deduces its template
arguments. The functions kumi::make_tuple, kumi::tie, and kumi::forward_as_tuple also build a kumi::tuple. Its elements
may be [fields](@ref kumi_nomenclature_field), which give the components a name besides their position.

The projections are the `get` functions and the subscript operator, which takes a compile-time index. The literal `_c`
of the namespace kumi::literals builds such an index. Both forms of projection return a reference to the component.
They count from 0, while \f$ \pi_i \f$ counts from 1, so \f$ \pi_1 \f$ is the projection at index 0:

@godbolt{doc/glossary/product_tuple.cpp,snippet}

The algorithms of the group [Projections](@ref kumi_projections) count the indices from 0 and compute three kinds of
maps:

- **Projection onto one index**: kumi::front and kumi::back return a reference to the first and the last
  component of a non-empty kumi::tuple, \f$ \pi_1 \f$ and \f$ \pi_n \f$. On a kumi::record, they return the value of
  the first and the last field, where `get` by index returns the field.
- **Projection onto several indices**:
  - kumi::reorder computes \f$ \pi_{i_1, \dots, i_k} \f$ for any sequence of indices, a single index giving a
    product of one component.
  - kumi::extract keeps the components whose indices go from `B` inclusive to `E` exclusive in steps of `S`.
  - kumi::filter keeps the components whose stored type satisfies a predicate, reference qualifiers included.
  - These three algorithms keep the element types of their argument, references and `const` included.
  - Other algorithms compute such projections as well:
    - kumi::pop_front, kumi::pop_back, and kumi::remove.
    - kumi::reverse, kumi::rotate_left, and kumi::rotate_right.
    - kumi::filter_not, kumi::unique, and kumi::all_unique.
- **Pair of projections**: kumi::split and kumi::partition return the pair \f$ (f(x), g(x)) \f$ of two
  projections \f$ f \f$ and \f$ g \f$ onto several indices.

@godbolt{doc/glossary/product_projections.cpp,snippet}

On a kumi::record, kumi::reorder selects the fields by index, and kumi::reorder_fields selects them by label. Both
reject a repeated index or label, since a record has each label once.

The C++ standard library tuple types model kumi::concepts::product_type as they are, so every **KUMI** algorithm
accepts them without conversion. Each of them has a **KUMI** counterpart:

<center>

| Standard library type   | **KUMI** counterpart     |
|:------------------------|:-------------------------|
| `std::pair<T1, T2>`     | `kumi::tuple<T1, T2>`    |
| `std::tuple<Ts...>`     | `kumi::tuple<Ts...>`     |
| `std::array<T, N>`      | `kumi::array<T, N>`      |

</center>

---

# Power Type {#kumi_power_type}

A **power type** \f$ T^n \f$ is the product \f$ T \times \dots \times T \f$ of \f$ n \f$ copies of one type
\f$ T \f$. It is isomorphic to the function type \f$ \{1, \dots, n\} \to T \f$ from the indices to the
components. A value of \f$ T^n \f$ is an array of \f$ n \f$ values of type \f$ T \f$. The cardinality of
\f$ T^n \f$ is \f$ \mathrm{Card}(T)^n \f$. The type \f$ T^0 \f$ has no component and is isomorphic to the unit
type 1, which is the identity element of the product up to isomorphism.

Since every component of a power type has the type \f$ T \f$, an index known only at run time can select a value of
type \f$ T \f$. In a type system without dependent types, the same index into a heterogeneous product yields at most
a value of the sum of the component types, which is `std::variant` in C++. Only a compile-time index yields the
component at its own type. **KUMI** indexes every product type at compile time only, power types included.

kumi::array and a kumi::tuple of equal element types both represent \f$ T^n \f$. **KUMI** treats as power types the
types that declare their element type as `value_type`:

- kumi::array and std::array model kumi::concepts::power_type for any element type, `const` types included, and
  kumi::array for reference types as well.
- A kumi::tuple of equal element types has no `value_type`. It models
  kumi::concepts::homogeneous_product_type but not kumi::concepts::power_type.

kumi::array (see @ref kumi_array_related) is indexed at compile time only, through `operator[]` with a
kumi::index_t, as in `a[1_c]`. The empty `kumi::array{}` deduces to `kumi::array<void, 0>`, and kumi::cat of a
non-empty kumi::array and `kumi::array{}`, in either order, gives that array.

The **kind** of a product type is kumi::array, kumi::tuple, or kumi::record for an instance of these templates, and
the type itself for a user-defined product type. An algorithm gives its result the kind that the kumi::builder of
its input makes. With several inputs, kumi::map uses the builder of its first input, while kumi::cat and kumi::zip
use the builder of their kumi::common_product_type.

- On a power type, the result is a kumi::array when the components of the result have one type, and a kumi::tuple
  when they differ. kumi::map with a function returning one type gives a kumi::array, and kumi::push_back of a
  `double` onto an array of `int` gives a kumi::tuple. kumi::tiles of a kumi::array thus gives a kumi::array when
  its tiles have one size, and a kumi::tuple when the last one is shorter.
- On a record type, the result is a kumi::record when its components are fields, whether or not they have one type,
  and a kumi::tuple when they are not fields. kumi::map gives a kumi::record, and kumi::tiles gives a
  kumi::tuple of records.
- On any other product type, kumi::tuple, std::pair, and std::tuple included, the result is a kumi::tuple.
- On a type whose kumi::builder is specialized, the result is the product type that the builder makes when the
  components are valid arguments of the builder. Otherwise, the **KUMI** builders make a kumi::array or a
  kumi::tuple.

An empty result is `kumi::array<>` on a power type, `kumi::record<>` on a record type, and `kumi::tuple<>`
otherwise.

kumi::zip, kumi::zip_min, kumi::zip_max, and kumi::cartesian_product return a kumi::tuple whatever their inputs.
Their result is a sequence of groups, each made of one element of each input, so kumi::zip of two
`kumi::array<int, 3>` returns a kumi::tuple of three `kumi::array<int, 2>`. The groups differ in type when an input
has components of different types. A kumi::array cannot contain such groups, since its elements all have one type.
kumi::zip_max pads the shorter inputs with the kumi::unit value kumi::none, so its groups differ in type whenever
the input sizes differ. If kumi::zip_max returned a kumi::array for equal sizes and a kumi::tuple otherwise, the kind
of its result would change with the input sizes.

kumi::tuple stores the elements of a homogeneous tuple of size greater than 1 as an array, when they are neither
references nor empty types. This storage leaves the interface of kumi::tuple unchanged.

A kumi::array prints its components between brackets, and a kumi::tuple between parentheses:

@godbolt{doc/glossary/power.cpp,snippet}

---

# Record Type {#kumi_record_type}

A **record type** \f$ \{l_1 : T_1, \dots, l_n : T_n\} \f$ designates its components by distinct labels instead of
positions, and it is isomorphic to the product \f$ \prod_{l \in L} T_l \f$ indexed by a finite set
\f$ L \f$ of labels. Its values are the [records](https://en.wikipedia.org/wiki/Record_(computer_science))
\f$ \{l_1 = x_1, \dots, l_n = x_n\} \f$, in [Pierce's notation](@ref bibliography-pierce), section 11.8:

\f[ \{l_1 = x_1, \dots, l_n = x_n\} : \{l_1 : T_1, \dots, l_n : T_n\} \f]

C, C++, and Rust call such a type a structure, while Pascal, Ada, and the ML family languages call it a record.
Inheritance and the other object-oriented additions are outside this definition.

A record's projections are labeled. The projection \f$ \pi_l \f$ maps a record to the value of its field
labeled \f$ l \f$, and Pierce writes this value \f$ x.l \f$:

\f[ \pi_{l_i}(x) : T_i \f]

Two properties distinguish the record from the tuple:

- **Labels**: a component is designated by its label rather than by its position, so a projection names the field
  that it reads, as `%get<"x">(r)` does. Each label is unique within the record.
- **Permutation**: the record calculi differ on the field order. Standard ML identifies the record types that differ
  only in their field order, whereas Pierce's basic calculus keeps the order in the type and relates the permuted
  types by the subtyping rule S-RcdPerm (Pierce, section 15.2).

The library's labeled product is the aggregate kumi::record (see @ref kumi_record_related). Like kumi::tuple, it
is initialized from a braced list, whose elements are fields. Each field binds an identifier to a value. Two record
types that differ only in their field order are distinct, and neither converts to the other. The comparison and the
assignment of two such records match the fields by identifier, whatever their order.

The projection by name takes the field identifier, such as `"x"_id`, in the subscript or in `get`. The form
`%get<"x">` takes the label alone, as a kumi::str:

@godbolt{doc/glossary/product_record.cpp,snippet}

A record's fields also have an index order, which is their declaration order. `std::tuple_size`,
`std::tuple_element`, and the `get` overloads that take an index expose this order. An access by index returns the
field, while an access by label returns its value, of type \f$ T \f$. The field type \f$ \{l : T\} \f$ combines the
label and the value type. The positional algorithms that keep a record's fields, such as kumi::rotate_left and
kumi::reverse, return a record, while an algorithm that adds a component without a label, such as kumi::push_back,
returns a kumi::tuple of the fields and of that component.

<div class="section_buttons">

| Previous                            |                              Next |
|:------------------------------------|----------------------------------:|
| [Identity Elements](@ref identity)  | [Bibliography](@ref bibliography) |

</div>
