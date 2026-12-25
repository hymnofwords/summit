---
id: RARE-11.01
title: "Fast subset convolution"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["subset convolution", "ranked zeta transform", "Mobius transform", "sum over subsets", "set power series", "partition a set into two disjoint parts", "OR convolution", "covering product", "exponential of a set function", "n up to 20"]
---

> [!story] The two work crews
> A site manager has a handful of workers. For every possible crew, the manager knows how many ways that crew can lay the floor, and how many ways it can paint the walls. Each worker must do exactly one of the two jobs. For every group of workers, in how many ways can the group split into a floor crew and a painting crew and finish both jobs?
>
> Trying every split of every group works for ten workers. For twenty it means billions of additions, and the manager needs a better way to share work between groups.

**Subset convolution** combines two tables indexed by subsets. The answer for a set `S` adds `f[T] * g[S without T]` over every `T` inside `S`. The direct loop costs `O(3^n)`. The fast method, due to Björklund, Husfeldt, Kaski and Koivisto, costs `O(2^n n^2)`. Its idea is short: first compute something that is easy but slightly too generous, then keep only the part that is correct, using the **size** of the sets to tell the two apart.

### The picture: crews that may not share a worker

> [!picture] One group, every split
> Picture all the ways to hand each worker in a group one of two coloured helmets. The floor crew wears red, the painters wear blue. Nobody wears two helmets and nobody goes without.
>
> | On the site | In the mathematics |
> |---|---|
> | a worker | one of `n` elements, one bit of a mask |
> | a group of workers | a subset `S`, a number below `2^n` |
> | red-helmet crew | `T`, a subset of `S` |
> | blue-helmet crew | `S` without `T`, written `S ^ T` |
> | ways to lay the floor | `f[T]` |
> | ways to paint | `g[S ^ T]` |
> | answer for the group | `h[S]`, the subset convolution |

![One set of two elements split into two parts in all four ways](img/subset.svg)

### The idea in plain words

Asking for two crews that **do not overlap** and together make `S` is hard to do quickly. Asking for two crews whose **union** is `S`, overlaps allowed, is easy: there is a fast transform for it. So how do we remove the overlapping pairs?

Count heads. If two crews have union `S` and do not overlap, their sizes add up to exactly the size of `S`. If they overlap, the sizes add up to more. So we file every crew under its size, combine a size `i` table with a size `j` table using the union transform, and read the result only at sets of size `i + j`. Overlapping pairs land on smaller sets and are never read.

### A tiny example by hand

Take two elements, `a` and `b`. Let `f` hold `1, 2, 3, 4` and `g` hold `5, 6, 7, 8` for the sets empty, `{a}`, `{b}` and `{a,b}`.

> [!pause] Before the table: predict
> How many terms are added for the set `{a,b}`, and what is the total?

> [!pause] Predict the cost
> With `n` elements, how many pairs of a set and one of its subsets exist in total?

<details class="answer">
<summary>Then check</summary>

Each element is outside `S`, in `S` but not in `T`, or in `T`. That is three choices per element, so `3^n` pairs.

</details>

{{trace: RARE-11/subset.trace.md}}

The last row has four terms, one for each way to give `a` and `b` their helmets, and totals 60.

### The precise version

For set functions `f` and `g` on the subsets of `{0, ..., n-1}`, define `h[S]` as the sum of `f[T] * g[S ^ T]` over all `T` contained in `S`.

The **zeta transform** of `v` is the table whose entry at `X` is the sum of `v[S]` over all `S` inside `X`. The **Möbius transform** undoes it. Both take `n` passes of `2^n` steps: in the pass for one bit, every mask holding that bit adds (or subtracts) the entry of the mask without it.

The algorithm has five steps.

1. **Rank.** For each `k` from 0 to `n`, make a copy `a[k]` of `f` that keeps only the sets of size `k`, and `b[k]` likewise from `g`.
2. **Transform.** Apply the zeta transform to every layer.
3. **Multiply.** For each `k`, form `c = a[0]*b[k] + a[1]*b[k-1] + ... + a[k]*b[0]`, entry by entry.
4. **Invert.** Apply the Möbius transform to `c`.
5. **Filter.** Copy `c[S]` into `h[S]` only for sets `S` of size exactly `k`.

