---
id: CMB-07.04
title: "Counting with DP and NTT, and expected values by counting"
level: L8
hard: false
prereqs: [CMB-07.03]
cues: ["expected value by counting", "linearity of expectation", "counting DP with NTT", "harmonic numbers", "indicator variables"]
---

> [!story] The shuffled lockers
> A caretaker puts `n` keys at random into `n` lockers, one in each, and slams all doors. Then one locker is broken open. The key inside opens another, its key the next one, until the chain closes. How many lockers must be broken open on average?
>
> For three lockers one can list all 6 distributions. For 100 there are more than 10^157. But the average does not need a list. An average is a sum, and sums can be taken in a better order: not over distributions, but over small events.

### The picture: ask the lockers one by one

> [!picture] When does a chain close?
> Do not look at the whole distribution. Follow the keys, and ask at each step whether this one closes a loop.
>
> | In the corridor | In the mathematics |
> |---|---|
> | a distribution of the keys | a permutation |
> | a chain that closes | a cycle |
> | "this key closes the loop" | an indicator, 1 or 0 |
> | keys not looked at yet | `i` |
> | chance that the key is the one that closes | `1/i` |

![The expectation is a sum of simple chances; they need not be independent](img/expected.svg)

### The idea in plain words

An expected value is `(sum over all cases) / (number of cases)`. So each expected value is a counting problem, and the total can be split into contributions. Conversely, a difficult count can be turned into "probability times number of all cases". You may use whichever side is easier.

### A tiny example by hand

{{trace: CMB-07/expected.trace.md}}

The six permutations of three have 3, 2, 2, 2, 1 and 1 cycles. The total is 11, the average `11/6 = 1 + 1/2 + 1/3`.

> [!pause] Predict first
> What is the average for `n = 4`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `11/6 + 1/4 = 25/12`, a little more than 2.
>
> </details>

Where does `1 + 1/2 + 1/3` come from? Build the permutation one item at a time. Item 3 can be placed in front of item 1 or item 2, which only makes an old cycle longer. Or it stands alone and opens a new cycle. That is one of three equally likely choices, so item 3 adds `1/3` on average. In the same way item 2 adds `1/2`, and item 1 always opens a cycle.

### The precise version

Open the lockers one after another. Suppose `i` keys have not been looked at yet. The next one is equally likely to belong to any of `i` lockers: the `i − 1` closed ones or the one at the beginning of the current chain. Exactly one of them closes the chain. So

`E = 1/n + 1/(n − 1) + … + 1 = H_n`, the harmonic number.

{{code: CMB-07/expected.teach.cpp region=solve}}

The output is a fraction modulo a prime: `a/b` becomes `a · b^(−1)`. For `n = 3` that is `11 · 6^(−1) mod (10^9 + 7) = 833333341`.

### Why it works

**In one breath.** Each step closes a chain with a known chance, and the chances may be added.

**Linearity.** For any quantities `X` and `Y`, `E[X + Y] = E[X] + E[Y]`, whether they influence each other or not. The reason is that both sides are the same sum over all cases in another order.

**A second proof by counting.** How many permutations contain a given cycle of length `k`? The other elements are arranged freely: `(n − k)!`. There are `n!/(k·(n − k)!)` possible cycles of length `k`. The product is `n!/k`. Sum over `k` and divide by `n!`: `Σ 1/k`. This shows more: the expected number of cycles of length exactly `k` is `1/k`.

**Check on the tiny example.** `11/6`. ✓

### What it costs

`O(n log p)` with a fast power for each inverse. With the inverses from a linear table, `O(n)`. For `n = 10^6` even the first version needs well under 100 million multiplications.

### Example problem E1: the lockers

