## The 60-second version

**Randomised techniques** let a program roll dice so that no input can be its bad case, or so that a slow check becomes a quick one. Nine moves cover this article.

1. **Random tickets.** Give each value a random 64-bit number and add. Equal contents give equal totals ([[PRB-03.01]]).
2. **Random pivot, random order.** A bad input cannot be bad for every choice ([[PRB-03.02]]).
3. **Repeat and add.** Independent tries multiply the error; many questions add it ([[PRB-03.03]]).
4. **Count pairs.** Among `d` values, collisions start near the square root of `d` ([[PRB-03.04]]).
5. **Know what is random.** The time or the answer ([[PRB-03.05]]).
6. **Hide the seed.** Use the clock, and salt your hash maps ([[PRB-03.06]]).
7. **Draw the hash function.** Then every set of keys behaves well on average ([[PRB-03.07]]).
8. **Trade certainty for space.** Bit boards and short signatures ([[PRB-03.08]]).
9. **Sums concentrate.** Independent small parts stay near their mean ([[PRB-03.09]]).

### One-minute example

Are the items `5 3 5` the same collection as `3 5 5`? Give 5 the ticket 55 and 3 the ticket 32. Both sides add to 142. With real 64-bit tickets, two different collections agree with a chance so small that a whole test file is safe.

Now ask the same for 200,000 stretches of a long array. Store running sums of the tickets once. Every question is then two subtractions.

## Use this when

- Two groups must be compared **ignoring order**, many times.
- A simple method is fast on average but **slow on an arranged input**.
- A claimed result is **much cheaper to check** with random probes than to recompute.
- A problem lets many values **hide one good choice** that a random guess finds often.
- Memory is too small for the exact answer and a **small error is allowed**.
- Your solution uses hashes and someone else **chooses the input**.

Choose something else when the answer must be certain and cannot be checked, when a short deterministic method exists, or when the chance of a good guess can be tiny. A random method needs a proof that good choices are common.

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "same multiset", "each an even number of times" | tickets and prefix sums | [[PRB-03.01]] |
| "k-th smallest", "points arrive", order decides speed | shuffle first | [[PRB-03.02]] |
| "verify the product", "at least half of the items" | random probe, repeat | [[PRB-03.03]] |
| "how many bits", "find two with the same value" | count pairs | [[PRB-03.04]] |
| "any valid answer", with a cheap checker | retry until it passes | [[PRB-03.05]] |
| interactive or hackable tests | clock seed, salted hash | [[PRB-03.06]] |
| "worst case over all keys" | random hash from a family | [[PRB-03.07]] |
| "seen before?", "how similar?" with little memory | filter, signature | [[PRB-03.08]] |
| "probability of failure after k repeats" with a vote | tail bound | [[PRB-03.09]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[PRB-03.01]] | Sum and XOR fingerprints with the collision proof |
| [[PRB-03.02]] | Quickselect, fair shuffling, closest pair |
| [[PRB-03.03]] | Freivalds, union bound, minimum cut |
| [[PRB-03.04]] | The square-root rule and the subset attack |
| [[PRB-03.05]] | The two contracts and how to convert them |
| [[PRB-03.06]] | Seeds, ranges, anti-hash defence |
| [[PRB-03.07]] | A universal family and perfect hashing |
| [[PRB-03.08]] | Bloom filters, min-hash, distinct counts |
| [[PRB-03.09]] | Chernoff bounds, majority votes, loads |

Read .01 to .04 in order. Lesson .06 can be read at any time and pays off at once. Lessons .07 to .09 go deeper and lean on .03.

### What you need first

Prefix sums, expected value and linearity, indicators, and the inequalities of Markov and Chebyshev. They are taught in [[PRB-01.02]], [[PRB-02.01]] and [[PRB-02.06]]. Polynomial string fingerprints, where order matters, are in [[STR-02.01]].

## When you're stuck on a problem like this

