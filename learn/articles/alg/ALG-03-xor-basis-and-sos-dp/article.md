## The 60-second version

**XOR basis and SOS DP** answer two kinds of question about bit masks.

**Choosing numbers and XORing them.** Keep a **basis**: at most one number for each highest bit. It describes every value you can build, in at most 60 words for 60-bit inputs.

1. **Insert** a number by cancelling it with the kept ones. Keep what is left, if anything.
2. **Membership:** a target is buildable exactly when it cancels to 0.
3. **Maximum:** walk the bits from the top and XOR in a kept number when it helps.
4. **Counting:** with rank `r` from `n` numbers there are 2^r values, each made by 2^(n−r) subsets.
5. **Order:** clean the rows, and the bits of `k` spell the `k`-th value.

**Summing over masks.** For each bit, push values from masks without it to masks with it (subsets), or the other way (supersets). That costs n·2^n instead of 3^n. Subtracting undoes it (Möbius). Transform, multiply and undo to get OR, AND and XOR convolutions.

**Products that are squares.** A number is a row of prime parities, product is XOR. Above the square root of the limit each number has at most one prime ([[ALG-03.10]]).

### One-minute example

Numbers 5 and 6 have basis {5, 3}, rank 2. They build 0, 3, 5 and 6. The largest is 6, the value 4 is impossible, and with two numbers each value comes from one subset.

## Use this when

- The statement lets you **choose any subset** and combine it with **XOR**.
- It asks which values are reachable, how many, how often, the largest, or the `k`-th.
- Operations are **toggles**: pressing twice undoes. Or equations hold "odd or even".
- A table is indexed by **masks of up to about 20 bits**, and you need totals over subsets or supersets.
- You must combine two tables by OR, AND or XOR of their indices.

Choose something else when you pick exactly **two** numbers (a trie or bit greedy, [[BITS-02.04]]), when the operation is ordinary addition (the FFT article), or when the masks have 40 bits (meet in the middle).

**A product must be a perfect square, or values are small and shared primes matter** ([[ALG-03.10]]).

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "can some of them XOR to x" | basis membership | [[ALG-03.01]] |
| "maximise the XOR of a chosen set" | greedy from the top | [[ALG-03.02]] |
| "how many different results" or "how many ways" | rank | [[ALG-03.03]] |
| "k-th smallest result" | cleaned rows | [[ALG-03.04]] |
| "for every mask, total over its submasks" | subset sums | [[ALG-03.05]] |
| "items containing all required features" | superset sums | [[ALG-03.06]] |
| "exactly this union" | zeta then Möbius | [[ALG-03.07]] |
| "pairs whose OR, AND, XOR is k" | convolution | [[ALG-03.08]] |
| "toggle equations, count solutions" | elimination over GF(2) | [[ALG-03.09]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[ALG-03.01]] | Drawers by highest bit, insert and test |
| [[ALG-03.02]] | Greedy maximum, minimum, ranges with newest owners |
| [[ALG-03.03]] | Counts, ways, sum of all XORs |
| [[ALG-03.04]] | Reduced rows, k-th value and rank of a value |
| [[ALG-03.05]] | One round per bit, submask totals |
| [[ALG-03.06]] | Supersets, disjoint items |
| [[ALG-03.07]] | Zeta, Möbius, exact counts |
| [[ALG-03.08]] | OR, AND, XOR and subset convolution |
| [[ALG-03.09]] | Dimension, kernel, solving XOR equations |
| [[ALG-03.10]] | Parity rows, one large prime per number, masks of small primes |

Read .01 to .04 in order. Lessons .05 to .08 form a second chain. Lesson .09 is the theory under both, and can be read at any point after .01.

## When you're stuck on a problem like this

1. **Name the objects.** Are they numbers you combine, or tables indexed by sets?
2. **For numbers, ask if XOR is the only operation.** Then build the basis first. Ask what the question needs: yes or no, a maximum, a count, a position.
3. **Check** `n` **against the bits.** A million numbers of 60 bits are still a basis of 60.
4. **Is zero special?** Decide whether the empty subset counts before you write code.
5. **For tables, write the sum.** Over what exactly: subsets, supersets, disjoint pairs, all pairs?
6. **Check the direction** with two bits by hand. It is the most common error.
7. **Do you need exact values?** Sum, then invert. Maximum and minimum cannot be inverted.
8. **Test small.** Compare with the 2^n or 4^n loop on random inputs of length up to 8.

To rebuild from memory, write the drawers (.01), the top-down greedy (.02), the spare factor (.03), the cleaning (.04), then one loop for subsets and its two variations (.05 to .07).

### Practice assignment

Six original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has a starter file and a local checker in the practice folder. A pass means your program matched the published cases, not that it is proven correct.

#### Task 01 · The lamp board

A board has 60 lamps. Button `i` flips the lamps written in the mask `a_i`, and all lamps start off. Print how many different lamp patterns can be shown. Then, for each target mask, print `YES` if it can be shown and `NO` if not. Input `n q`, then `n` button masks, then `q` targets, with 1 ≤ n, q ≤ 100000 and masks below 2^60.

```input
3 4 3 5 6 6 1 0 7
```

```output
4
YES
NO
YES
NO
```

The buttons are 3, 5, 6 and 6. Since 3 XOR 5 = 6, the rank is 2 and four patterns exist. The targets 1 and 7 are not among 0, 3, 5 and 6, but 0 is.

<details class="answer">
<summary>Hint</summary>

The answer for the first line is a power of two. See [[ALG-03.01]] and [[ALG-03.03]].

</details>

<details>
<summary>Task 02 · The best charm</summary>

