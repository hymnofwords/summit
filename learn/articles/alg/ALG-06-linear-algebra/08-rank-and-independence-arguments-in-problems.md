---
id: ALG-06.08
title: "Rank and independence arguments in problems"
level: L7
hard: false
prereqs: [ALG-06.07]
cues: ["XOR basis", "linear independence", "maximum subset XOR", "dimension argument", "how many distinct values"]
---

> [!story] The town with the odd clubs
> A town has 100 inhabitants, and they love clubs. Two rules hold: each club has an **odd** number of members, and any two clubs have an **even** number of members in common. How many clubs can there be?
>
> It smells of a wild counting problem. But the answer is short: at most 100, one per inhabitant. And the proof takes three lines, if you see the clubs as vectors and ask for their rank. This section is about this change of view.

### The picture: slots for independent things

> [!picture] A cloakroom with 60 hooks
> There are only as many hooks as there are dimensions. Whatever is really new takes a hook. Everything else can be put together from what hangs there.
>
> | In the cloakroom | In the mathematics |
> |---|---|
> | the number of hooks | the dimension of the space |
> | a coat for a free hook | an independent vector |
> | "that can be combined from the others" | a dependent vector |
> | all hooks taken | nothing more can be new |
> | hook number 5 | the leading bit 5 in the basis |

![Sixty slots are enough for sixty bits.](img/xorbasis.svg)

### The idea in plain words

In a space with `d` dimensions, there are never more than `d` independent vectors. So if you can show that your objects are independent vectors, you have an upper limit for their number. And if you can show that they span everything, you have a lower one.

### A tiny example by hand

The numbers 5, 3, 6 as vectors of bits, with XOR as addition:

{{trace: ALG-06/xorbasis.trace.md}}

6 = 5 XOR 3 brings nothing new. The rank is 2, so there are `2² = 4` different XOR values: 0, 3, 5, 6.

> [!pause] Predict first
> How many different XOR values can 100 numbers below 1024 have at most?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 1024. They have 10 bits, so the rank is at most 10.
>
> </details>

### The precise version

Three statements carry nearly all arguments:

1. **Limit.** In a space of dimension `d`, any `d + 1` vectors are dependent.
2. **Exactness.** With the rank `r`, exactly `p^r` different sums of multiples exist, and each of them arises in the same number of ways: `p^(n − r)` for `n` vectors.
3. **Exchange.** If `A` and `B` are independent and `|A| < |B|`, some vector of `B` can be added to `A` and it stays independent.

For numbers with XOR, a basis with one vector per leading bit is enough ([[ALG-03.01]]):

{{code: ALG-06/xorbasis.teach.cpp region=solve}}

### Why it works

**1.** Write the vectors as rows. There are only `d` columns, so at most `d` pivots.

**2.** The map from choices to sums is linear. Two choices give the same sum exactly when their difference gives 0. These differences form the kernel with `p^(n−r)` elements ([[ALG-06.04]]).

**3.** If no vector of `B` could be added, all of `B` would lie in the span of `A`. This has the dimension `|A|`, and `|B| > |A|` independent vectors do not fit into it.

**In one breath.** Dimension is a count that nobody can cheat.

**Check on the tiny example.** `n = 3`, `r = 2`: each value arises in `2^1 = 2` ways. 0 arises from the empty set and from {5, 3, 6} ✓.

### What it costs

With a basis, each number costs `O(bits)`. For general vectors of the length `d` over GF(2): `O(d·rank/64)` with bitsets.

### Example problem E1: XOR values

> **Problem.** How many different XOR values have the subsets of the given numbers, and what is the largest one?
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: only zeros.

**From first reading to a plan.** "Subset" and "XOR" with `n` up to 10^5: never try subsets. Go over to the basis.

**Testing.** All `2^n` subsets.

{{code: ALG-06/xorbasis.contest.cpp region=snippet}}

