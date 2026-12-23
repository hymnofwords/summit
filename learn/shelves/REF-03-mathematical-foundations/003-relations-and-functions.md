---
id: REF-03.003
title: "Relations and functions"
level: L2
book: MCS
pages: [101, 143]
---

A **relation** says which pairs belong together. A **function** is a relation in which each element of the left side has exactly one partner.

### Properties of a function `f: A → B`

| Word | Meaning | In terms of arrows |
|---|---|---|
| injective | different inputs, different results | at most one arrow arrives at each element of B |
| surjective | every element of B is hit | at least one arrives |
| bijective | both | exactly one |

For finite sets: injective gives `|A| ≤ |B|`, surjective `|A| ≥ |B|`, and bijective `|A| = |B|`. The first one, reversed, is the **pigeonhole principle** ([[CMB-01.07]]).

**If `|A| = |B|` is finite**, one of the two is enough: injective already means bijective. That is why it is enough to test "all values different" for a permutation of 1 … n.

### Counting

With `|A| = k`, `|B| = n`: there are `n^k` functions, `n·(n − 1)·…·(n − k + 1)` injective ones and `n!·S(k, n)` surjective ones, with the Stirling numbers of the second kind ([[CMB-05.06]]).

### Worked example

From {1, 2, 3} to {a, b}: `2^3 = 8` functions. Not surjective are the two constant ones, so 6 are surjective. By the formula: `2!·S(3, 2) = 2·3 = 6` ✓. Injective: `2·1·0 = 0`.

### Composition and inverse

`(g ∘ f)(x) = g(f(x))`: first `f`, then `g`. The order matters. For bijections: `(g ∘ f)^−1 = f^−1 ∘ g^−1`, like socks and shoes: what was put on last comes off first.

As arrays: `h[i] = g[f[i]]`. The inverse permutation: `inv[p[i]] = i`.

### Properties of a relation on one set

| Property | Meaning | Example |
|---|---|---|
| reflexive | `x R x` always | `≤`, equal |
| irreflexive | `x R x` never | `<` |
| symmetric | `x R y` gives `y R x` | "is a friend of" |
| antisymmetric | both directions only for equal ones | `≤`, divides |
| transitive | `x R y R z` gives `x R z` | `<`, reachable |

Reflexive, symmetric and transitive: an **equivalence** ([[REF-03.006]]). Reflexive, antisymmetric and transitive: a **partial order** ([[REF-03.005]]).

A relation on `n` elements is a table of zeros and ones, or a directed graph. The composition of two relations is the product of the tables with "or" and "and". The **transitive closure**, meaning everything that is reachable, is found with Warshall's method in `O(n³/64)` ([[GR-06]]).

> [!watch] "Not symmetric" is not "antisymmetric"
> A relation can be both (equality), or neither.
