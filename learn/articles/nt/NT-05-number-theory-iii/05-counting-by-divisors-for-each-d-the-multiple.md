---
id: NT-05.05
title: "Counting by divisors (for each d, the multiples of d)"
level: L5
hard: false
prereqs: [NT-05.04]
cues: ["for each d loop over multiples", "harmonic sum", "gcd of pairs from an array", "count pairs with gcd exactly g", "values up to 10^6", "frequency array over divisors", "O(N log N)"]
---

> [!story] The greatest shared batch
> A baker has thousands of trays, each with some number of rolls. For every possible batch size `g`, the manager wants to know how many pairs of trays have `g` as their greatest common batch.
>
> Testing every pair takes forever. But counting how many trays are divisible by each size is quick, and the pairs follow from the counts.

Values are bounded, say at most `10^6`. That bound lets you loop over divisors and their multiples, which costs only about `N ln N` steps in total.

### The picture: shelves labelled by size

> [!picture] A shelf for every possible divisor
> Shelf `d` holds every tray whose count is a multiple of `d`. Pairs on shelf `d` share the factor `d`, but maybe a larger factor too. Remove the pairs already on the shelves `2d, 3d, ...`.
>
> | In the bakery | In the program |
> |---|---|
> | trays with `x` rolls | `freq[x]` |
> | shelf `d` | all multiples of `d` |
> | trays on shelf `d` | `c = sum of freq[multiples]` |
> | pairs on shelf `d` | `c (c-1) / 2` |
> | pairs whose gcd is exactly `d` | after subtracting multiples |

![Rows showing which of the numbers 2, 3, 4, 6 are multiples of each divisor.](img/divisors.svg)

### The idea in plain words

**Count the easy set first.** "Gcd divisible by `d`" means both numbers are multiples of `d`, and that is a pure count.

**Subtract the harder cases.** A gcd that is a multiple of `d` but not equal to it is `2d`, `3d`, and so on. If you handle `d` from largest to smallest, those are already known.

### A tiny example by hand

The trays hold 2, 4, 6 and 3 rolls.

> [!pause] Before the table: predict
> How many pairs have gcd exactly 2? How about exactly 1?

{{trace: NT-05/divisors.trace.md}}

The shelf `d = 2` holds `2, 4, 6`: three trays, three pairs, all with gcd 2. Shelf `d = 3` holds `6, 3`, one pair with gcd 3. Shelf `d = 1` holds all four, six pairs, of which `3 + 1 = 4` were already claimed, leaving 2 pairs with gcd 1.

### The precise version

For values up to `M`:

1. `freq[x]` = number of occurrences of `x`.
2. For `d` from `M` down to 1:
   - `c = freq[d] + freq[2d] + ...`
   - `exact[d] = c (c - 1) / 2 - exact[2d] - exact[3d] - ...`

{{code: NT-05/divisors.teach.cpp region=solve}}

Rules to remember:

1. **Descending order of** `d`**,** since `exact[d]` needs larger entries.
2. **Unordered pairs** `c (c-1) / 2`; ordered pairs would be `c (c-1)`.
3. **64-bit counts,** since pairs can reach `5 * 10^11`.
4. **The loops cost the harmonic sum,** `M (1 + 1/2 + 1/3 + ...)`.

### Why it works

**In one breath.** A pair counted on shelf `d` has a gcd that is some multiple of `d`, and each multiple is counted exactly once.

**Proof.** A pair has both numbers in shelf `d` iff `d` divides both iff `d` divides their gcd `g`, that is `g` is a multiple of `d`. So `c (c-1) / 2 = sum of exact[k d]` over `k = 1, 2, ...`. Solving for `exact[d]` subtracts the terms with `k >= 2`, which have larger index and were computed earlier in descending order.

**The cost.** For each `d`, the loop takes `M / d` steps. The sum of `M / d` for `d = 1..M` is about `M ln M`, which for `M = 10^6` is `1.4 * 10^7`. Both inner loops have this cost.

**Check on the tiny example.** `exact[1] = 6 - exact[2] - exact[3] = 6 - 3 - 1 = 2`. ✓

### What it costs

`O(n + M log M)` time and `O(M)` memory. No sieve or `mu` is needed.

| method | time for `n = 2 * 10^5`, `M = 10^6` |
|:---|:---|
| all pairs | about `2 * 10^10` gcds, too slow |
| divisor loops | about `3 * 10^7` steps |
| Möbius formula | similar, needs `mu` |

### Example problem E1: the baker

> **Problem.** For each `g` from 1 to the largest value, print the number of index pairs whose gcd is exactly `g`.
>
> Limits: `n ≤ 10^5`, values at most `10^5`.
>
> Example: values `2 4 6 3` give `2 3 1 0 0 0`.

**Plan.** Frequencies, then the descending loop.

**Testing.** The program was compared with all pairs for small arrays, including repeated values and a single element.