{{code: RARE-11/subset.teach.cpp region=solve}}

Rules to remember:

1. **Layers are indexed by set size**, from 0 to `n` inclusive, so there are `n + 1` of them.
2. **Zeta each layer once**, before any multiplication.
3. **Multiply in the transformed world**, adding the products for equal total size before inverting.
4. **Read only the matching layer** after inverting.
5. **Keep values reduced** so a product fits in 64 bits.

![Layers of equal total size are multiplied together](img/layers.svg)

### Why it works

**In one breath.** Zeta then multiply then Möbius counts pairs by their union, and among pairs with union `S`, exactly the disjoint ones have sizes adding to the size of `S`.

**In more detail.** Fix sizes `i` and `j`. After the zeta transform, the entry of `a[i]` at `X` is the sum of `f[A]` over sets `A` of size `i` inside `X`, and similarly for `b[j]`. Their product is the sum of `f[A] * g[B]` over all pairs with both `A` and `B` inside `X`, which is the same as pairs whose union is inside `X`. So the product is the zeta transform of the table whose entry at `U` is the sum over pairs with union exactly `U`. Applying Möbius recovers that table. Now look at an entry `U` with size `i + j`. A pair with union `U` satisfies `|A| + |B| = |U| + |A and B|`, so `|A and B| = 0`. The pair is disjoint, `B` equals `U` without `A`, and the entry is exactly the part of `h[U]` with `|T| = i`. Summing over `i + j = k` gives all of `h[U]`. Addition may be done before the Möbius transform because the transform is linear.

**Check on the tiny example.** For `{a,b}` and `k = 2` the three products cover sizes `0+2`, `1+1` and `2+0`: `1*8`, then `2*7 + 3*6`, then `4*5`. The pair `{a}` with `{a}` has size sum 2 but union `{a}`, so it is counted in the entry for `{a}` of the layer sum and thrown away by the filter. ✓

### What it costs

There are `2(n + 1)` forward transforms and `n + 1` inverse transforms, each `n * 2^(n-1)` additions, plus about `n^2 / 2 * 2^n` multiply-adds. The total is `O(2^n n^2)` time and `O(2^n n)` memory.

| n | direct loop, 3^n | fast method, about n^2 * 2^n | memory of the layers |
|---:|---:|---:|---:|
| 10 | 59 thousand | 102 thousand | tiny |
| 15 | 14 million | 7 million | 2 MB |
| 20 | 3.5 billion | 420 million | 168 MB |

The table shows something many people miss: below about `n = 14` the plain loop over submasks is as fast or faster, and it is far shorter. Use the fast method for `n` between roughly 17 and 21.

The values are counts, so they grow quickly and are kept modulo a prime. Each product of two reduced values is below about `10^18`, which fits in a signed 64-bit integer when reduced immediately.

### Example problem E1: splitting into cliques

> **Problem.** Given a small friendship graph, count the ways to split all people into groups in which every two members are friends. Groups have no names and no order.
>
> Limits: the stress tests use at most 7 people; the method handles about 20.
>
> Example: a path of three people has 3 such splits.

**Plan.** Let `clique[S]` be 1 when `S` is a non-empty clique. We want the sum over all unordered splits of `V` into cliques. Add the people one at a time. When person `i` arrives, every set containing `i` is split into the block holding `i`, which is `{i}` plus some `T` of earlier people, and a split of the remaining earlier people. That is precisely a subset convolution of the table `ways` over the first `i` people with the slice of `clique` for sets whose highest member is `i`.

{{trace: RARE-11/cliques.trace.md}}

Fixing the block of a particular person is what removes the ordering: each split has exactly one block containing `i`, so each split is counted once. The total work is a sum of convolutions of sizes 0, 1, up to `n - 1`, which is dominated by the last one.

**Testing.** The brute force assigns each person either to an existing group they are friends with entirely, or to a new group.

{{code: RARE-11/cliques.contest.cpp region=snippet}}

In the language of power series this computes the **exponential** of a set function: structures built from disjoint connected or valid pieces are the exponential of the structure on one piece. The same code counts splits into independent sets after replacing the clique test.

### Example problem E2: the covering product

