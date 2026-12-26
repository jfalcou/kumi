Glossary {#glossary}
========

# C++ Vocabulary {#glossary-cpp-vocabulary}

## Aggregate type {#glossary-aggregate-type}

An [aggregate](https://eel.is/c++draft/dcl.init.aggr) is an array, or a class that has none of the following
([[dcl.init.aggr]/1](https://eel.is/c++draft/dcl.init.aggr#1)):

- a user-declared or inherited constructor.
- a private or protected direct non-static data member.
- a private or protected direct base class.
- a virtual function or a virtual base class.

The elements of an aggregate class are its direct base classes, then its non-static data members. A braced list
initializes them in order, and its inner braces can be omitted, a rule named brace elision. Since C++20, a parenthesized
list initializes them as well, without brace elision.

kumi::tuple and kumi::record are aggregates with a single member that stores the elements, so that a braced list
initializes them by brace elision, whereas a parenthesized list such as `kumi::tuple<int, float> t(1, 2.f)` does not
compile:

@godbolt{doc/glossary/vocabulary_aggregate.cpp,snippet}

## Containers {#glossary-containers}

A C++ standard library [container](https://eel.is/c++draft/containers) stores objects of a single value type. The
standard library provides three kinds of containers, and container adaptors:

- sequence containers, such as `std::vector` and `std::array`.
- associative containers, such as `std::set`.
- unordered associative containers, such as `std::unordered_map`.
- container adaptors, such as `std::stack`.

A sequence container with a fixed size and contiguous storage resembles a homogeneous product type, and `std::array`
models kumi::concepts::product_type.

**KUMI** describes containers by two concepts of its own:

- kumi::concepts::container accepts built-in arrays and classes that have the member types `value_type` and
  `size_type` and the functions `size`, `begin`, and `end`.
- kumi::concepts::static_container also requires a size known at compile time. The size comes from a built-in array, a
  `std::tuple_size` specialization, or a class template of the form `Container<T, N>`.

@godbolt{doc/glossary/vocabulary_containers.cpp,snippet}

## Empty Base Optimization {#glossary-empty-base-optimization}

A class type other than a union is empty when it has none of the following
([[meta.unary.prop]](https://eel.is/c++draft/meta.unary.prop), `is_empty`):

- a non-static data member other than a subobject of zero size.
- a virtual function.
- a virtual base class.
- a non-empty base class.

An object of an empty class still occupies at least one byte, so that two distinct objects have distinct addresses.
Potentially-overlapping subobjects are exempt from this rule
([[intro.object]/7](https://eel.is/c++draft/intro.object#7)). They are the base class subobjects and the members
declared `[[no_unique_address]]`.

The [empty base optimization](https://eel.is/c++draft/intro.object#8) gives an empty base class subobject the size zero.
The standard requires it for a standard-layout base class without non-static data members, and leaves it to the
implementation for any other empty base class ([[intro.object]/8](https://eel.is/c++draft/intro.object#8)). Two
subobjects of similar types cannot have the same address, so the optimization does not apply where it would give them
one ([[intro.object]/10](https://eel.is/c++draft/intro.object#10)).

The optimization saves one byte and the padding that follows it for each tag object or stateless function object stored
as a base class rather than as a member. Outside the Microsoft ABI, **KUMI** applies the optimization to the elements of
a kumi::tuple that have an empty, non-final type, and does not use `[[no_unique_address]]`. An element of such a type
takes no storage of its own:

@godbolt{doc/glossary/vocabulary_ebo.cpp,snippet}

## Structural type {#glossary-structural-type}

A [structural type](https://eel.is/c++draft/temp.param#12) is a scalar type, an lvalue reference type, or a literal
class type whose base classes and non-static data members are all public, non-mutable, and of structural types or arrays
of them ([[temp.param]/12](https://eel.is/c++draft/temp.param#12)). Since C++20, a non-type template parameter can have
any structural type, floating-point types and structural class types included. C++17 restricted it to integral and
enumeration types, pointers and lvalue references to objects and functions, pointers to members, `std::nullptr_t`, and
placeholder types.

**KUMI** passes a label as a template argument of the structural type kumi::str, as in the projection `get<"x">` of a
record.

The libstdc++ `std::tuple` has non-public base classes, so it is not a structural type. A kumi::tuple whose element
types are structural is itself a structural type, and its values are valid template arguments:

@godbolt{doc/glossary/vocabulary_structural.cpp,snippet}

## Tuple Protocol {#glossary-tuple-protocol}

The tuple protocol is the informal name of the conditions under which a structured binding decomposes a class through
`std::tuple_size`, `std::tuple_element`, and `get`. The standard does not define this term. A structured binding
decomposes a type `E` this way when `std::tuple_size<E>` names a complete class type with a member named `value`
([[dcl.struct.bind]/7](https://eel.is/c++draft/dcl.struct.bind#7)). The binding of index `I` then has the type
`std::tuple_element<I, E>::type`, and one of two calls initializes it:

- `e.get<I>()`, when the lookup of `get` in `E` finds a member function template whose first template parameter is a
  non-type parameter.
- `get<I>(e)` otherwise, with `get` found by argument-dependent lookup alone.

Structured bindings decompose two other kinds of types without the protocol
([[dcl.struct.bind]/8](https://eel.is/c++draft/dcl.struct.bind#8)):

- arrays.
- classes whose non-static data members are all direct members of the class or of one of its base classes, and are
  accessible where the binding is declared.

C++ has no reflection before C++26, so a class with inaccessible members is decomposed through hand-written
specializations of `std::tuple_size` and `std::tuple_element` and a hand-written `get`. **KUMI** uses the same three
templates on a product type, but its algorithms call `get<I>(t)` unqualified. Argument-dependent lookup then finds a
free function and never a member function, so kumi::apply rejects a class whose only `get` is a member, while a
structured binding decomposes it. The concept kumi::concepts::product_type requires `std::tuple_size` and
`std::tuple_element` alone. The library algorithms accept a kumi::tuple and any class that has specializations of these
two templates and a free `get<I>` returning a reference to a member for each value category. The class `ns::people` is
adapted this way:

@godbolt{doc/glossary/vocabulary_adapt_tuple.cpp,snippet}

A class becomes a record under three conditions:

- its elements are kumi::field types.
- its `get` takes an identifier.
- kumi::is_record_type_v is specialized for it, or it declares a member alias `is_record_type`.

The class `geo::point` is adapted as a record this way. Its `get` takes a field identifier and returns a reference for
each value category:

@godbolt{doc/glossary/vocabulary_adapt_record.cpp,snippet}

# Nomenclature {#glossary-nomenclature}

Five terms name the stored types of a product type, its accessed types, and the metadata that designate its components:

<center>

| Notion                                                | Formal analogy               | Domain            | Example                    |
|:------------------------------------------------------|:-----------------------------|:------------------|:---------------------------|
| [Element](@ref kumi_nomenclature_element)             | Component type \f$ T_i \f$   | Stored type       | `float`                    |
| [Field](@ref kumi_nomenclature_field)                 | Pair \f$ (I, S) \f$          | Schema            | `"velocity"_id = 1.f`      |
| [Identifier](@ref kumi_nomenclature_identifier)       | Key                          | Metadata          | `"my_data"_id`             |
| [Label](@ref kumi_nomenclature_label)                 | Name                         | Keys, diagnostics | `"velocity"` as kumi::str  |
| [Member](@ref kumi_nomenclature_member)               | Type of a projection         | Access            | `float const&`             |

</center>

## Element {#kumi_nomenclature_element}

An **element** is the type of the component at a given position of a product type, the type \f$ T_i \f$ in the product
\f$ T_1 \times \dots \times T_n \f$. The trait kumi::element_t is defined as
`std::tuple_element_t<I, std::remove_cvref_t<T>>`. It gives the element's declared type, reference and cv-qualifiers
included. The elements of `kumi::tuple<int&, int const>`, for instance, are `int&` and `int const`. On a record, the
element at an index is the field type, while kumi::stored_element_t gives the value type of the field. This type is
`float` for a record built from `"x"_id = 1.f`:

@godbolt{doc/glossary/element.cpp,snippet}

## Field {#kumi_nomenclature_field}

A **field** binds an identifier to a value. The class template kumi::field stores a value of a type `T` under an
identifier `Id`. The expression `"x"_id = 42` builds a field, and the stream insertion of a field prints its label and
its value. The type of a field is the ordered pair \f$ (I, S) \f$ of an identifier \f$ I \f$ and a value type
\f$ S \f$, and kumi::stored_element_t gives \f$ S \f$. This pair is also the single-field record type
\f$ \{I : S\} \f$. The fields of a kumi::record, or of a kumi::tuple whose elements are fields, define its schema:

@godbolt{doc/glossary/field.cpp,snippet}

## Identifier {#kumi_nomenclature_identifier}

An **identifier** is a type that designates a field of a product type independently of its position and of its
offset in memory. The value `"x"_id`, for instance, has the identifier type `kumi::name<"x">`. The concept
kumi::concepts::identifier requires a nested type named `type`. The concept kumi::concepts::index describes the integral
constants that designate a component by its position, and requires a member `value`. A type with both, such as
`std::integral_constant`, models both concepts, and kumi::concepts::projection accepts an identifier or an index:

@godbolt{doc/glossary/identifier.cpp,snippet}

## Label {#kumi_nomenclature_label}

A **label** is the name of an identifier as a string known at compile time, which a field's `label()` function returns.
The library uses labels in its diagnostics, and as keys in the projection `%get<"x">` of a record or a tuple. A
`const char*` template argument cannot point to a string literal, and `std::string_view` is not a structural type. The
type of a label is therefore kumi::str, which is a structural class of fixed size:

@godbolt{doc/glossary/label.cpp,snippet}

## Member {#kumi_nomenclature_member}

A **member** is the result type of the projection `%get<I>(t)`. The trait kumi::member_t gives it as
`decltype(%get<I>(std::declval<T&&>()))`. On kumi::tuple, the member is the element with the value category and the
`const` of the product type applied by reference collapsing. A `kumi::tuple<int>` named `t` has these members:

- `int&` for `%get<0>(t)`.
- `int&&` for `%get<0>(std::move(t))`.
- `int const&` for `%get<0>(t)` when `t` is `const`.

On a `kumi::tuple<int&>`, the first two calls both have the type `int&`. On an adapted type whose `get` returns by
value, the member is that value type. On a record, the member at an index is a reference to the field, and
kumi::stored_member_t gives the reference to the field value:

@godbolt{doc/glossary/member.cpp,snippet}
