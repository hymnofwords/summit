## The 60-second version

Functional programming builds software by composing **pure functions** over **immutable values**, rooted in Alonzo Church's lambda calculus.

- **Lambda calculus** needs only variables, abstraction ($\lambda x.\,e$), and application ($e_1\,e_2$). It is Turing-complete: Church encodings build booleans, numbers, and lists, and the **Y combinator** expresses recursion without named functions ([[PL-05.01]]).
- **Purity and immutability** yield **referential transparency** (safe substitution and memoisation). Persistent data structures like cons lists and **HAMTs** make immutable "updates" $O(\log_{32} n)$ via **structural sharing** ([[PL-05.02]]).
- **Higher-order functions** (`map`, `filter`, `fold`), **currying**, and composition replace boilerplate loops. **Tail call optimisation (TCO)** turns tail recursion into an $O(1)$-space loop ([[PL-05.03]]).
- **Functors, applicatives, and monads** are lawful interfaces for chaining values inside a context (`Maybe`, `Either`, `List`, `State`, `IO`)—separating pure transformation from effects ([[PL-05.04]]).

## Use this when

**A deep pipeline of null checks, error returns, or state plumbing obscures the core logic.** Lift the pipeline into `Option`/`Result` (`map` / `flatMap` / `andThen`) ([[PL-05.04]]).

**Multiple threads or undo-history snapshots must share large data safely.** Use persistent immutable structures with structural sharing ([[PL-05.02]], [[DS-13]]).

**Recursive code overflows the stack on large inputs.** Rewrite it in tail-recursive accumulator form (in TCO languages) or use a trampoline / explicit loop ([[PL-05.03]]).

**You want to understand what strict vs lazy evaluation really changes.** Compare applicative-order vs normal-order beta-reduction ([[PL-05.01]]).

**Not this topic:** type inference details (Hindley–Milner) are in [[PL-02.04]]; competitive-programming persistent segment trees are in [[DS-13]].

### What does the accumulator mean?

Multiply the numbers 2, 3 and 4 using a fold. Before reading anything, set the running result to one. After each step it becomes 2, then 6, then 24. Why start with one?

At every point the running value means the product of everything seen so far. One preserves the first factor and gives a consistent result for an empty list. Starting with zero would erase every factor. When you choose an initial value, ask what the operation should return before any input arrives.

## When you're stuck on a problem like this

1. **Follow the types.** For `map`, `ap`, and `bind`, write the input and output type signatures—usually only one implementation compiles ([[PL-05.04]]).
2. **Watch for accidental variable capture in substitution.** Always alpha-rename bound variables before beta-reducing if a free variable shares the same name ([[PL-05.01]]).
3. **Check whether an immutable update copies the whole array.** Lists prepend in $O(1)$ and append in $O(n)$; use a HAMT/vector trie for random access/update ([[PL-05.02]]).
4. **Confirm the recursive call is genuinely in tail position.** `1 + f(n - 1)` is *not* a tail call because `+ 1` still waits for `f` to return ([[PL-05.03]]).
5. **Do not confuse a monad with side effects.** `Maybe` and `List` are monads with zero I/O; a monad is simply a lawful sequencing pattern for *any* computational context ([[PL-05.04]]).

### Three small cases

**`fold_right` over a huge list blows the stack, while `foldl'` succeeds.** `fold_right` wraps calls around the recursion (not tail-recursive); strict `foldl'` updates an accumulator in tail position in $O(1)$ space ([[PL-05.03]]).

**Chaining three parsers returning `Result<T, ParseError>` creates nested `if err != nil` pyramids.** Using `andThen` (monadic bind) short-circuits automatically on the first `Err` ([[PL-05.04]]).

**An immutable cache in a multi-threaded server eliminates reader locks.** Replacing a pointer to a new persistent HAMT atomically lets old readers finish on their consistent snapshot ([[PL-05.02]]).

## Cheat card

| Concept | Core operation / law | Intuition |
|---|---|---|
| Alpha ($\alpha$) conversion | $\lambda x.\,x \equiv_\alpha \lambda y.\,y$ | Safe renaming of bound parameter |
| Beta ($\beta$) reduction | $(\lambda x.\,M)\,N \to_\beta M[x := N]$ | Function application by substitution |
| Normal order | Reduce leftmost outermost redex first | Finds normal form if one exists (Church–Rosser) |
| Applicative order | Reduce arguments before applying | Strict call-by-value; may diverge on unused arg |
| **Functor** | `fmap : (a -> b) -> F a -> F b` | Apply a plain function inside a context |
| **Applicative** | `ap : F (a -> b) -> F a -> F b` | Combine independent contexts |
| **Monad** | `bind : M a -> (a -> M b) -> M b` | Sequence dependent steps (next step sees previous value) |

**Monad laws:** left identity (`return a >>= f == f a`), right identity (`m >>= return == m`), associativity (`(m >>= f) >>= g == m >>= (\x -> f x >>= g)`).

**The one sentence.** Functional programming replaces hidden mutation over time with explicit, lawful composition of pure values and contexts.
