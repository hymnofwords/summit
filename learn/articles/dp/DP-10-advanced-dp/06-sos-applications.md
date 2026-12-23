---
id: DP-10.06
title: "SOS applications"
level: L7
hard: false
prereqs: [DP-10.05]
cues: ["sum over subsets", "SOS DP applications", "count pairs with AND zero", "submask sums", "superset sums"]
---

> [!story] The wardrobe question
> Each guest at a party has a list of things he or she cannot stand: smoke, dogs, loud music. Two guests can share a table if their lists have nothing in common. For each of 100,000 guests, how many suitable table partners are there?
>
> Comparing all pairs would mean 5·10^9 comparisons. But there are only 20 things that somebody can dislike. So sort the guests by lists in place of persons: there are only `2^20` different lists, about a million. A clever pass over these lists answers everything.

### The picture: sweep one dimension after another

> [!picture] Lists as corners of a cube
> Each list is a corner of a cube with one dimension per item. "Is contained in" means: reachable by walking downwards along the edges.
>
> | At the party | In the program |
> |---|---|
> | a list of dislikes | a number `x` with one bit per item |
> | the number of guests with exactly this list | `f[mask]` at the start |
> | all lists that are contained in `mask` | the **submasks** of `mask` |
> | walking along one dimension | the pass over the bit `b` |
> | "nothing in common with `x`" | contained in the complement of `x` |

![Partners of x are submasks of ~x.](img/sos.svg)

### The idea in plain words

[[DP-04.07]] shows how to compute, for **every** mask, the sum over all its submasks: bit by bit, in `n·2^n` steps. This section is about using it. The art is to translate a question into "sum over submasks" or "sum over supermasks".

### A tiny example by hand

Values 1, 2, 3 with two bits:

{{trace: DP-10/sos.trace.md}}

For the guest with the list 1 (01), the complement is 10. Contained in it are 00 and 10, together 1 guest: number 2. For the guest 3, the complement is 00: nobody.

> [!pause] Predict first
> How many partners has a guest with an empty list?
>
> <details class="answer">
> <summary>Answer</summary>
>
> All others, and by the formula also himself: the complement is 11, with the sum 3 in the example plus the guest with 00.
>
> </details>

### The precise version

`F[mask] = Σ over sub ⊆ mask of f[sub]`. For each bit `b` and each mask with this bit: `f[mask] += f[mask without b]`.

`x & y = 0` holds exactly when `y ⊆ ~x`. So the number of partners of `x` is `F[~x]`.

{{code: DP-10/sos.teach.cpp region=solve}}

### Why it works

**After the pass over the bits `0 … b`,** `f[mask]` contains the sum over all submasks that differ from `mask` only in these bits. For the next bit: if it is 0 in `mask`, nothing changes. If it is 1, the submasks split into those that keep it and those that lose it. The second group has been summed up in `f[mask without b]`.

**Each submask is counted once,** since there is exactly one way: remove the superfluous bits in the fixed order.

**In one breath.** One dimension after another, each sum is made of two halves.

**Check on the tiny example.** `F[3] = 0 + 1 + 1 + 1 = 3` ✓.

### What it costs

`O(B·2^B)` for `B` bits: 20 million additions for `B = 20`. In comparison, a loop over all submasks of all masks costs `3^20 ≈ 3.5·10^9`.

### Example problem E1: partners

> **Problem.** For each number of a list: how many elements have no bit in common with it?
>
> Limits in the local tests: values below `2^20`, `n ≤ 12`.
>
> Example: a single zero counts itself.

**From first reading to a plan.** Two sizes decide: `n` is large (10^5 to 10^6), and the **values** are small (up to about 2^20 to 2^22).

**Testing.** All pairs.

{{code: DP-10/sos.contest.cpp region=snippet}}

### A phrase book

Let `F` be the sum over submasks and `G` the sum over supermasks (`G[mask] = Σ over sup ⊇ mask`). For `G`, the pass is reversed: `if (!(mask >> b & 1)) g[mask] += g[mask | 1 << b]`.

| Question | Translation |
|---|---|
| `x & y = 0` | `y ⊆ ~x`: `F[~x]` |
| `x | y` = everything | `y ⊇ ~x`: `G[~x]` |
| `x | y = x` | `y ⊆ x`: `F[x]` |
| `x & y = x` | `y ⊇ x`: `G[x]` |
| at least one bit in common | `n − F[~x]` |