**By hand:** 10, 7, 13, 9. The number 10 takes the slot 3, 7 takes the slot 2. 13 XOR 10 = 7, XOR 7 = 0: nothing new. 9 XOR 10 = 3: slot 1. The rank is 3, so there are 8 values: 0, 3, 4, 7, 9, 10, 13, 14. The largest is found greedily: `10`, then `10 XOR 7 = 13`, then `13 XOR 3 = 14` ✓.

### The odd clubs

Each club becomes a vector with 100 bits: bit `i` is 1 if the inhabitant `i` is a member. For two clubs, the number of common members modulo 2 is the scalar product modulo 2. So `v_i·v_i = 1` and `v_i·v_j = 0`.

Suppose some of them add up to 0: `v_1 + v_2 + … = 0`. Take the scalar product with `v_1`. All terms vanish but `v_1·v_1 = 1`. So `1 = 0`, a contradiction. The clubs are independent, and there are at most 100. One-member clubs show that 100 is possible.

If the first rule is changed to "even number of members", the limit jumps: pair up the inhabitants and choose any set of pairs. That gives `2^50` clubs. The small word "odd" made the independence.

> [!pause] Quick check
> Which step of the proof fails for clubs with an even number of members?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `v_1·v_1` is then 0, and no contradiction arises.
>
> </details>

### Four typical patterns in contests

**1. Subsets whose product is a square.** The numbers 6, 10, 15, 14. The primes 2, 3, 5, 7 give the vectors (1,1,0,0), (1,0,1,0), (0,1,1,0), (1,0,0,1). The third is the sum of the first two, so the rank is 3. There are `2^(4−3) = 2` subsets: the empty one and {6, 10, 15} with `900 = 30²`. In general, among 26 numbers whose prime factors are all below 100, there is always a non-empty subset with a square product: there are only 25 such primes.

**2. "Remove as few as possible until no subset has the XOR 0."** What is left must be independent. So keep `rank` elements and remove `n − rank`. If the elements have weights, choose greedily by falling weight ([[GRD-03.04]]).

**3. Cycles as vectors.** For a connected graph, there are `m − n + 1` independent cycles: each edge outside a spanning tree closes one. Every other cycle is a sum of them. So the XOR value of **any** closed walk lies in the span of the values of these cycles.

An example: the edges 1–2 with 5, 2–3 with 6, 1–3 with 9, 3–4 with 4, 2–4 with 1. The largest XOR of a walk from 1 to 4? One path is 1–3–4 with `9 XOR 4 = 13`. The independent cycles: 1–2–3 with `5 XOR 6 XOR 9 = 10`, and 2–3–4 with `6 XOR 4 XOR 1 = 3`. The basis is 10 and 3. Now try to improve 13: `13 XOR 10 = 7` is smaller, `13 XOR 3 = 14` is larger. So the answer is 14.

**4. Many equations, few unknowns.** Of 10^5 conditions over 60 unknowns, at most 60 matter. Insert them one by one and keep only those that are new. So a prefix changes its rank at most 60 times. That is the key to questions about ranges: for each right end, store the basis whose vectors lie as far to the right as possible ([[ALG-03]]).

### Limits by polynomials

There are also cases in which the vectors are functions. Example: how many points in the plane can have only **two** different distances from each other? For each point, write the polynomial that is 0 at all other points: `(d(x, a)² − r²)·(d(x, a)² − s²)`. These polynomials are independent, since each one is nonzero only at its own point. They all lie in a space with a small dimension. This limits the number of points without a single figure. Such proofs rarely come up in contests as a program, but they explain why some limits in statements are so small.

**A lower limit for a cover.** The complete graph with `n` vertices is to be split into complete **bipartite** graphs without a common edge. How many are needed at least? `n − 1`. The proof uses the rank of the matrix with ones outside the diagonal (Graham and Pollak). With stars, `n − 1` is reached.

### Where the picture breaks

> [!picture] Where the cloakroom differs
> The hooks do not say which vectors are important.
>
> | The picture suggests | What is true |
> |---|---|
> | a coat keeps its hook | with a different order, other vectors hang there; only the number is fixed |
> | half-new vectors exist | a vector is dependent or it is not |
> | any rule makes vectors | one needs an addition: XOR, exponents modulo 2, edge sets. "OR" does not work |
> | real numbers and XOR give the same rank | (1,1,0), (0,1,1), (1,0,1) have the rank 3 and 2 |