You hold a charm of value `s` and `n` stones. Choosing any set of stones, possibly none, changes the value to `s` XOR the chosen stones. Print the largest value you can reach, and the number of sets that reach it modulo 998244353. Input `n s`, then `n` values, with 1 ≤ n ≤ 100000 and everything below 2^60.

```input
3 5 22 9 31
```

```output
26 2
```

With `s = 5` and stones 22, 9, 31, the largest value is 26. The stones have rank 2, so each value comes from 2 sets.

Hint: the start value takes part in the greedy, and the spare stones decide the count. Return to [[ALG-03.02]].

</details>

<details>
<summary>Task 03 · Numbered patterns</summary>

From `n` numbers, take every non-empty subset and XOR it. List the different results in increasing order. For each query `k`, print the `k`-th entry counting from 1, or `-1` if the list is shorter. Input `n q`, the `n` numbers, then `q` values of `k`, with 1 ≤ n, q ≤ 100000, numbers below 2^60 and k ≤ 10^18.

```input
3 5 1 2 3 1 2 3 4 5
```

```output
0
1
2
3
-1
```

The numbers 1, 2, 3 give the results 0, 1, 2, 3. Zero appears because 1 XOR 2 XOR 3 = 0.

Hint: clean the rows, then decide whether 0 is in the list. Return to [[ALG-03.04]].

</details>

<details>
<summary>Task 04 · Who fits, who covers</summary>

There are `m` items, each a mask of `b` features. For each query mask `u`, print the number of items whose features all lie inside `u`, then the number of items that have every feature of `u`. Input `b m q`, the items, then the queries, with b ≤ 18, m ≤ 100000 and q ≤ 30000.

```input
3 5 4 5 3 7 2 5 1 2 7 0
```

```output
0 4
1 3
5 1
0 5
```

Check the first query by hand against the five items before you trust your loops.

Hint: two tables from the same counts, built in opposite directions. Return to [[ALG-03.06]].

</details>

<details>
<summary>Task 05 · Exact unions</summary>

There are `m` items, each a mask of `b` features. Equal masks are still separate items. For each query mask `u`, print the number of non-empty groups whose OR is exactly `u`, modulo 998244353. Input `b m q`, the items, then the queries, with b ≤ 18, m ≤ 100000 and q ≤ 30000.

```input
2 4 4 1 2 3 1 0 1 2 3
```

```output
0
3
1
11
```

The items 1, 2, 3, 1 give 0, 3, 1 and 11 groups for the unions 0 to 3.

Hint: count groups whose union lies inside each mask, then undo. Return to [[ALG-03.07]].

</details>

<details>
<summary>Task 06 · Matching cards</summary>

You hold `m` cards with numbers below 2^b. For every `k` from 0 to 2^b − 1, print the number of unordered pairs of different cards whose XOR is `k`. Input `b m`, then the numbers, with b ≤ 16 and m ≤ 100000.

```input
2 5 0 1 1 2 3
```

```output
1 3 3 3
```

The cards are 0, 1, 1, 2, 3. Two of them are equal, and that pair counts towards `k = 0`.

Hint: transform the card counts, square, invert, then deal with a card meeting itself. Return to [[ALG-03.08]].

</details>

### Where to return if you get stuck

| Symptom | Go to |
|---|---|
| target reported buildable when it is not | the drawers, [[ALG-03.01]] |
| maximum too small | greedy order, [[ALG-03.02]] |
| count is half or double | spare factor, [[ALG-03.03]] |
| values out of order | cleaning, [[ALG-03.04]] |
| totals too large | loop order, [[ALG-03.05]] |
| numbers plausible but wrong | direction, [[ALG-03.06]] |
| "exactly" comes out as "at most" | inverse, [[ALG-03.07]] |
| results 2^b times too big | division, [[ALG-03.08]] |
| solution count wrong | rank, [[ALG-03.09]] |

## Cheat card

| Piece | Rule |
|---|---|
| Insert | cancel from the top bit; keep the leftover |
| Test | leftover is 0 |
| Maximum | `best = max(best, best ^ pivot[b])`, high to low |
| Count | 2^r values, 2^(n−r) subsets each |
| Sum of all XORs | OR of all · 2^(n−1) |
| k-th | clean the rows; XOR those picked by the bits of k |
| Subsets | `if (mask & bit) f[mask] += f[mask ^ bit]` |
| Supersets | `if (!(mask & bit)) f[mask] += f[mask \| bit]` |
| Möbius | same loop with `-=` |
| OR / AND | subset / superset transform, multiply, invert |
| XOR | `(u, v) → (u + v, u − v)`, then divide by 2^b |
| Disjoint pairs | layers by set size, O(b²2^b) |

**Three common bugs:** the wrong direction of a mask sum; forgetting that the empty subset gives 0; `1 << r` in 32 bits.

**Code to copy:** `XorBasis` in [[ALG-03.01]], `reduced_basis` in [[ALG-03.04]], `subset_sums` in [[ALG-03.05]], `xor_convolution` in [[ALG-03.08]].

### Book shelf

- [[book:ARN:493|Arndt, Walsh transform and relatives: XOR, OR, AND and subset convolution (pp. 481–497 printed)]].
- [[book:ARN:495|Arndt, arithmetic (zeta and Möbius) transforms (p. 483 printed)]].
- [[book:SHP:376|Shoup chapter 13, modules and vector spaces (from p. 358 printed)]].
- [[book:SHP:393|Shoup, rank and nullity (p. 375 printed)]].

### Related and next

Bit basics are in [[BITS-01]] and [[BITS-02]]. Walking the submasks of one mask is [[BITS-02.06]]. Real and modular elimination is the linear algebra article (ALG-06). The number-theory Möbius function is in [[NT-06]].