> **Problem.** Each of two machines is configured with a set of features. `f[A]` machines of the first kind have feature set `A` and `g[B]` of the second kind have set `B`. For every `S`, count the pairs whose combined features are exactly `S`.
>
> Limits: the stress tests use `n ≤ 6`.
>
> Example: with one feature, `f = 1, 2` and `g = 3, 4` give `3, 18`.

**Plan.** Overlap is allowed here, so no layers are needed. Zeta both tables, multiply entry by entry, and apply Möbius. This is called the **OR convolution** or covering product.

{{trace: RARE-11/cover.trace.md}}

{{code: RARE-11/cover.contest.cpp region=snippet}}

**Testing.** The brute force loops over every pair `A`, `B` and adds into `A | B`.

The difference in cost is large, `O(2^n n)` against `O(2^n n^2)`, so read the statement carefully. The words **disjoint**, **each exactly once** and **partition** ask for subset convolution. The words **at least one of**, **union** and **covers** ask for the covering product.

### Contest version of the main routine

{{code: RARE-11/subset.contest.cpp region=snippet}}

### Speeding it up in practice

Three changes matter when `n` is 20.

**Swap the loop order.** Store the layers as one array per mask, so that the data for one mask sits together: `a[s][k]`. The multiplication step then reads two short rows in sequence, which is much kinder to the cache than jumping between large tables.

**Skip empty layers.** The zeta transform of the layer of size `k` is zero at every mask with fewer than `k` bits, and after Möbius only masks with exactly `k` bits are read. Both facts let you skip part of each loop.

**Delay the reductions.** With a modulus near `10^9`, about eighteen products fit in an unsigned 64-bit sum before it must be reduced. Since a layer sum has at most `n + 1` terms, one reduction per entry is often enough when `n` is 17 or less; check the bound before relying on it.

### Inverse, division and exponential

Because convolution works layer by layer, other operations on power series carry over. If `h = f * g` and `f[empty]` is invertible, then `g` can be recovered by solving layer by layer: the layer of size `k` of `g` in transformed form equals the layer of `h` minus the sum of `a[i] * g[k-i]` for `i` from 1 to `k`, divided by `f[empty]`. This costs the same `O(2^n n^2)`. The exponential and logarithm follow from the derivative identity, again one layer at a time. These are described here and not coded; the person-by-person method above is the shortest way to get an exponential and is what most contest solutions use.

### Where the technique is used

**Colouring.** The number of ways to cover all vertices with `k` independent sets is the `k`-th power of the indicator. Its smallest `k` with a non-zero entry is the chromatic number; for that question inclusion-exclusion gives an even shorter `O(2^n n)` method.

**Steiner trees.** The step that merges two subtrees at the same root is a min-sum subset convolution. With small integer weights it can be embedded into ordinary arithmetic by using polynomials in the cost.

**Counting spanning structures.** Connected subgraphs can be obtained from all subgraphs with a logarithm, the reverse of the exponential.

### Min-sum is different

The method needs subtraction: the Möbius transform subtracts. A table of minimum costs has no subtraction, so `min` cannot replace `+` directly. If costs are small integers below `W`, replace each value `v` by a term of degree `v` in a polynomial, convolve, and read the lowest degree with a non-zero coefficient; the cost grows by a factor of about `W`. If costs are large, stay with the `O(3^n)` submask loop.

### A full worked problem: fewest groups

A teacher wants to seat a class at as few tables as possible so that no two people who quarrel share a table. This is graph colouring. Let `ok[S]` be 1 when the group `S` contains no quarrelling pair. The number of ordered ways to cover the class with `k` disjoint good groups is the value at the full set of the `k`-fold subset convolution of `ok` with itself, after setting `ok[empty]` to zero so that no table is empty. The answer is the smallest `k` for which that value is non-zero.

Doing this naively costs `k` full convolutions. It can be done faster because the ranked and transformed form of `ok` never changes. Keep the running product in ranked transformed form and multiply by it again for the next `k`, without inverting in between. To test one `k` only the value at the full set is needed, and a single entry of a Möbius transform is an alternating sum costing `O(2^n)`.

There is one trap. The count is kept modulo a prime, so a true count that happens to be a multiple of the prime reads as zero. It is rare, and choosing the modulus at random from several large primes makes it harmless in practice.