1. **Ask what the worst input does to your method.** If you can describe it, an opponent can build it.
2. **Ask what you could check quickly.** A checker turns guesses into certain answers.
3. **Ask how often a random guess is right.** Half is excellent, one in a thousand can still work, one in a billion cannot.
4. **Ask what can be replaced by a random number.** Values, orders, pivots, vectors, functions.
5. **Count the chances to fail.** Multiply the error of one test by the number of tests.
6. **Count pairs, not items,** whenever fingerprints go into one container.
7. **Keep a brute force.** Randomised code still needs testing, with the seed printed.

## Cheat card

| You want | You write |
|---|---|
| Equal multisets | prefix sums of a random 64-bit ticket per value |
| All counts even | prefix XOR of tickets, count equal masks |
| Equal sets | add the ticket on first arrival only |
| k-th smallest | random pivot, three-way split |
| Fair shuffle | swap position `i` with a position in `0..i` |
| Check `AB = C` | compare `A(Br)` with `Cr` for random `r` |
| Error after k tries | `eps^k`; over `q` questions at most `q*eps^k` |
| Any collision among n of d | at most `n(n-1)/(2d)` |
| Even chance of a collision | about `1.18*sqrt(d)` items |
| Seed | `steady_clock::now().time_since_epoch().count()` |
| Safe hash map | splitmix64 of key plus clock salt |
| Universal hash | `((a*x+b) % p) % m`, `a` in `1..p-1` |
| Bloom best k | `(m/n)*ln 2` |
| Set similarity | fraction of equal minima over k hashes |
| Upper tail | `exp(-(c ln c - c + 1)*mean)` |

**Numbers to remember.** A shared birthday is even odds at 23 people. For 10^9 + 7 it is about 37,000 items. A uniform draw is a central pivot half the time. Minimum cut survives one contraction run with chance at least `2/(n(n-1))`.

**The three most common bugs.** A fixed seed. A new ticket for every position instead of every value. Trusting a 32-bit fingerprint in a large set.

**Snippets.** `draw_tickets`, `kth_smallest`, `shuffle_items`, `closest_pair`, `product_looks_right`, `min_cut`, `SaltedHash`, `UniversalHash`, `PerfectSet`, `BloomFilter`, `signature`, `runs_needed`.

### Practice assignment · Seven problems

Seven original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · Same parcels

A belt holds `n ≤ 200000` parcels, each with a type number up to `10^9`. For each of `q ≤ 200000` questions, say whether positions `l1..r1` and `l2..r2` hold the same types with the same counts. Input `n q`, the types, then one line `l1 r1 l2 r2` per question.

```input
6 3 5 3 5 8 3 5 1 3 4 6 1 3 3 5 5 6 2 3
```

```output
NO
NO
YES
```

The belt is `5 3 5 8 3 5`. Positions 1 to 3 and 4 to 6 hold different types. The third question compares `3 5` with `3 5`.

<details class="answer">
<summary>Hint</summary>

One random ticket per type, running sums, and a length check. See [[PRB-03.01]].

</details>

<details>
<summary>02 · The two closest stalls</summary>

`n ≤ 200000` stalls stand at whole-number points with coordinates from 0 to `10^9`. Print the smallest squared distance between two different stalls. Two stalls may share a point.

```input
4 0 0 5 5 1 1 9 9
```

```output
2
```

Four stalls; the closest two are `(0,0)` and `(1,1)`.

<details class="answer">
<summary>Hint</summary>

Shuffle, keep a grid whose side is the current best distance, and rebuild when it improves. See [[PRB-03.02]].

</details>
</details>

<details>
<summary>03 · Audit the products</summary>

A clerk sends `t` claims that `C = A·B` for square tables. The sum of `n^2` over all claims is at most 250000, so a single `n` is at most 500. Entries of `A` and `B` are at most 1000. For each claim print `YES` or `NO`.

```input
1 2 1 2 3 4 5 6 7 8 19 22 43 51
```

```output
NO
```

The product of the two tables is `19 22 / 43 50`, so the last cell of the claim is wrong.