**Contest version.**

{{code: NT-05/divisors.contest.cpp region=snippet}}

### The same loops, other answers

**The largest gcd of any pair.** The largest `d` with `c >= 2`. In the tiny example it is `3`.

**How many elements divide each value.** For each `d`, add `freq[d]` to every multiple of `d`: `below[x]` counts elements that divide `x`. Loop over `d`, then multiples, the same cost in the other direction.

**Number of pairs where one divides the other.** For each `d`, add `freq[d] * (c - freq[d])`, plus `freq[d] (freq[d]-1) / 2` for equal values.

**Count of subsets with gcd 1.** The number of non-empty subsets on shelf `d` is `2^c - 1`; subtract the exact counts of multiples, all modulo a prime. The worked example below does this.

### Worked example: a subset count

Shelf sizes for `2,4,6,3`: `c(6) = 1, c(4) = 1, c(3) = 2, c(2) = 3, c(1) = 4`. Subsets per shelf: `1, 1, 3, 7, 15`. Exact: `e6 = 1, e4 = 1, e3 = 3 - e6 = 2, e2 = 7 - e4 - e6 = 5, e1 = 15 - e2 - e3 - e4 - e6 = 15 - 5 - 2 - 1 - 1 = 6`. So six subsets have gcd 1: `{2,3}, {4,3}, {2,4,3}, {2,6,3}, {4,6,3}, {2,4,6,3}`. Listing them by hand is a good check of the arithmetic.

### Factorising instead

When values are huge, up to `10^12`, but `n` is small, factorise each value by trial division up to `10^6` and enumerate its divisors, using a hash map as `freq`. A number up to `10^12` has at most 6,720 divisors.

### Worked example: triples, and a check

The trays hold `2, 4, 6, 3`. How many **triples** have gcd exactly `g`? Shelf 1 has four trays, so `C(4, 3) = 4` triples. Shelf 2 has three, so 1 triple. Shelf 3 has two, so none.

Go down: `exact(3) = 0`, `exact(2) = 1`, `exact(1) = 4 - 1 = 3`. The four triples are `{2,4,6}` with gcd 2, and `{2,4,3}`, `{2,6,3}`, `{4,6,3}` with gcd 1. ✓

Only the formula for the shelf changed. That is typical: first ask "how many choices lie completely on shelf `d`?", and the descending loop does the rest.

### Worked example: the pool changes

Now values come and go, and after each change you want the number of coprime pairs. Starting from the beginning each time would be too slow. Keep the shelf sizes `c(d)` and ask only: **how many of the present values are coprime to the new** `x`**?** With the function `mu` from [[NT-05.04]] that is

`sum of mu(d) · c(d)` over all divisors `d` of `x`.

The pool holds 6 and 10. Shelf sizes: `c(1) = 2`, `c(2) = 2`, `c(3) = c(5) = c(6) = c(10) = 1`.

- **Add 15.** Its divisors are 1, 3, 5, 15 with signs `+ - - +`. The sum is `2 - 1 - 1 + 0 = 0`. Indeed, 15 shares 3 with 6 and 5 with 10. Then raise the shelves 1, 3, 5, 15 by one.
- **Add 7.** Divisors 1 and 7: `3 - 0 = 3`. Coprime to all three. ✓
- **Remove 10.** First lower its shelves, then ask with the same sum: 6 and 10 share 2, 15 and 10 share 5, 7 is coprime. So the count of coprime pairs falls by 1.

Divisors that contain a square, such as 4 or 12, have `mu = 0` and can be left out. A number up to `10^6` has at most 7 different primes, so at most `2^7 = 128` divisors count. For 200,000 changes that is at most 26 million steps.

### Turning the question round: the largest gcd of k chosen values

You may choose `k` of the values so that their gcd is as large as possible. Do not look for the set. Look for the **shelf**: the largest `d` with `c(d) ≥ k`. Go down from the maximum and stop at the first one. The gcd of the chosen values is then exactly `d`. If it were a larger multiple, that shelf would have stopped you earlier.

For `2, 4, 6, 3` and `k = 3` it is shelf 2. For `k = 2` it is shelf 3, with 6 and 3. For `k = 4` only shelf 1 is left.

### Where the picture breaks

> [!picture] Where shelves stop fitting
> A shelf per value needs bounded values.
>
> | The picture says | What to remember |
> |---|---|
> | one shelf per size | values up to `10^18` need another method |
> | pairs on a shelf | for lcm conditions, loop over divisors of the lcm |
> | largest first | some identities are easier smallest first, such as sums over divisors |
> | counts add | for products, use modular exponentiation |

### Mistakes and misconceptions

> [!watch] Going through `d` upwards
> For the rolls 2, 4, 6, 3 there are 6 pairs in total. At `d = 1` the entries for 2 and 3 are still 0, so "gcd exactly 1" becomes 6 instead of 2. The larger `d` must be finished first: loop from the maximum down.

