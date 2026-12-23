---
id: ALG-03.09
title: "The vector-space theory behind the XOR basis"
level: L6
hard: true
prereqs: [ALG-03.08]
cues: ["system of XOR equations", "number of solutions modulo 2", "lights out", "why the basis size is fixed"]
---

> [!story] The exam on the machine
> A machine has 30 toggles and 40 lamps, each lamp lit by an odd number of its toggles. You see which lamps are on. Which toggle settings are possible, and how many?
>
> Trying all 2^30 settings is a billion trials for each observation.

The first idea is to guess and repair: fix one lamp at a time by flipping a toggle. Each flip disturbs other lamps, so you go in circles. The problem is not search. It is **structure**. Each lamp is one equation over two values, and the basis from [[ALG-03.01]] already knows how to handle it.

This lesson names the structure. It proves the things the earlier lessons used: why the rank does not depend on the order, why the counts come out as powers of two, and why the transforms can be undone.

### The picture: a map with flip directions

> [!picture] Streets that only go there and back
> Imagine a town where each street takes you a fixed step, and walking it twice returns you. Your position is which streets you used an odd number of times. A basis is a set of streets from which every reachable corner comes exactly once.
>
> | In the town | In the algebra |
> |---|---|
> | a position | a vector over GF(2) |
> | walking a street | adding a vector (XOR) |
> | reachable corners | the span |
> | streets nobody can replace | independent vectors |
> | the number of such streets | the dimension |
>
> **Where the picture breaks:** real streets have direction and length. Here only odd or even counts matter.

> [!picture] A second view: a leaking funnel
> Feed 2^5 choices through a machine that produces only 2^3 results. Some choices must merge. Those that merge with "nothing" are the leak.
>
> | In the funnel | In the algebra |
> |---|---|
> | the choices | subsets of the numbers |
> | the results | the span |
> | choices giving 0 | the kernel |
> | how many merge together | the kernel's size |
> | dimensions lost | n − r |
>
> **Where the picture breaks:** a funnel loses information at random. This one loses it in perfectly equal groups.

![Five yes or no choices map onto a three-dimensional set of values. Two dimensions are lost.](img/09.svg)

### The idea in plain words

XOR makes numbers into a **vector space** over the two-element field. Spans, independence and bases work as in school algebra, with 1 + 1 = 0. Two facts matter most. Every basis has the same size. And a linear map loses exactly as many dimensions as its kernel has.

### The staircase: four facts

**Fact one, the field.** GF(2) has 0 and 1. Adding is XOR. Multiplying is AND. Every non-zero element (only 1) has an inverse, so we can divide, and elimination works.

**Fact two, a space.** `n`-bit numbers with XOR form a vector space: add any two, and you stay inside; 0 is the zero vector. The only scalars are 0 and 1, so "linear combination" means "XOR of a subset".

**Fact three, one size.** Two bases of the same space have the same number of elements.

**Fact four, the count.** A basis of size `r` gives 2^r distinct vectors.

> [!pause] Predict
> In the span of 3, 5 and 6, how many vectors are there?
>
> <details class="answer">
> <summary>Look for a relation</summary>
>
> Four. 3 XOR 5 = 6, so the rank is 2.
>
> </details>

### Trace example: elimination on three equations

The unknowns are x0, x1 and x2, and each row is an equation: the listed unknowns add to the right-hand value.

{{trace: ALG-03/09.trace.md}}

Row C becomes empty: `0 = 0`. So there is no contradiction, and one unknown is free. The equations have 2^1 = 2 solutions.

### Why the dimension is fixed

> [!why] Spanning sets are never smaller than independent ones
> If `n` vectors span a space, any `n + 1` vectors in it are linearly dependent.

**What is being proved.** Every independent family is at most as large as every spanning family. So two bases, being both, have equal size.

**Step 1.** Let `s1 … sm` span the space and `t1 … tk` be independent. Since `t1` is a XOR of the `s`, and `t1` is not 0, some `s` appears in it. Replace that `s` by `t1`. The new family still spans, because the removed `s` equals `t1` XOR the other used vectors.

