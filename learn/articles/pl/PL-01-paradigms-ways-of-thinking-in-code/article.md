## The 60-second version

A programming paradigm is a disciplined way of organising computation: what counts as a building block, where state lives, and which changes stay easy.

- **Imperative and procedural** code specifies step-by-step updates to mutable memory, structured with sequences, branches, loops and subroutines ([[PL-01.01]]).
- **Declarative and logic** code describes *what* must hold rather than *how* to compute it; SQL plans relational algebra and Prolog searches via unification and backtracking ([[PL-01.02]]).
- **Functional** code composes pure expressions and makes adding operations easy; **object-oriented** code groups state with methods and makes adding new data variants easy—the expression problem ([[PL-01.03]]).
- **Real systems are multiparadigm**: dataflow pipelines, array vectorisation and event loops often sit inside one codebase, each owning the layer where it shines ([[PL-01.04]]).

Pick the paradigm that makes your invariants impossible to violate and your most common future change local.

## Use this when

**A codebase feels awkwardly bent around its language.** Often the problem is naturally relational, event-driven or data-transformation-heavy while the code is fighting mutable object graphs ([[PL-01.02]], [[PL-01.04]]).

**You are deciding how to decompose a module.** Ask whether future changes will mostly add new *kinds of data* (favour OO/open subtyping) or new *operations over fixed data* (favour FP/algebraic data types) ([[PL-01.03]]).

**Bugs come from shared mutable state.** Shifting the core calculation to pure functions removes aliasing surprises and makes testing trivial ([[PL-01.03]], [[PL-05]]).

**You are querying, filtering or scheduling over rules.** Reaching for SQL, a constraint solver or Datalog often replaces hundreds of brittle loop lines ([[PL-01.02]]).

**Not this topic:** type checking details are in [[PL-02]], lambda calculus and monads in [[PL-05]], and vtables and variance in [[PL-06]].

### Three ways to total a basket

You need the prices of available items only. Picture a loop that inspects each item and updates a running total. What decisions does the loop make on every visit?

It decides whether to keep the item, which value to take and how to combine it with earlier values. A functional pipeline names those steps filter, map and sum. A database query can describe the desired sum and condition while leaving the order of work to the engine. Try all three on an empty basket and check the result.

## When you're stuck on a problem like this

1. **Name the axis of change.** List the last five feature requests: did they add new variants or new operations? ([[PL-01.03]])
2. **Locate the mutable state.** Separate data that truly changes over time from values that are merely derived ([[PL-01.01]], [[PL-01.03]]).
3. **Check whether control flow is accidental.** Deeply nested loops computing joins or constraints usually want a declarative query ([[PL-01.02]]).
4. **Watch for hidden coupling.** Procedures sharing global flags behave like invisible edges in a dependency graph ([[PL-01.01]]).
5. **Do not force purity everywhere.** I/O boundaries, caches and tight numeric kernels are often clearest in imperative style ([[PL-01.04]]).

### Three small cases

**A reporting service runs 14 nested loops with manual hash maps.** Rewriting it as SQL joins and window functions lets the query planner pick index scans or hash joins automatically ([[PL-01.02]]).

**An AST compiler pass keeps adding virtual methods to 30 node classes.** Moving to algebraic data types and pattern matching keeps each pass in one file instead of scattering it across 30 classes ([[PL-01.03]]).

**A physics simulation slows down under heavy object allocation.** Switching the hot loop to structure-of-arrays imperative/array operations turns pointer chasing into sequential SIMD-friendly scans ([[PL-01.04]]).

## Cheat card

| Paradigm | Core unit | State model | Easy to extend | Typical tools |
|---|---|---|---|---|
| Imperative | Statement | Mutable memory | Direct hardware control | Assembly, C |
| Procedural | Subroutine | Local + scoped state | Stepwise workflows | C, Pascal, Go |
| Declarative / SQL | Relation / query | Immutable snapshot | New query plans | SQL, CSS, Make |
| Logic | Fact & rule | Logical variables | New rules | Prolog, Datalog |
| Functional | Pure expression | Immutable values | New operations | Haskell, OCaml, Elixir |
| Object-oriented | Object & message | Encapsulated state | New data types | Java, Smalltalk, Ruby |
| Array / vector | Whole array | Contiguous buffers | Bulk numeric ops | NumPy, APL, J |

**Key rules of thumb.**

- The **expression problem** compares rows (data variants) against columns (operations): FP makes adding columns cheap; OO makes adding rows cheap.
- **Imperative** answers *how*; **declarative** answers *what*.
- **Functional core, imperative shell** isolates I/O and mutation at the boundary while keeping domain logic pure and testable.

**The one sentence.** A paradigm is not a badge of taste; it is a choice of which invariants the code enforces automatically and which changes stay local.