> [!watch] Subtracting the own entry
> If the inner loop starts at `d`, the freshly written count is subtracted from itself, and all answers are 0. Start at `2d`: only strict multiples are the "harder" cases.

> [!watch] `c · (c - 1)` in `int`
> The product is formed before halving and passes 2^31 from `c = 46,342` on. For 100,000 equal numbers the truth is 4,999,950,000. Make `c` a `long long`.

> [!watch] Trying only divisors that occur in the input
> For 6 and 10 the gcd is 2, and 2 is not in the list. A loop over the elements never looks at it. Let `d` run over all numbers up to the maximum.

> [!watch] Ignoring repeated values
> Two trays with 4 rolls form a pair with gcd 4. If `seen[v]` is only true or false, shelf 4 holds one tray and no pair. Count with `freq[v]++` and add up the frequencies.

> [!watch] A map in the inner loop
> For a maximum of 10^6 the loop makes about 14 million steps. An array does that in some 20 ms. A `map` needs a search of about 100 ns for each and takes over a second. The values are small, so use them as indices.

> [!watch] Stopping `d` at the square root
> For divisors of **one** number you may stop at the root. Here `d` stands for a gcd, which can be as large as the numbers: 10 and 10 have gcd 10, far above `√10`. Go up to the maximum.

### Check yourself

**1. Predict.** Pairs with gcd exactly 4 among `4 8 12`.

<details class="answer">
<summary>All pairs</summary>

`gcd(4,8)=4, gcd(4,12)=4, gcd(8,12)=4`: `3`.

</details>

**2. True or false.** The total of `exact` equals `n (n-1) / 2`.

<details class="answer">
<summary>Partition</summary>

True: each pair has one gcd.

</details>

**3. Find the bug.** `for (x = d; x <= top; x += d) exact[d] -= exact[x];`

<details class="answer">
<summary>Start</summary>

The loop starts at `d`, so it subtracts `exact[d]` from itself and leaves 0. It must start at `2 * d`.

</details>

**4. What changes if...** you need ordered pairs?

<details class="answer">
<summary>Double</summary>

Use `c(c - 1)`: each pair now counts in both orders. If `(i, i)` is allowed too, it is `c²`.

</details>

**5. Compute by hand.** Number of divisor-loop steps for `M = 6`.

<details class="answer">
<summary>Floors</summary>

`6 + 3 + 2 + 1 + 1 + 1 = 14`.

</details>

**6. Explain it back.** Why is the cost `M log M`?

<details class="answer">
<summary>Harmonic</summary>

`M/1 + M/2 + ... + M/M` grows like `M ln M`.

</details>

### Worked example: values 6, 10, 15

Here every pair shares a factor, yet no single factor is shared by all. `freq[6] = freq[10] = freq[15] = 1` and `M = 15`. Shelf `5` holds `10, 15`: one pair. Shelf `3` holds `6, 15`: one pair. Shelf `2` holds `6, 10`: one pair. Shelf `1` holds all three: three pairs, minus `1 + 1 + 1`, leaving `0` pairs with gcd 1. So `exact[1] = 0`: no two of them are coprime.

The set as a whole has gcd 1 although no pair does. Do not confuse "gcd of the set" with "gcd of pairs".

### Sums instead of counts

"Sum of `gcd(a_i, a_j)` over all pairs" is `sum of g * exact[g]`. For `2 4 6 3`: `1*2 + 2*3 + 3*1 = 11`. Directly: `gcd` values are `2, 2, 1, 2, 1, 3`, total `11`. ✓

"Sum of products of pairs with gcd exactly `g`" replaces the pair count of a shelf by `((sum)^2 - sum of squares) / 2`, and the same subtraction applies, since the shelf quantity is still a total over pairs.

### Choosing loop direction

If you know the answer for "multiple of `d`" and want "exactly `d`", go downward. If you know "exactly `d`" and want "sum over divisors of `x`", push from each `d` to its multiples, in any order. Draw one pair of small numbers and see which entries must be ready first.

### Change one thing

Ask for the number of **triples** with gcd exactly `g`. Predict the change. Use `C(c, 3)` in place of `c (c-1)/2`, and the same subtraction.

### Variants and extensions

- **There and back.** Sums over multiples take `n log n` steps, or `n log log n` if done prime by prime. Subtracting in the opposite order undoes them.
- **Speeding with primes:** subtract per prime for `O(M log log M)`.
- **Online insertion** with `mu` and a count per divisor.
- **Pairs with a given lcm.** Sum over divisors, multiply place by place, and undo the sum.

### What to practise next

- Run the loops for `6 10 15`.
- Add the "largest gcd" query.
- Continue with Josephus.

### Quick recap

- Count "divisible by `d`" first.
- Descend and subtract multiples.
- Harmonic cost.
- Bounded values only.