**Step 2.** Now `t2` is a XOR of `t1` and the remaining `s`. It cannot use only `t1`, or `t2` would equal `t1` or 0, against independence. So some `s` is used and can be swapped out.

**Step 3.** Repeat. Each `t` consumes a different `s`. So `k ≤ m`.

**Check.** 3, 5 span the four vectors 0, 3, 5, 6. No three independent vectors fit inside, and indeed 3, 5, 6 are dependent.

This is why the rank in [[ALG-03.01]] is the same for every insertion order, even though the stored numbers differ. In the demo, one order keeps 2, 9, 22 and another 2, 11, 20. Both have size 3.

### Rank, kernel and counting

The map "subset of the n numbers → their XOR" is **linear**: the XOR of two subsets' images is the image of their symmetric difference. Its **image** is the span, of dimension `r`. Its **kernel** is the set of subsets that XOR to 0, of dimension `n − r`. Rank–nullity says

$$n = r + (n - r).$$

In words: the input dimensions are split between what survives and what is lost. Each value in the image is hit by exactly as many subsets as hit 0. That gives the 2^(n−r) of [[ALG-03.03]].

> [!pause] One quick question
> A system of 40 equations in 30 unknowns has rank 25 and is consistent. How many solutions?
>
> <details class="answer">
> <summary>Free unknowns</summary>
>
> 2^5 = 32. Free unknowns are 30 − 25, not 30 − 40.
>
> </details>

### Solving a system

To solve `Ax = b` over GF(2), pick a column, find a row with a 1 there, and XOR that row into every other row having a 1 in that column. A column with no pivot is **free**. After the last column, a row reading `0 = 1` means no solution. Otherwise there are 2^free solutions.

{{code: ALG-03/gauss.hpp region=solve}}

A row with all its coefficients packed in one word makes each row operation a single XOR. For more than 63 unknowns, use `std::bitset`. The cost is O(rows × columns × words per row).

### Joining and intersecting spaces

Merging two bases is inserting one into the other. The dimensions satisfy

$$\dim(A + B) + \dim(A \cap B) = \dim A + \dim B.$$

So the dimension of the shared values follows from three ranks.

{{code: ALG-03/merge.hpp region=merge}}

Be careful: the basis of the intersection is **not** the common kept numbers. For `{1, 2}` and `{3, 4}`, the shared values are 0 and 3, but the two bases have no kept number in common.

### Why the transforms are invertible

The zeta transform is a linear map on tables. On one bit it has matrix `[[1, 0], [1, 1]]`, which has an inverse `[[1, 0], [−1, 1]]`. On `n` bits it is that small matrix repeated once per bit (a **Kronecker product**), and the inverse is the small inverse repeated the same way. The Walsh matrix `[[1, 1], [1, −1]]` squares to 2 times the identity, which explains the division by 2^n.

This is also why XOR, OR and AND convolution work at all: each transform turns the pairing rule into pointwise multiplication, because the map it uses is a ring isomorphism between the two structures. [[ALG-03.08]] verified that claim for each case.

### Example problem E1: lights out

> A row of `n ≤ 60` lamps. Pressing switch `i` flips lamps `i − 1`, `i` and `i + 1`. Given the lit lamps, can all be switched off, and in how many ways?

Lamp `j` gives the equation "sum of switches next to `j` equals its current state". Build `n` rows with up to three coefficients and solve. There are 2^free solutions, or none. For a row of lamps, `free` is 0 or 1.

### Example problem E2: which vectors lie in both spans

Given two sets of up to 10^5 numbers, count values buildable from **both**. Build two bases, merge them, and apply the dimension formula. The count is 2 to the power of the shared dimension. No enumeration is needed.

### Worked example: parity checks

A vector space also explains error correction. Take all words of 3 bits with an even number of ones: 000, 011, 101, 110. The sum of two of them again has an even number of ones, so they form a space of dimension 2. If one bit is flipped on the way, the result is outside the space, and the receiver notices. Which bit it was remains unknown. For that, more check equations are needed, and each of them is a row of a system like the one above.

### Where the picture breaks