**By hand:** the values 1, 2, 5, 6 with three bits. `F` is for the masks 0 to 7: 0, 1, 1, 2, 0, 2, 2, 4. Partners of 1: the complement is 6, `F[6] = 2` (2 and 6). Of 2: `F[5] = 2` (1 and 5). Of 5: `F[2] = 1`. Of 6: `F[1] = 1`. The sum 6 is twice the number of pairs: 3.

### Not only counting

**Which partner?** In place of the sum, store **some** index: `any[mask]` = any element contained in `mask`. The pass takes one of both if it exists.

**The best partner.** Store the maximum. For "two elements without a common bit with the largest total": `best[mask]` = the largest weight among the submasks.

**The two best.** If an element must not be paired with itself or the same one twice: store the best two different indices.

**The largest `x & y` of a pair.** Go through the masks: is there any mask with `G[mask] ≥ 2`? The largest such mask is the answer: it is contained in both numbers. For 1, 2, 5, 6 the numbers of supermasks are 4, 2, 2, 0, 2, 1, 1, 0. The largest mask with at least 2 is 4 = `5 & 6` ✓.

**The largest `x | y`.** For each `x`, build the partner from the top: for each bit from high to low, if `x` does not have it, test whether some element contains the part so far plus this bit (a table with "exists a superset"). Take it if so.

> [!pause] Quick check
> How do you find the largest `x | y` in the example?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `5 | 6 = 7`, `1 | 6 = 7`, `2 | 5 = 7`. For `x = 1`: the bit 4 is missing, and there is an element with it (5 or 6): wanted 4. The bit 2: is there an element with 4 + 2? Yes, 6. So 7.
>
> </details>

### Back again: exact numbers

From `F` one gets `f` back by running the same loop with **minus**. This is the Möbius transform, or inclusion and exclusion for all masks at once. A frequent plan:

1. "Contained in `mask`" is easy to count.
2. Calculate it for all masks.
3. Run the loop with minus: now you have "exactly `mask`".

**Example: how many subsets of the numbers have the AND 0?** For each mask, `G[mask]` numbers contain it. So `2^(G[mask]) − 1` non-empty subsets have an AND that contains `mask`. For "exactly 0": `Σ (−1)^(number of bits)·(2^(G[mask]) − 1)`. For 1, 2, 5, 6: `15 − 3 − 3 + 0 − 3 + 1 + 1 − 0 = 8` ✓ (checked by listing all 15 subsets).

**OR convolution.** `h[m] = Σ over x | y = m of a[x]·b[y]`. The submask sums of `h` are the products of the submask sums: `H = A·B` place by place. So: two transforms, multiply, transform back. For AND it is the same with supermasks ([[ALG-03.08]]).

A small example with two bits: `a = 1, 2, 0, 1` and `b = 0, 1, 1, 0` for the masks 0 to 3. The transforms: `A = 1, 3, 1, 4` and `B = 0, 1, 1, 2`. The products: `H = 0, 3, 1, 8`. Back with minus, first bit 0: 0, 3, 1, 7; then bit 1: 0, 3, 1, 4. Direct check for the mask 1: `0|1`, `1|1` give `1·1 + 2·1 = 3` ✓. For the mask 3: `1|2` gives 2, `3|1` and `3|2` give 1 each: 4 ✓.

**Disjoint unions.** If `x | y = m` and also `x & y = 0` is required, group by the number of bits: `|x| + |y| = |m|` holds exactly for disjoint pairs. That costs `O(B²·2^B)` (subset convolution).

### Recognising the method in a statement

- The values are "below `2^20`" or "at most 10^6", and `n` is large.
- Words appear such as "has no common letter with", "covers together", "contains at least".
- Letters or features are given as sets: at most 20 to 22 different ones.
- Somebody wants an answer **for each** set, not for one.

If the values go up to 10^9 but only 20 of them are given, the roles are reversed: then the **elements** are the bits, and a mask is a subset of the elements. That is the DP of [[DP-04]].

### Dividing in place of bits

The same pass works for divisors. The primes are the dimensions: for each prime `p` and each multiple `m = p·k` in rising order: `f[m] += f[k]`. After that, `f[m]` is the sum over all **divisors** of `m`. With multiples in place of divisors, one counts pairs with a given gcd ([[NT-06.02]]). It costs `O(n log log n)`.