### Mistakes and misconceptions

> [!watch] Confusing "different values" with "subsets"
> There are `2^rank` values but `2^n` subsets. For non-empty subsets, 0 counts only if the numbers are dependent.

> [!watch] Taking the maximum of the basis vectors
> The largest XOR value is a combination: 14 in the example, while the largest vector is 10.

> [!watch] Going from the lowest bit up
> Take the basis 1 and 3. Starting with 1, you have 1. Then `1 XOR 3 = 2` is larger, so you take it and end at 2. But 3 is possible. The high bit decides, so begin with the vector that has it: 3, and `3 XOR 1 = 2` is worse.

> [!watch] Using the wrong modulus for the argument
> For the clubs, only modulo 2 gives the contradiction so quickly. Choose the modulus that turns the rules into 0 and 1.

> [!watch] Treating exponents without reducing them
> `4 = 2²` has the vector 0 for the question about squares. It is already a square itself.

> [!watch] Counting the empty subset
> For 5 and 3 the values are 0, 3, 5 and 6. The 0 comes only from taking nothing. If at least one element must be chosen, there are three. But for 5, 3, 6 the 0 can also be formed with all three. Subtract it only if the vectors are independent.

> [!watch] Computing `1 << rank` in 32 bits
> From rank 31 on, the result does not fit, and the program prints a negative number or 0. Up to rank 61 or 62, `1LL << rank` is enough. For more, the statement will want the answer modulo a number, so multiply step by step.

### Check yourself

**1. Compute by hand.** The rank of 1, 2, 3, 4, 5, 6, 7?

<details class="answer">
<summary>Answer</summary>

3. The numbers 1, 2 and 4 already produce all the others.

</details>

**2. Compute by hand.** In how many ways can the value 5 be obtained from 1, 2, 3, 4 with XOR?

<details class="answer">
<summary>Answer</summary>

The rank is 3, so `2^(4−3) = 2` ways: {1, 4} and {2, 3, 4}.

</details>

**3. Predict.** 31 different numbers below 2^30: must there be a non-empty subset with the XOR 0?

<details class="answer">
<summary>Answer</summary>

Yes. Thirty bits give 30 dimensions, and 31 vectors there are always dependent.

</details>

**4. True or false.** If any two vectors are independent, all of them are.

<details class="answer">
<summary>Answer</summary>

False. Of 1, 2 and 3 any two are independent, but `1 XOR 2 = 3`.

</details>

**5. Find the bug.** `r = r ^ at[bit]` in `best()` without `max`.

<details class="answer">
<summary>Answer</summary>

That is the XOR of all basis vectors, not the largest value. For 10, 7, 3 it is 14 by chance; for 2 and 3 with the basis 2, 1 it is 3. A counterexample: the basis 3, 1 gives 2 in place of 3.

</details>

**6. What changes if.** sums modulo 3 are taken in place of XOR?

<details class="answer">
<summary>Answer</summary>

The vectors get entries 0, 1, 2. Then there are `3^rank` values, and the factors of the vectors may be 0, 1 or 2.

</details>

**7. Explain it back.** Why can there not be 101 clubs?

<details class="answer">
<summary>Answer</summary>

Their vectors would be independent, but in a space with 100 dimensions there are at most 100 independent vectors.

</details>

### Change one thing

Each club has an even number of members, and any two have an **odd** number in common. Predict the limit for 100 inhabitants.

Add an extra person who joins every club. Now the sizes are odd and the common numbers even, with 101 inhabitants. So at most 101 clubs. A closer look brings the limit down by a little, but the method has turned a new problem into the old one.

### Quick recap

- Show independence: then the dimension limits the number.
- `2^rank` XOR values, each in `2^(n−rank)` ways.
- Squares, cycles and clubs all become vectors modulo 2.
- Greedy with weights works, since independence is a matroid.
- Of many equations with `d` unknowns, at most `d` matter.
