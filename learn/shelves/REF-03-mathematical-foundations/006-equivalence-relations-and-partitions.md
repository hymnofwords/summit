---
id: REF-03.006
title: "Equivalence relations and classes"
level: L3
book: MCS
pages: [429, 457]
---

An **equivalence relation** says "these count as the same". It divides a set into groups without overlap. Exactly these groups are what a DSU manages ([[GR-04]]).

### Definition

Reflexive (`x ~ x`), symmetric (`x ~ y` gives `y ~ x`), transitive (`x ~ y`, `y ~ z` gives `x ~ z`).

The **class** of `x` consists of everything that is equivalent to `x`. Two classes are either equal or have nothing in common.

*Why.* If `z` lies in the class of `x` and in that of `y`, then `x ~ z ~ y`, so `x ~ y`, and both classes are the same.

So equivalence relations and **partitions** are two views of the same thing. The number of partitions of `n` elements is the Bell number: 1, 2, 5, 15, 52 for `n = 1 … 5` ([[CMB-05.07]]).

### Examples

| Set | "the same" | Classes |
|---|---|---|
| whole numbers | same remainder when divided by `m` | `m` remainder classes |
| vertices | connected by a path | components |
| vertices of a directed graph | reachable both ways | strongly connected components |
| words | same letters | anagram groups |
| colourings | the same after turning | necklaces ([[CMB-05.01]]) |
| fractions `(p, q)` | `p·s = r·q` | rational numbers |

### Representatives

For each class, choose one member by a **fixed rule**: the smallest remainder, the sorted word, the smallest rotation, the reduced fraction. Then "equivalent?" becomes "equal representatives?". That works with `map` and hashing. In programs this is often the whole solution.

### Worked example: anagrams

The words `tea, eat, tan, ate, nat`. Representative: the letters sorted. `tea → aet`, `eat → aet`, `tan → ant`, `ate → aet`, `nat → ant`. Two classes: {tea, eat, ate}, {tan, nat}. Cost: sorting each word once, in place of comparing all pairs.

### Well defined?

If you calculate with classes, the result must not depend on the chosen representative. For remainders modulo `m`: if `a ≡ a'` and `b ≡ b'`, then `a + b ≡ a' + b'` and `a·b ≡ a'·b'`. So sums and products may be reduced at any time. **Not** for exponents: `2^1` and `2^4` differ modulo 3 (2 and 1), although `1 ≡ 4`.

This question should be asked for every "modulo" and for every hash: does the operation respect "the same"?

### Closing under the rules

Given only some pairs, the smallest equivalence that contains them is found by a DSU: each pair is one `unite`. For "equal" and "different" together (the enemy of my enemy), see the DSU with parity ([[GR-04]]).

> [!watch] "Similar" is not an equivalence
> "Differ by at most 1" is reflexive and symmetric but not transitive: 1 ~ 2 ~ 3, but not 1 ~ 3. Groups formed with it depend on the order. Comparing decimals with a tolerance has the same problem.