### Reading the transform as inclusion and exclusion

The Möbius step is inclusion and exclusion written as a loop. The entry at `U` after inversion is the zeta value at `U`, minus the values at the sets with one element removed, plus those with two removed, and so on. The loop does this one element at a time, which is why it costs `n * 2^(n-1)` subtractions in place of `3^n` terms. Seeing it this way also explains the order of the two loops: the outer loop is over the element being processed and the inner loop over masks. Swapping them gives wrong results, because an entry would then use neighbours that are only partly updated.

A good habit is to test the pair alone: fill a table with random values, apply zeta, apply Möbius, and assert that the original comes back. It takes a minute and isolates the most common source of error before any convolution is involved.

### Where the picture breaks

> [!picture] Helmets and their limits
> The helmet picture is about splitting a group into two named crews.
>
> | The picture says | What to remember |
> |---|---|
> | red and blue are different jobs | swapping `f` and `g` changes nothing only because the product commutes |
> | every worker wears one helmet | the empty crew is allowed; set `g[empty]` to zero to forbid it |
> | crews are counted | the method needs additions and subtractions, not minima |
> | workers are distinct | identical elements need a multiset version with other tools |

### Mistakes and misconceptions

> [!watch] Forgetting the layers
> For one element with `f = 2, 3` and `g = 5, 7` you get `14 + 15 + 21 = 50` for the full set instead of 29. The 21 comes from taking the element twice. Without the layers by size the method counts covers, not divisions.

> [!watch] Reading all masks of a layer
> In the layer for size 2 the entry for mask 111 is not 0. It contains pairs that overlap. Only masks with **exactly** 2 bits are right there. Take the value of mask `m` from the layer with the number of its bits.

> [!watch] One layer too few
> For 3 elements the sizes are 0, 1, 2 and 3: four layers. With `n` layers the last one is missing, and the answer for the full set is 0 or lies outside the array. Reserve `n + 1`.

> [!watch] Negative values after going back
> The inverse transform only subtracts. Modulo 7, `2 − 5` is −3 in C++. If you then multiply by an inverse and print, the output is negative. Add the modulus in each step.

> [!watch] Counting divisions in both orders
> {a} and {b} for "red and blue" are two cases, for "two groups" only one. Dividing by 2 fails for the empty group, or modulo 2. Fix the group of the smallest element instead: then each division arises once.

> [!watch] Overflow in the layer sum
> Two residues multiply to nearly 10^18. Reduce after each product unless you have proved a bound on the number of terms.

> [!watch] Using it for small `n`
> For `n = 12`, walking through all submasks costs `3^12 = 531,441` steps, which takes no time at all. The fast method needs layers, transforms and care with sizes. Use it from about `n = 17` on, where `3^n` passes 10^8.

> [!watch] Allocating 21 tables of size 2^20 twice as vectors of long long
> That is over 330 MB. Store residues in 32 bits.

### Check yourself

**1. Predict.** For one element with f = 2, 3 and g = 5, 7, what is h at the set holding that element?

<details class="answer">
<summary>Two splits</summary>

`2*7 + 3*5 = 29`.

</details>

**2. True or false.** The covering product and subset convolution agree on the empty set.

<details class="answer">
<summary>Only one pair</summary>

True: the only pair for the empty set is empty with empty, for both.

</details>

**3. Find the bug.** The layer sum is inverted, then added to h at every mask.

<details class="answer">
<summary>Filter</summary>

Only masks whose bit count equals the layer index may be copied.

</details>

**4. What changes if.** you want splits into exactly three disjoint crews?

<details class="answer">
<summary>Convolve twice</summary>

Convolve the result with the third table; the cost stays of the same order.

</details>

**5. Compute by hand.** In the tiny example, what is h at the set holding b?

<details class="answer">
<summary>Two terms</summary>

`1*7 + 3*5 = 22`.

</details>

**6. Explain it back.** Why does size detect overlap?

<details class="answer">
<summary>Inclusion and exclusion</summary>

Two sizes add up to the size of the union plus the size of the overlap. So the layer `|A| + |B| = |S|` with the union `S` contains only pairs without an overlap.

</details>

**7. Cost.** About how much memory do the two layer families need at n = 20 with 32-bit values?