GF(2) is special. Over it, 1 + 1 = 0, so "add twice" undoes. Over the integers modulo 3, pressing twice does not undo, so the count of solutions is 3^free and the XOR basis no longer applies. Real numbers have the same theory, but floating-point error turns "is this row zero" into a guess. That is the subject of the linear algebra article (ALG-06). Over a modulus that is not prime, such as 6, division can fail and dimension stops being well defined.

### Mistakes and misconceptions

> [!watch] Using real-number independence
> As real vectors 011, 101 and 110 are independent. Over GF(2) they XOR to 0, so the rank is 2.

> [!watch] Counting solutions as 2^(unknowns − equations)
> Repeated equations break it. `x0 + x1 = 1` written twice has 2 solutions, not 2^0 = 1.

> [!watch] Skipping the test for a contradiction
> `x0 + x1 = 0` and `x0 + x1 = 1` together give the row `0 = 1`. The rank is 1 and one unknown is free, so you would report 2 solutions. There are none. Look at every row without a pivot: its right side must be 0.

> [!watch] Reading off a solution too early
> The rows are `x + y = 1` and `y = 1`. From the first you read `x = 1`, because `y` was not removed there. The truth is `x = 0`. Either clear the pivot column in **all** rows, or insert from the last row upwards.

> [!watch] Taking common basis vectors for the intersection
> `{1, 2}` and `{3, 1}` span the same space, but share only the vector 1. Counting common vectors gives the dimension 1 instead of 2. Use `dim A + dim B - dim(A + B)`.

> [!watch] Using XOR for other moduli
> Modulo 3, `1 + 1 = 2`, but `1 ^ 1 = 0`. A task "in steps of three presses the lamp is back" cannot be solved with XOR. Use elimination with numbers modulo 3 and inverses. Modulo 6 not even that works, since 2 has no inverse.

> [!watch] Order affects the stored numbers, not the rank
> Do not compare two bases entry by entry. Compare their spans, or reduce both to the cleaned form of [[ALG-03.04]].

### Check yourself

**1. Compute.** Rank of `1, 2, 3`.

<details class="answer">
<summary>One relation</summary>

2. The number 3 is `1 ^ 2`, so it adds nothing.

</details>

**2. Compute.** Solutions of `x0 + x1 = 0`, `x1 + x2 = 0` over GF(2).

<details class="answer">
<summary>One free unknown</summary>

Two: all zeros and all ones.

</details>

**3. True or false.** A linear map from 8 dimensions to 5 can have a kernel of dimension 2.

<details class="answer">
<summary>Rank and nullity</summary>

False. The kernel has dimension at least 3.

</details>

**4. Predict.** `dim A = 3`, `dim B = 4`, `dim(A + B) = 6`. The intersection?

<details class="answer">
<summary>Dimension formula</summary>

1, so it has 2 elements.

</details>

**5. Find the bug.** The solver reports free variables `m − k` for `k` equations.

<details class="answer">
<summary>Use the rank</summary>

It must be `m − rank`. An equation that is the sum of others is satisfied by itself and fixes no variable. If you subtract it too, too few free variables remain.

</details>

**6. Which technique?** "Count subsets of edges where every vertex has even degree."

<details class="answer">
<summary>Cycle space</summary>

It is the kernel of the incidence map. Its size is 2^(m − n + components).

</details>

**7. Explain it back.** Why does every basis of a space have the same size?

<details class="answer">
<summary>Exchange</summary>

Each independent vector can replace a different spanning vector, so independent families are no larger than spanning ones. Apply it both ways.

</details>

### Change one thing

In the trace, change the right side of row C from 1 to 0. Predict the outcome. Row C becomes `0 = 1`, so the system has no solution.

### Book shelf for this lesson

[[book:SHP:376|Shoup chapter 13 (from p. 358 printed)]] builds this theory over any field. See [[book:SHP:389|Theorem 13.19 and 13.20 (p. 371 printed)]] for the exchange argument, and [[book:SHP:393|Theorem 13.28 (p. 375 printed)]] for rank and nullity. Shoup works over an arbitrary field, so read `F = GF(2)` for this article.
