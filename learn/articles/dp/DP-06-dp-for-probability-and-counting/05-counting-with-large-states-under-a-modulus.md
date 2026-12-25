---
id: DP-06.05
title: "Counting with large states under a modulus"
level: L5
hard: false
prereqs: [DP-06.04]
cues: ["answer modulo 998244353", "probability as modular fraction", "p times q inverse", "dice sum ways", "sliding window DP", "rolling arrays", "too many states to store"]
---

> [!story] The tabletop referee
> A referee is asked: with 2,000 six-sided dice, or dice with thousands of faces, how likely is a particular total? The number of outcomes has thousands of digits, and the probability is far smaller than any `double` can hold.
>
> The organisers ask for the answer "modulo 998244353". That is not an approximation. It is an exact fingerprint of the true fraction.

Two difficulties appear together: the counts are huge, and the table has many entries. A prime modulus handles the first, and two habits handle the second: **sliding windows** to move along the table fast, and **rolling arrays** to keep only what is needed.

### The picture: a sliding window on a ledger

> [!picture] Move the frame, do not recount
> Each new total is the sum of the last `m` entries of the previous row. As you move one step right, one entry joins the frame and one leaves. Keeping a running total means you never add the same numbers twice.
>
> | On the ledger | In the program |
> |---|---|
> | the previous row | counts for one fewer die |
> | a frame of width `m` | the faces 1 to `m` |
> | the running total | a prefix sum difference |
> | yesterday's page | the old array |
> | only two pages kept | rolling arrays |

![The new entry for total 4 is the sum of the three previous entries in the window.](img/dice.svg)

### The idea in plain words

**Count, then divide.** The number of ways to total `s` with `n` dice of `m` faces is a DP. The probability is that number divided by `m^n`. Modulo a prime, "divided by" means "times the inverse".

**Add die by die.** `ways[t]` for one more die is `ways[t-1] + ... + ways[t-m]`.

**Do the sum with prefixes,** so each die costs `O(s)` instead of `O(s m)`.

### A tiny example by hand

Dice with faces 1, 2, 3. Count totals with two of them.

> [!pause] Before the table: predict
> In how many ways can two such dice total 4?

{{trace: DP-06/dice.trace.md}}

The ways are `1+3, 2+2, 3+1`: three. In the table, the entry for total 4 is the sum of the three entries to the left of it in the previous row, `1 + 1 + 1`.

### The precise version

Let `D_n[t]` be the number of ordered results of `n` dice that total `t`. `D_0[0] = 1`.

`D_n[t] = D_{n-1}[t-1] + ... + D_{n-1}[t-m]`, ignoring negative indices.

With `pre[x] = D_{n-1}[0] + ... + D_{n-1}[x-1]`: `D_n[t] = pre[t] - pre[max(0, t-m)]`.

**Probability.** `D_n[s] * inverse(m^n) mod M`.

{{code: DP-06/dice.teach.cpp region=solve}}

Rules to remember:

1. **Build** `pre` **from the old row first,** then overwrite.
2. **Only keep totals up to** `s`**,** larger ones cannot help.
3. **Take the difference mod** `M` and keep it non-negative.
4. **Precompute the inverse once,** not per state.

### Why it works

**In one breath.** A total of `t` with `n` dice splits by the last die's face, and residues respect addition and multiplication.

**Proof.** Ordered outcomes with total `t` are partitioned by the face `f` of the last die; each class is in one-to-one correspondence with outcomes of `n - 1` dice totalling `t - f`. That gives the recurrence. Reduction modulo `M` commutes with `+`, `-` and `x`, so reducing at each step gives the residue of the true count. All `m^n` outcomes are equally likely, so the probability is `D_n[s] / m^n`, and since `M` is prime and larger than `m`, `m^n` is not divisible by `M` and has an inverse.

**Check on the tiny example.** `D_2[4] = 3`, probability `3/9 = 1/3`. ✓

### What "probability modulo a prime" means

The fraction `p/q` is printed as `p * q^(M-2) mod M`. It is an integer between 0 and `M - 1`. Two different programs that compute the same fraction print the same residue, whatever order they use, so the answer is exact.

For `1/3` with `M = 998244353` the residue is `332748118`, because `3 * 332748118 = 998244354`, which is 1 modulo `M`.

You can add, subtract and multiply these residues exactly like probabilities: the residue of `P(A) + P(B)` is the sum of the residues. You cannot compare them: a larger residue does not mean a larger probability.

### What it costs

`O(n s)` time, `O(s)` memory. With `n = 2000` and `s = 10,000` that is 20 million steps. The face count `m` does not appear, thanks to the window.

