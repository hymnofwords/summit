---
id: NT-05.07
title: "Permutation cycles and the lcm of cycle lengths"
level: L5
hard: false
prereqs: [NT-05.06]
cues: ["order of a permutation", "how many shuffles to restore", "cycle decomposition", "lcm of cycle lengths", "apply permutation k times", "answer modulo of an lcm", "machine that repeats"]
---

> [!story] The perfect shuffle
> A card dealer performs exactly the same shuffle again and again. After how many shuffles are the cards back in their starting order? With 52 cards, performing them one by one might take thousands of rounds, and with a million cards far more than the age of the universe.
>
> But each card follows its own loop, and the whole deck returns when every loop closes at once.

A **permutation** is a rearrangement. Following one position to where it moves, then on again, you must return to the start: a **cycle**. The permutation splits into disjoint cycles.

### The picture: runners on separate tracks

> [!picture] Runners lapping their own circuits
> Each cycle is a circular track with one runner per position. A shuffle moves every runner one step. The deck is restored when every runner is home at once.
>
> | On the tracks | In the permutation |
> |---|---|
> | a track | a cycle |
> | its length | cycle length |
> | one shuffle | one step for everyone |
> | a runner home | `t` is a multiple of the length |
> | all home | `t` is a multiple of all lengths |

![A cycle of length three and a cycle of length two.](img/cycles.svg)

### The idea in plain words

**Split into cycles.** Visit each unvisited position and follow `p` until you return.

**Take the least common multiple** of the lengths. That is the smallest `t` with `p^t` equal to the identity.

The lcm can be enormous. When asked modulo a prime, compute it **exactly by prime powers**: for each prime keep the highest exponent seen.

### A tiny example by hand

The permutation `2 3 1 5 4`: position 1 goes to 2, 2 to 3, 3 to 1, 4 to 5 and 5 to 4.

> [!pause] Before the table: predict
> After how many shuffles is each card home?

{{trace: NT-05/cycles.trace.md}}

After 2 shuffles the two-cycle is home but the three-cycle is not; after 3, the reverse. At 6 both are home.

### The precise version

1. Mark all positions unvisited.
2. From each unvisited position, follow `p` and count the length `L`.
3. Factorise `L` and, for each prime, keep the maximum exponent.
4. Multiply the prime powers modulo `M`.

{{code: NT-05/cycles.teach.cpp region=solve}}

Rules to remember:

1. **Never compute the lcm then reduce:** reducing each step of an lcm is wrong.
2. **Keep maximum exponents,** then multiply under the modulus.
3. **Factorise each length** by trial division; lengths add to `n`, so the total is small.
4. **Visited flags** make the decomposition linear.

### Why it works

**In one breath.** Position `i` returns exactly at multiples of its cycle length, so all positions return at common multiples.

**Proof.** In a cycle of length `L` containing `i`, `p^t(i) = i` iff `L` divides `t`. So `p^t` is the identity iff every cycle length divides `t`, and the smallest such positive `t` is the lcm. For the modular result: the lcm is the product, over primes `q`, of `q` to the highest exponent of `q` among the lengths. That product can be taken modulo `M` step by step, because it is a product of integers.

**Why reducing inside the lcm is wrong.** `lcm(a, b) = a b / gcd(a, b)`. Modulo `M` the gcd of a residue is meaningless, since the residue of a number shares no structure with its factors.

**Check on the tiny example.** `lcm(3, 2) = 6`. ✓

### What it costs

Cycle finding is `O(n)`. Factorising all lengths costs at most `O(sum of sqrt(L))`, below `O(n)` in the worst case. So the total is linear.

The number of distinct lengths is at most about `sqrt(2n)`, since distinct positive integers summing to `n` are few. For `n = 10^6`, at most about 1,400.

### Example problem E1: the dealer

> **Problem.** Given a permutation, print the number of applications needed to restore order, modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: `2 3 1 5 4` gives `6`.

**Plan.** Cycles, prime maxima, product.

**Testing.** The program was compared with repeated application up to 14 elements.

**Contest version.**

{{code: NT-05/cycles.contest.cpp region=snippet}}

### Applying a permutation many times

To find where each position goes after `k` shuffles, do not repeat `k` times. Within a cycle written in order `c_0, c_1, ..., c_{L-1}`, position `c_i` moves to `c_{(i+k) mod L}`. This is `O(n)` for any `k`, even `k = 10^18`.

For `2 3 1 5 4` and `k = 100`: the three-cycle moves by `100 mod 3 = 1`, the two-cycle by `0`. So the result is `2 3 1 4 5`.