<details class="answer">
<summary>Count entries</summary>

`2 * 21 * 2^20 * 4` bytes, about 168 MB.

</details>

**8. Choose the tool.** Count pairs of feature sets whose union is everything.

<details class="answer">
<summary>Overlap allowed</summary>

The covering product: the two sets may overlap, only their union counts.

</details>

### Change one thing

Suppose the two crews must be disjoint but need not use everybody: the answer for `S` sums over disjoint `T` and `R` inside `S`. Predict before reading on. Convolve as before and then apply one more zeta transform to `h`, which adds up all the exact unions inside `S`.

Suppose instead the crews must overlap in exactly one worker. Loop over that worker `w`, restrict both tables to sets containing `w`, shift `w` out of both, convolve, and add the result back at sets containing `w`. The cost rises by a factor of `n`, and a smarter version reads the layer with total size one larger than the union.

### Variants and extensions

- **AND convolution:** the same three steps with sums over supersets.
- **XOR convolution:** the Walsh-Hadamard transform; no layers, but it needs division by `2^n`.
- **Exp and log for set functions.** The exponential of a set function counts all ways to divide a set into parts. It costs `n²·2ⁿ` too.
- **Smallest sum with small weights.** Write value `w` as `xʷ`. The lowest power in the product is the minimum. The cost grows with the largest weight.
- **Characteristic-two tricks** used in exact algorithms for finding long paths.

### What to practise next

- Write the direct submask loop first and use it as the checker for the fast routine.
- Implement zeta and Möbius from memory and test that one undoes the other.
- Count colourings of a graph with three colours with both methods.

### In a contest

Recognise the shape from the limits and the words. A bound such as `n ≤ 20` with a table given for every subset, together with a demand that two or more parts be disjoint, is the standard signal. A bound of `n ≤ 16` usually means the intended solution is the `3^n` loop. Before writing the fast version, check whether the problem has extra structure: if one of the two tables is non-zero only on sets of size one or two, a direct loop over those sets is `O(2^n n^2)` already with a much smaller constant.

Debug with `n` equal to 1 and 2, where every entry can be computed on paper, then compare with the direct loop on random tables up to `n = 8`. The three usual faults, a missing top layer, a missing filter and a negative residue, all show up at once in such a test.

### A worked trace of the layers

For the tiny example the layers are as follows, listing entries for empty, `{a}`, `{b}`, `{a,b}`. The `f` layers are `a[0] = 1,0,0,0`, `a[1] = 0,2,3,0` and `a[2] = 0,0,0,4`. After zeta they read `1,1,1,1`, then `0,2,3,5`, then `0,0,0,4`. The `g` layers after zeta read `5,5,5,5`, then `0,6,7,13`, then `0,0,0,8`.

For total size 1 the sum is `a[0]*b[1] + a[1]*b[0]`, which is `0,6+10,7+15,13+25`, that is `0,16,22,38`. Möbius gives `0,16,22,0`. The masks with one bit are `{a}` and `{b}`, so `h` receives 16 and 22.

For total size 2 the sum is `a[0]*b[2] + a[1]*b[1] + a[2]*b[0]`. Entry by entry this is `0`, then `12`, then `21`, then `8 + 65 + 20 = 93`. Möbius gives `0, 12, 21, 93 - 12 - 21 = 60`. Only the last entry is read, and it matches the trace. The values 12 and 21 are the overlapping pairs, `{a}` with `{a}` and `{b}` with `{b}`, caught and discarded.

### Checking your own implementation

Write three small programs side by side: the submask loop, the ranked transform and a random table generator. Run them together for every `n` from 0 to 8 with values near the modulus as well as small ones. Large values catch overflow, small values make a wrong entry easy to read, and `n = 0` catches code that assumes at least one element. Only after they agree should you time the fast routine at the largest size the problem allows, since a correct routine with a poor memory layout can still be several times slower than it needs to be.

Keep that small test program with your library, and run it again after any change to the loop order or the memory layout.

### Quick recap

- Disjoint splits of every set, in `O(2^n n^2)`.
- File by size, zeta, multiply equal totals, Möbius, filter.
- Without layers you get unions, not splits.
- Fix one element's block to count unordered partitions.
- Subtraction is essential, so minima need another route.