| approach | time | memory |
|:---|:---:|:---:|
| every face in a loop | `O(n s m)` | `O(s)` |
| prefix window | `O(n s)` | `O(s)` |
| full 2-D table | `O(n s)` | `O(n s)` |

### Example problem E1: the referee

> **Problem.** `n` dice with faces `1 .. m`. Print the number of ways to total `s` modulo `998244353`, and the probability of that total as a modular fraction.
>
> Limits: `1 ≤ n ≤ 2000`, `1 ≤ m ≤ 10^4`, `0 ≤ s ≤ 10^4`.
>
> Example: `n = 2, m = 6, s = 7` gives `6` ways and the residue of `6/36 = 1/6`.

**Plan.** Rolling DP with a window, then one inverse.

**Testing.** The program was compared with enumeration of every outcome for `n, m ≤ 6`, including impossible totals.

**Contest version.**

{{code: DP-06/dice.contest.cpp region=snippet}}

**Impossible totals** such as `s < n` or `s > n m` give 0 with no special code.

### Rolling arrays in general

Whenever row `i` depends only on row `i - 1`, keep two rows, or one if the update order allows. In this program one array and a prefix buffer are enough. For 0/1 knapsack, one array updated downward suffices; for unbounded, upward.

**When a row depends on the last** `k` **rows,** keep a ring of `k` rows indexed by `i % k`.

**When the state is huge but sparse,** use a hash map, and iterate over the states actually reached. It is slower per state, so prefer arrays when the range is dense.

**Symmetry shrinks tables.** The number of ways to total `s` with `n` dice equals that for `n (m+1) - s`, so only half the range is needed.

### Worked example: modular averages

The expected total of `n` dice is `n (m+1)/2`, exact as a residue: `n * (m+1) * inv(2)`. For two six-sided dice it is `7`. A DP that sums `t * D[t]` and divides by `m^n` must give the same residue: a nice test.

### Worked example: totals divisible by five

Three ordinary dice are rolled. In how many of the 216 cases is the total divisible by 5? You need not keep all totals, only the remainder.

After two dice the remainders 0 to 4 have the counts `7, 7, 8, 7, 7`. The third die shows remainder 0 once (face 5), remainder 1 twice (faces 1 and 6), and remainders 2, 3 and 4 once each. To end at 0, the remainder `r` needs a face with remainder `-r`:

`7·1 + 7·1 + 8·1 + 7·1 + 7·2 = 43`.

Check with the full table: totals 5, 10 and 15 have 6, 27 and 10 cases, together 43. ✓

The chance is `43/216`, close to one fifth. With more dice the five remainders come closer and closer to being equal.

**For a very large number of dice** put two halves together. If `c` holds the counts for `n` dice, the counts for `2n` dice are `sum of c[r] · c[s]` over all `r + s = t (mod d)`. So with `d²` steps per doubling, `n = 10^18` needs about 60 doublings. For `d = 1,000` that is some 100 million steps. A matrix would need `d³`.

### Reading a modular answer

Your program prints `332748118` for a probability, and you want to know which fraction that is. Try small denominators: multiply by 2, 3, 4, … and look whether a small number comes out. `332748118 · 3 = 998244354`, and that is 1 modulo `998244353`. So the fraction is `1/3`. This is the quickest way to compare a wrong output with your own calculation on paper.

### Where the picture breaks

> [!picture] Where the window stops sliding
> The frame must be a contiguous block of equal weights.
>
> | The picture says | What to remember |
> |---|---|
> | all faces weigh the same | unequal weights break the running total; use convolution or the loop |
> | the frame is contiguous | faces like 2, 3, 5 need one pass each |
> | residues replace numbers | you cannot find a maximum or compare sizes |
> | prime modulus | with a composite modulus, some inverses do not exist |

### Mistakes and misconceptions

> [!watch] A negative number after subtracting
> The window sum is `pre[t] - pre[t - m]`. Both are remainders, so the second may be larger. In C++ the result then stays negative, and the final answer is printed with a minus. Add `M` before the last `%`.

> [!watch] Inverting the wrong number
> The probability is `ways / m^n`. The inverse belongs to `m^n`, the number of all results. If you invert the sum of the ways, you get the fraction upside down. Compute the power once, invert it once, and multiply at the end.

> [!watch] Reading and writing the same array
> If `ways[2]` is overwritten and `ways[3]` then reads it, the same die is used twice. Two dice suddenly reach totals above 6. Build the prefix sums from the **old** row first; after that, overwriting is safe.