### Worked example: roots of a permutation

Is there a `q` with `q^2 = p`? Squaring a permutation splits each cycle of even length into two of half the length, and keeps odd cycles whole. So `p` has a square root exactly when every even cycle length appears an even number of times. `2 3 1 5 4` has one cycle of length 2, so it has no square root.

### Worked example: the longest order

Which permutation of `n` elements takes longest to return? You want lengths that add to at most `n` with the largest lcm. For `n = 10`, the lengths `2, 3, 5` give `30`. Using prime powers only, such as `4, 3, 2`, adds up without gain: the lcm of `4, 3` is `12`. The maximum lcm is Landau's function, found by a knapsack over prime powers.

### Sorting with swaps

A cycle of length `L` needs `L - 1` swaps to sort, so sorting by swaps takes `n - (number of cycles)` swaps. For the example, `5 - 2 = 3`. The parity of this number is the parity of the permutation.

### Worked example: a permutation's square root

Which shuffle, done **twice**, gives a wanted permutation? First look at what doubling does to a cycle.

- A cycle of **odd** length stays one cycle. `(1 2 3)` twice is `1 to 3, 3 to 2, 2 to 1`, so `(1 3 2)`.
- A cycle of **even** length falls into two halves. `(1 2 3 4)` twice is `(1 3)(2 4)`.

So in the result, cycles of an even length can only appear in **pairs**. A square root exists exactly when for every even length the number of cycles of that length is even.

Take the permutation `(1 2 3)(4 5)(6 7)`. There are two cycles of length 2, so it works.

- **Odd cycle:** the root goes `(L + 1) / 2` places on. For length 3 that is 2 places: `(1 3 2)`. Twice gives `1 to 3 to 2`. ✓
- **Two even cycles:** lay them into one another like a zip: `(4 6 5 7)`. Twice gives `4 to 6 to 5`, and `6 to 5 to 7`. ✓

The permutation of the tiny example, `2 3 1 5 4`, has a single 2-cycle. So it has no square root. For cube roots the same holds with 3: lengths divisible by 3 must come in groups of three.

### Worked example: applying it a billion times

For the tiny example and `k = 1,000,000,000`: in the 3-cycle count `k mod 3 = 1`, in the 2-cycle `k mod 2 = 0`. So positions 1, 2, 3 move one place on, and 4 and 5 stay. One reduction per cycle and one jump per element, `O(n)` altogether.

A second way is to square the permutation again and again, as with powers of a number: `O(n log k)`. It is slower, but it also works for functions that are no permutation, where several positions lead to the same goal ([[GR-07]]).

### How large can the lcm get?

With `n` positions you may choose the cycle lengths. For which split of `n` does it take longest to return?

| `n` | best lengths | shuffles |
|:---:|:---|:---:|
| 5 | 2, 3 | 6 |
| 7 | 3, 4 | 12 |
| 8 | 3, 5 | 15 |
| 10 | 2, 3, 5 | 30 |
| 12 | 3, 4, 5 | 60 |

Only prime powers are worth choosing. A cycle of length 6 could be replaced by one of 2 and one of 3, which need only 5 positions for the same lcm. That gives a knapsack: go through the primes, and for each take one of its powers or none, so that the product is as large as possible and the sum at most `n`.

For `n = 52`, a full deck of cards, the maximum is 180,180, from the lengths 4, 5, 7, 9, 11, 13 with three cards left over. A deck shuffled at random by the same rule each time usually returns much sooner. But "try until it returns" can take that long for 52 cards, and for a million positions it is hopeless.

### Where the picture breaks

> [!picture] Where tracks stop being separate
> Cycles come from a one-to-one map.
>
> | The picture says | What to remember |
> |---|---|
> | each runner has one track | a map that merges positions has tails, see [[TR-03.06]] |
> | laps repeat forever | for a non-bijection, the start may never return |
> | times add | composing different shuffles is not the same as repeating one |
> | the lcm fits | it can exceed `10^200`; use prime powers |

### Mistakes and misconceptions

> [!watch] Taking the product of the lengths
> Two swaps, `2 1 4 3`, have cycle lengths 2 and 2. After 2 shuffles all cards are home, not after 4. You need the smallest number that **every** length divides: the lcm.

> [!watch] Using the sum or the maximum
> For lengths 2 and 3, the sum 5 brings neither cycle home, and the maximum 3 leaves the swap open. At 6 both fit. Try your rule on `2 3 1 5 4` before you code it.