> **Problem.** Print the expected number of cycles in a random permutation of `n` elements, modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 8`.
>
> Example: `1` gives 1; `2` gives 500000005, which is `3/2`.

**From first reading to a plan.** "Random" and "average" with a huge number of cases: look for indicators. Good candidates are pairs, positions, or steps of a process.

**Testing.** For small `n`, all permutations are generated, their cycles are added, and the total is multiplied by the inverse of `n!`.

{{code: CMB-07/expected.contest.cpp region=snippet}}

### How to choose the indicators

Try these in order, and stop when each chance is easy:

1. **One per element:** is this element at its place, a maximum, still alive?
2. **One per pair:** is this pair an inversion, do these two meet?
3. **One per step of a process:** does something end at this step?
4. **One per possible object:** one for every cycle, path or interval that could appear, as in the second proof.

A good choice makes the events look alike. Then you compute one chance and multiply by their number.

### Averages you can now read off

| Random permutation of `n` | Expected value | Reason |
|---|---|---|
| fixed points | 1 | each place with chance `1/n` |
| inversions | `n(n − 1)/4` | each pair with chance `1/2` |
| descents | `(n − 1)/2` | each neighbouring pair |
| new maxima from left to right | `H_n` | the `i`-th is the largest of `i` with chance `1/i` |
| swaps to sort | `n − H_n` | `n` minus cycles |
| length of the cycle through 1 | `(n + 1)/2` | every length is equally likely |

And from averages back to counts: the total number of descents over **all** permutations is `n!·(n − 1)/2`.

### Tails: the expected maximum

For a value `X` that is a whole number and not negative: `E[X] = Σ for t ≥ 1 of P(X ≥ t)`. A value of 3 is counted for `t = 1, 2, 3`.

For the largest of two dice: `P(max ≥ t) = 1 − ((t − 1)/6)²`. The sum is `6 − (0 + 1 + 4 + 9 + 16 + 25)/36 = 161/36 ≈ 4.47`. "At least one is large" becomes "not all are small", and that is a product.

> [!pause] Quick check
> Someone throws a coin until heads appears for the first time. Compute the expected number of throws with tails.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `P(X ≥ t) = (1/2)^(t−1)`. The sum is `1 + 1/2 + 1/4 + … = 2`.
>
> </details>

### Counting DP that is a convolution

Many counting DPs have the form `new[s] = Σ over i of old[s − i] · ways[i]`: combine a part of size `i` with what was there before. That is a product of polynomials.

1. **One factor after another.** With `m` groups of total size `N`, this costs `O(N²)` if each loop goes only to the real sizes.
2. **With NTT.** Multiply the factors in pairs, like a tournament: `O(N log² N)`.
3. **If all factors are equal,** use a fast power of the polynomial, or `exp` and `log`.
4. **If the DP refers to itself,** `f[n] = Σ f[k]·g[n − k]`, use divide and conquer: compute the left half, add its contribution to the right half with one product, continue on the right.

**A worked example: no equal neighbours.** How many different arrangements of the letters `AABBC` have no two equal letters side by side?

Use inclusion–exclusion on the places where equal letters touch. The `c` copies of one letter are glued into `j` blocks in `C(c − 1, j − 1)` ways, with the sign `(−1)^(c−j)`. The blocks of all letters are then arranged freely. So each letter gives a polynomial `Σ over j of (−1)^(c−j)·C(c − 1, j − 1)·y^j/j!`. Multiply all, and replace `y^m` by `m!`.

- `A` and `B`: `−y + y²/2` each. `C`: `y`.
- Product: `y·(−y + y²/2)² = y³ − y⁴ + y⁵/4`.
- `3! − 4! + 5!/4 = 6 − 24 + 30 = 12`.

There are 30 arrangements in all, and 12 of them are good. With 10^5 letters, the product of the polynomials is the only heavy step, and NTT does it.

### Probability as a tool for counting

**How many permutations have 1 and 2 in the same cycle?** Half of them. Multiplying by the swap (1 2) splits the cycle if they are together and joins it if they are not. So the two groups have the same size.

**How many subsets of a set with `n` numbers have an even sum,** if at least one number is odd? Half: adding or removing this odd number changes the parity.

Such pairings are often shorter than any formula.

### Where the picture breaks

> [!picture] Where the lockers differ
> Expected values may be added. Most other things may not.
>
> | The picture suggests | What is true |
> |---|---|
> | the average is a typical case | it can be far from it; for the number of cycles it is close, for a rare large prize it is not |
> | chances multiply | only for independent events |
> | the average of a quotient is the quotient of the averages | false; count both parts together |
> | the expected maximum is the maximum of the expected values | false; for two dice 4.47 against 3.5 |

### Mistakes and misconceptions

> [!watch] Multiplying expected values without independence
> Let `X` be one throw of a die, and `Y = X`. `E[X·Y] = 91/6 ≈ 15.17`, but `E[X]·E[Y] = 12.25`.

> [!watch] Treating the cases as equally likely when they are not
> The number of cycles is 1, 2 or 3. The average is not `(1 + 2 + 3)/3 = 2`, since the numbers occur 2, 3 and 1 times.

> [!watch] Converting a modular result back to a decimal number
> `500000005` is not "about half of the modulus"; it stands for `3/2`. Test with real numbers in a second version, or with fractions for small `n`.

> [!watch] Dividing by a multiple of the modulus
> For `n ≥ p`, the inverse of `p` does not exist. With `n ≤ 10^6` and the usual primes this does not happen.

> [!watch] Forgetting the factor for the order
> In the last example the blocks are arranged in `m!` ways, and the blocks of one letter are not told apart. That is what `1/j!` is for. Without it, the product for `AABBC` is `y³ − 2y⁴ + y⁵`, and the result is `6 − 48 + 120 = 78` in place of 12.

> [!watch] Starting the tail sum at 0
> `Σ for t ≥ 0` adds `P(X ≥ 0) = 1` and gives a result that is too large by 1.

> [!watch] Running a loop to the maximum size for each group
> With 10^5 groups and `N = 10^5`, a loop over all sizes for each group costs 10^10. Loop only to the current total size, or multiply in pairs.

### Check yourself

**1. Compute by hand.** The expected number of inversions of a random permutation of 5.

<details class="answer">
<summary>Answer</summary>

`5·4/4 = 5`.

</details>

**2. Predict.** The expected number of cycles of length 2 for `n = 10`?

<details class="answer">
<summary>Answer</summary>

`1/2`. It does not depend on `n`, as long as `n ≥ 2`.

</details>

**3. Compute by hand.** The expected number of **different** values in 3 throws of a die.

<details class="answer">
<summary>Answer</summary>

`6·(1 − (5/6)³) = 6·91/216 = 91/36 ≈ 2.53`.

</details>

**4. True or false.** In the lockers, the events "step 5 closes a chain" and "step 6 closes a chain" must be independent for the proof.

<details class="answer">
<summary>Answer</summary>

False. Linearity needs no independence. (Here they happen to be independent.)

</details>

**5. Find the bug.** "On average a permutation has `H_n` cycles, so on average a cycle has length `n/H_n`."

<details class="answer">
<summary>Answer</summary>

That is not the average length of a random cycle in a random permutation, and also not the length of the cycle through a fixed element, which is `(n + 1)/2`. State exactly what is chosen at random.

</details>

**6. What changes if.** you want the expected **square** of the number of fixed points?

<details class="answer">
<summary>Answer</summary>

Write the square as a sum over pairs of places. Equal pairs: 1 in total. Different pairs: `n(n − 1)·1/(n(n − 1)) = 1`. So 2 for `n ≥ 2`.

</details>

**7. Explain it back.** Why is `f[n] = Σ f[k]·g[n − k]` more than one NTT?

<details class="answer">
<summary>Answer</summary>

The left factor `f` is not known in advance. Divide and conquer makes sure that each part is known when it is needed.

</details>

### Change one thing

The caretaker has a hammer that breaks open one locker, and asks for the **probability** that one is enough. Predict it.

The permutation must be a single cycle. There are `(n − 1)!` of these among `n!`, so the probability is `1/n`. It is the first factor of the process: at none of the earlier steps may the chain close.

### Quick recap

- An expected value is a count divided by the number of cases.
- Add the chances of small events; independence is not needed.
- Tail sums turn maxima into products.
- A DP that combines sizes is a product of polynomials: pairs with NTT, or divide and conquer.
- "No equal neighbours": glue blocks with signs, then multiply.