> [!watch] Products in `int`
> Two remainders near 10^9 have a product near 10^18, and an `int` holds only 2·10^9. The overflow happens before `%` can help. Convert first: `1LL * a * b % M`.

> [!watch] Comparing remainders
> "Which total is most likely?" cannot be read from numbers modulo `M`: a count of `M + 1` looks like 1. Remainders have no order. Use exact numbers, logarithms, or a reason such as symmetry.

> [!watch] Dividing in floating point
> `6^200` is about 10^155 and still fits in a `double`, but only with 16 digits. For the answer modulo `M` you need all of them, and for `n = 500` the value is infinite. Work with remainders from the first step.

> [!watch] Counting 1 + 3 and 3 + 1 as one
> For two dice and the total 4 there are three ways: 1+3, 2+2, 3+1. Without order there are two, and dividing by `3² = 9` gives a wrong chance. The dice are different objects, even if they look the same. Only then are all `m^n` results equally likely.

### Check yourself

**1. Predict.** `D_2[2]` for faces 1 to 3?

<details class="answer">
<summary>Only 1+1</summary>

`1`: only `1 + 1`.

</details>

**2. True or false.** The window makes the cost independent of `m`.

<details class="answer">
<summary>Prefix sums</summary>

True. Each entry is one difference of two prefix sums, however wide the window is.

</details>

**3. Find the bug.** `pre[t] - pre[t - m]` for every `t`.

<details class="answer">
<summary>Small t</summary>

For small `t` the index `t - m` is negative. Use `pre[max(0, t - m)]`.

</details>

**4. What changes if...** a face can be 0 too?

<details class="answer">
<summary>Window</summary>

The sum now includes `D[t]` itself: `pre[t+1] - pre[t-m]`. A face 0 leaves the total where it is.

</details>

**5. Compute by hand.** `D_2[6]` for faces 1 to 3.

<details class="answer">
<summary>Only 3+3</summary>

`1`: only `3 + 3`.

</details>

**6. Explain it back.** Why can we reduce modulo `M` at every step?

<details class="answer">
<summary>Compatibility</summary>

The remainder of a sum or product depends only on the remainders of its parts. So reducing early changes nothing.

</details>

### Worked example: dividing modulo a prime by hand

Take the small prime `M = 7` to see the mechanism. The inverse of 3 is the number `x` with `3x = 1 mod 7`: trying values, `x = 5`, since `15 = 14 + 1`. Fermat gives the same: `3^5 = 243 = 34 * 7 + 5`.

Now the probability that two dice with faces 1 to 3 total 4 is `3/9 = 1/3`. Modulo 7 the count is `3`, the denominator `9 = 2`, and the inverse of 2 is `4`. So the residue is `3 * 4 = 12 = 5`, which equals the inverse of 3. Reducing the fraction first or not makes no difference.

### When the modulus divides the denominator

If `M` divides the denominator, there is no inverse. With `M = 998244353` and denominators built from numbers up to `10^4`, that cannot happen, since a prime does not divide a product of smaller positive numbers. With tiny moduli such as 7 and seven-sided dice, it does, and the question is then ill-posed.

### Two rows or one

The program rebuilds the prefix array from the current row, then overwrites the row. The prefix array is effectively the previous row in cumulative form. An alternative keeps two rows and swaps them with `swap(a, b)`, which costs nothing, since vectors swap pointers. Either is fine; mixing "read old" and "write new" in one array without the prefix copy is the bug.

### Speed notes

The inner loop holds one subtraction, one addition and one remainder. The remainder is the slow part. Because `pre[t] - pre[x] + M` is below `2M`, a comparison and a subtraction can replace it: `v = a - b; if (v < 0) v += M;`. That makes the loop several times faster, and it is the first thing to try when a counting DP is just over the time limit.

### Change one thing

Each die has a different number of faces `m_i`. Predict. The loop is the same with `m` replaced per die, and the denominator is the product of the `m_i`, inverted once.

### Variants and extensions

- **Sum at most** `s` by one more prefix pass.
- **Divisibility states** `t mod d` when the total is large.
- **Matrix power** when `n` is enormous and `m` small.
- **A formula instead of a table.** Sometimes the table is a product of simple series, and its coefficients can be read off ([[ALG-05.01]]).

### What to practise next

- Roll the table for three dice with two faces.
- Check the mean residue identity.
- Then try the practice pack.

### Quick recap

- Count with a DP, divide by inverting once.
- Sliding window by prefix sums.
- Roll rows; keep only what is read.
- Residues are exact but not ordered.