> [!watch] Reducing inside the lcm
> Lengths 3, 5, 3 modulo 7: the lcm is 15, so the answer is 1. With reduction in between you get `15 mod 7 = 1`, and then the lcm of 1 and 3 is 3. A gcd needs the true number. Keep prime exponents, and multiply at the end.

> [!watch] A 64-bit lcm
> Cycles with the first 16 primes as lengths need only 381 cards, and their lcm is about 3·10^19, more than 64 bits hold. So already `n = 400` can overflow. If the statement gives a modulus, expect it.

> [!watch] Forgetting fixed points
> A card that stays in place is a cycle of length 1. It does not change the lcm. But a loop that looks for "a next position different from this one" may never leave it. Mark it visited and go on.

> [!watch] Following positions from 1 in an array from 0
> For the input `2 3 1`, `p[0] = 2` read as an index leads to the third entry, and `p[2] = 1` to the second. You walk through a different permutation, or outside the array. Subtract 1 while reading.

> [!watch] Mixing up shuffles and swaps
> "How many shuffles until all is home?" is the lcm of the lengths. "How many swaps of two cards sort the deck?" is `n` minus the number of cycles. For `2 3 1` the answers are 3 and 2. The same cycles, two different questions.

### Check yourself

**1. Predict.** Order of `2 1 4 3`?

<details class="answer">
<summary>Two swaps</summary>

`2`. There are two cycles of length 2, and both are home after two shuffles.

</details>

**2. True or false.** The order divides `n!`.

<details class="answer">
<summary>Group theory</summary>

True. Each cycle length is at most `n`, so it divides `n!`. Then their lcm divides it too.

</details>

**3. Find the bug.** `l = l * len / gcd(l, len) % M;`

<details class="answer">
<summary>Residues</summary>

After the first `% M`, `l` is no longer the real lcm, so its gcd with the next length means nothing. Collect prime exponents instead.

</details>

**4. What changes if...** the question is "after how many shuffles is card 1 home"?

<details class="answer">
<summary>One cycle</summary>

Only the cycle of card 1 matters: the answer is its length. The other cards may still be anywhere.

</details>

**5. Compute by hand.** Order for lengths `4, 6`.

<details class="answer">
<summary>Prime maxima</summary>

`2^2 * 3 = 12`.

</details>

**6. Explain it back.** Why keep the maximum exponent, not the sum?

<details class="answer">
<summary>Divisibility</summary>

The lcm must be divisible by each length. A multiple of `2³` is also one of 2 and 4. If you add the exponents, you get the product, which is too large: for 4 and 6 it is 24 instead of 12.

</details>

### Worked example: order of a larger shuffle

Take `p = 2 3 4 1 6 7 5 9 8`. Cycles: `1-2-3-4` of length 4, `5-6-7` of length 3, `8-9` of length 2. Prime maxima: `2^2` from the 4 (the 2-cycle adds nothing new), `3` from the 3. Order `4 * 3 = 12`, not `24`.

After 12 applications every position is home; after 6 the four-cycle is half way round, at `3 4 1 2 5 6 7 8 9`.

### The perfect riffle shuffle

A 52-card out-shuffle keeps the top and bottom cards and interleaves the halves. Its cycles have lengths `1, 1, 2` and six of length `8`, so the deck returns after only `lcm(1, 2, 8) = 8` shuffles. It is a surprising fact that a shuffle that looks random has so small an order.

### Composing instead of repeating

To compute `p^k` without cycles, square repeatedly: `q = p^2` by `q[i] = p[p[i]]`, and combine the powers for the set bits of `k`. That is `O(n log k)`, simple to code, and a good check for the cycle method, which is `O(n)`.

### Change one thing

The shuffle changes: after each round the dealer also rotates the whole deck by one. Predict. The combined operation is a new permutation: compose once, then find its cycles.

### Variants and extensions

- **The `k`-th power.** In a cycle of length `ℓ`, move forward by `k mod ℓ`. That costs `n` for any `k`.
- **Square roots.** A cycle of odd length has its own root. Cycles of even length must be joined in pairs of equal length.
- **Swaps.** Sorting a permutation needs `n −` (number of cycles) swaps.
- **How many permutations have given cycle lengths?** `n!` divided by the product of `ℓᶜ·c!`, if length `ℓ` occurs `c` times ([[CMB-05.05]]).

### What to practise next

- Decompose a random permutation of 8 by hand.
- Compute its 1000th power.
- Then try the practice pack.

### Quick recap

- Split into cycles.
- Order is the lcm of lengths.
- Modulo a prime, keep prime maxima.
- Powers are cycle rotations.