<details class="answer">
<summary>Hint</summary>

Compare `A(Br)` with `Cr` for a random vector. Choose the prime so that true claims are exact. See [[PRB-03.03]].

</details>
</details>

<details>
<summary>04 · When do labels clash</summary>

New items get one of `d ≤ 10^12` labels, uniformly and independently. Print the smallest number of items for which some two share a label with probability at least `p` percent, `1 ≤ p ≤ 99`. Input `d p`.

```input
365 50
```

```output
23
```

With 365 labels, 23 items pass one half and 22 do not.

<details class="answer">
<summary>Hint</summary>

Multiply the chances that each new item misses all earlier labels. The number of steps grows like the square root of `d`. Be careful with an exact tie. See [[PRB-03.04]].

</details>
</details>

<details>
<summary>05 · Unlucky rules</summary>

A rule is `h(z) = ((a·z + b) mod p) mod m`, with `p ≤ 1000000007` prime, `1 ≤ a < p` and `0 ≤ b < p`. Given `p m x y` with two different keys below `p`, count the rules that put `x` and `y` in one slot.

```input
17 6 0 2
```

```output
32
```

This is the family traced in the lesson, where every pair of keys collides under 32 rules.

<details class="answer">
<summary>Hint</summary>

Each rule matches one ordered pair of different residues. Count residues per slot. The keys do not matter. See [[PRB-03.07]].

</details>
</details>

<details>
<summary>06 · The doorman's bit board</summary>

A filter has `m ≤ 10^6` bits and `k ≤ 10` rules `h_i(x) = ((a_i·x + b_i) mod 2147483647) mod m`. Insert `n` keys, answer `q` queries with `MAYBE` or `NO`, then print how many `MAYBE` answers were for keys never inserted. Input `m k n q`, the `k` pairs `a b`, the inserted keys, the queries.

```input
16 3 4 3 3 4 5 1 7 2 11 22 33 44 11 101 100
```

```output
MAYBE
NO
NO
0
```

Three rules on 16 bits, four keys in, three queries. The last line counts the wrong `MAYBE` answers.

<details class="answer">
<summary>Hint</summary>

Keep the true set beside the bits, only to judge the answers. Reduce modulo the big prime before the modulo `m`. See [[PRB-03.08]].

</details>
</details>

<details>
<summary>07 · Ask the panel again</summary>

Each panel member errs with probability `e` percent, `1 ≤ e ≤ 40`, independently. Print the smallest odd panel size whose majority errs with probability at most `10^-t`, `1 ≤ t ≤ 9`. Input `e t`.

```input
40 1
```

```output
41
```

One member errs 40 times in 100, which is above one in ten, so the panel must be larger.

<details class="answer">
<summary>Hint</summary>

Compute the exact tail by a one-row DP and try odd sizes in order. A bound alone asks for far too many. See [[PRB-03.09]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| Different collections compare equal | [[PRB-03.01]] |
| Time limit on arranged data | [[PRB-03.02]] and [[PRB-03.06]] |
| A random check fails now and then | [[PRB-03.03]] and [[PRB-03.04]] |
| A retry loop never ends | [[PRB-03.05]] |
| Chains or boards behave badly | [[PRB-03.07]] and [[PRB-03.08]] |
| A repeat count is far too large or small | [[PRB-03.09]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| Kleinberg and Tardos | [[book:KT:734|ch. 13 (p. 708)]] | The full chapter: contraction, medians, hashing, Chernoff |
| Skiena | [[book:ADM:197|§6.4 (p. 182)]] | Bloom filters, perfect and min-wise hashing |
| CLRS | [[book:CLRS:385|§11.3]] | Random and universal hashing |
| Shoup | [[book:SHP:303|§9.2 (p. 285)]] | Exact uniform sampling and retry analysis |
| CPH | [[book:CPH:242|p. 232]] | Freivalds and random colouring in brief |
| MCS | [[book:MCS:942|§20.5 (p. 934)]] | Chernoff bounds with full proofs |