### Where the picture breaks

> [!picture] Where the party differs
> A cube with 20 dimensions cannot be drawn. The passes do not care.
>
> | The picture suggests | What is true |
> |---|---|
> | the number of guests decides the time | hardly: it is the number of **bits** |
> | one walks downwards for each guest | all masks are done at once; single walks would cost `3^B` |
> | a partner is somebody else | the formula also counts the guest itself, if the list is empty |
> | two passes in any order are the same | the loop over the bits must be the **outer** one |

### Mistakes and misconceptions

> [!watch] Loops exchanged
> With the masks outside and the bits inside, submasks are counted several times. For two bits with `f = 1, 0, 0, 0`: `F[3]` becomes 2 in place of 1.

> [!watch] A complement with too many bits
> For `x = 1` with two bits, the complement should be `10`, the number 2. But `~1` is -2 in C++: all higher bits are set as well. As an index it leaves the array. Cut it: `((1 << B) − 1) ^ x`.

> [!watch] Counting pairs twice
> The guests have the lists 00, 00 and 01. The sums over all guests give `3 + 3 + 2 = 8`. Each pair is counted from both sides, and each empty list also matches itself. Subtract the 2 empty lists and halve: `(8 − 2)/2 = 3` pairs. Check it by hand: all three pairs are fine.

> [!watch] Too many bits
> With 30 bits, `2^30` entries do not fit. If there are few numbers, use another method, for example split into two halves of 15 bits.

> [!watch] Sums that are too large
> `F` may have up to `n`, fine. In convolutions the numbers become `n²` or larger: 64 bits or a modulus.

> [!watch] Mixing up "contained in" and "contains"
> Test with one single value: `x = 1`, two bits. `F` must be 1 for the masks 1 and 3, `G` for 0 and 1.

> [!watch] Adding on the way back
> To undo the sums you must take away the half that was added. With plus, the values 1, 2 become 1, 3 and then 1, 4 instead of 1, 2 again. Same loops, but minus. Test: forwards and backwards must give the original array.

### Check yourself

**1. Compute by hand.** `f = 1, 2, 3, 4` for the masks 00, 01, 10, 11. `F`?

<details class="answer">
<summary>Answer</summary>

After bit 0: 1, 3, 3, 7. After bit 1: 1, 3, 4, 10.

</details>

**2. Compute by hand.** And `G` for the same `f`?

<details class="answer">
<summary>Answer</summary>

`G[3] = 4`, `G[2] = 7`, `G[1] = 6`, `G[0] = 10`.

</details>

**3. Predict.** How many additions for 20 bits?

<details class="answer">
<summary>Answer</summary>

`20 · 2^19`, about 10 million: for each bit, half of all masks get an addition.

</details>

**4. True or false.** For the maximum in place of the sum, there is also a way back.

<details class="answer">
<summary>Answer</summary>

False. From the larger of two values, nobody can tell what the smaller one was.

</details>

**5. Find the bug.** For "OR is everything", a program uses `F[~x]`.

<details class="answer">
<summary>Answer</summary>

The partner must **contain** all missing bits, and may have more. That is the sum over supermasks, `G[~x]`, with the complement cut to `B` bits.

</details>

**6. What changes if.** the elements have weights and the **sum** of the partners' weights is wanted?

<details class="answer">
<summary>Answer</summary>

`f[x] += weight` in place of `++f[x]`. Everything else stays.

</details>

**7. Explain it back.** Why may one treat the bits one after another?

<details class="answer">
<summary>Answer</summary>

Each submask arises by deciding for every bit separately whether it is removed. These decisions are independent.

</details>

### Change one thing

For each guest you want the number of guests with **exactly one** common dislike. Predict a method.

For each bit `b` of `x`: partners that contain `b` and otherwise only bits outside `x`. That is "contained in `~x | b`" minus "contained in `~x`". The sum over the bits of `x`: up to 20 look-ups per guest.

### Quick recap

- Translate the condition into "contained in" or "contains".
- One pass per bit, the bit loop outside: `O(B·2^B)`.
- Sum, maximum, two best or any index.
- With minus it goes back: "exactly" from "at most".
- Products of transforms: OR and AND convolution.
