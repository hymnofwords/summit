## The 60-second version

**Counting** means finding how many things there are without listing them one by one. A problem asks "how many passwords", "how many ways to seat the guests", "how many teams", and the list would be far too long to write out, so you count it with a few rules instead.

The four rules that do almost all the work:
- **Product rule.** If each of 26 first letters has 10 possible digits after it, there are `26 · 10 = 260` codes. Multiply when each earlier choice leaves the same number of options at the next step.
- **Sum rule.** Add the counts of cases that do not overlap. For two overlapping cases, subtract the number counted in both once.
- **Division rule.** You counted every real object exactly d times (for example, every seating at a round table once for each of its n turns): divide by d.
- **Complement.** "At least one" is usually easier as "all of them" minus "none of them".

From these come the standard counts. **Permutations**: n distinct things in a row can be ordered in n! ways, and a row of k chosen from n in n!/(n − k)! ways. **Combinations**: choosing k things from n when the order does not matter gives C(n, k) = n!/(k! (n − k)!), read "n choose k". Pascal's triangle builds every C(n, k) from the two numbers above it.

On a signed 64-bit `long long`, `20!` fits and `21!` does not. Row 66 is the last full row of Pascal's triangle that fits. For queries modulo a fixed prime `p` with `n < p`, you can prepare factorials and inverse factorials once, then answer each `C(n, k)` in `O(1)`.

Two ways of thinking prove new formulas: a **bijection** (match two sets one to one, so they have the same size) and **double counting** (count one thing in two ways, so the two answers are equal). They give the identities: symmetry, Pascal, the row sum 2^n, the hockey stick and Vandermonde.

Last, the **pigeonhole principle**: more objects than boxes means some box holds two. It proves that an answer always exists, and when the boxes are few, an array finds it.

## Use this when

**The problem asks "how many" and the things can be built step by step.**
- Codes, passwords, licence plates, menus, paths through a grid: write down the steps of building one object and multiply the options ([[CMB-01.01]]).
- If the number of options at a step depends on what was chosen earlier, split into cases first, then multiply inside each case.

**The order matters, or the things are arranged.**
- Running orders, rankings, seatings in a row: n! or n!/(n − k)! ([[CMB-01.02]]).
- Round tables of distinct guests: divide n! by n for rotations, and by another 2 for reflections when n ≥ 3 and reflections are equivalent. For necklaces or repeated labels, check that every arrangement has the same number of distinct equivalent orders; otherwise use Burnside’s lemma (CMB-04).
- Words with repeated letters: divide by the orderings of each group of identical letters.

**The order does not matter: teams, committees, subsets, bit strings.**
- Choosing k from n: C(n, k) ([[CMB-01.03]]).
- Paths on a grid that only go right and up: C(right + up, right).
- “At least one from each group”: count the complement. If missing-group cases overlap, account for their intersections (CMB-02).

**The answer is huge and the statement says "modulo 10^9 + 7" or "modulo 998244353".**
- Many C(n, k) questions with n up to about 10^6: factorial and inverse factorial tables ([[CMB-01.04]]).
- A modulus that is not prime, or a prime smaller than n: the tables break. See the warnings in that section.

**The direct count is messy, but another view is clean.**
- A sum over all stretches, all pairs or all subsets: ask how many of them each single element belongs to, and add its contribution ([[CMB-01.05]]).
- Two sets that look different but have the same size: find the matching, then count the easier one.
- A sum of binomial coefficients: look for an identity ([[CMB-01.06]]).

**The statement says "prove there always exists" or "an answer always exists, find one".**
- n + 1 numbers and n remainders, prefix sums modulo n, a sequence x → f(x) with few values: the pigeonhole principle ([[CMB-01.07]]).

**A counting step hides inside a bigger problem.**
- A graph, greedy or DP solution often ends with "… and the groups can be ordered in k! ways" or "… times C(n, k) ways to pick which ones". The counting part is usually a line or two of code, but getting it wrong costs the whole problem. Check it on its own with a brute force.

**Not this article:**
- Stars and bars, Catalan numbers, inclusion–exclusion for three or more sets, derangements: the second combinatorics article (CMB-02).
- Counting that needs a table of earlier answers ("how many ways to climb n stairs"): dynamic programming.
- C(n, k) modulo a small prime, with Lucas' theorem: number theory (NT-05).

## When you're stuck on a problem like this

Ask these in order.

1. **Can I list the answers for tiny inputs?** Write a brute force that lists every object for n = 1 to 6 and counts them. The numbers often suggest the formula, and later they check it.
2. **How would I build one object, step by step?** Name the steps. If every step has a fixed number of options, multiply.
3. **Does the number of options change with earlier choices?** Then split into cases, so that inside each case the count is fixed. Check that the cases do not overlap and that none is missing.
4. **Did I count some objects more than once?** If every object is counted the same number of times, divide. If not, the division rule does not apply: split into cases instead.
5. **Is the complement easier?** "At least one", "not all the same", "some two adjacent" are often easier as "all" minus the opposite.
6. **Does order matter?** If swapping two chosen things gives the same object, use C(n, k), not n!/(n − k)!.
7. **Can I see the objects as something else?** Subsets as bit strings, paths as words of R and U, a sum split into parts as plus signs in gaps. A bijection turns a strange count into a known one.
8. **Is it a big sum over pairs, stretches or subsets?** Turn it around: for each element, count how many of them include it, and multiply by its value.
9. **Does the answer fit?** int stops at 12!, `long long` at 20! and at row 66 of Pascal's triangle. Reduce modulo the prime after every multiplication, and never divide remainders: multiply by the inverse instead.
10. **Is the modulus prime and bigger than n?** If not, the inverse factorial tables give wrong answers.
11. **Is the claim "something must exist"?** Name the objects, the boxes and the rule that puts each object into a box. If there are more objects than boxes, two share a box.
12. **Does my formula agree with the brute force?** Compare on every small n, including n = 0, n = 1, k = 0, k = n and k > n.

## Cheat card

**When.** "How many ways", "count the arrangements / teams / paths", answers modulo a prime, "prove that there always exist two".

**Rules.**
1. Steps one after another: multiply. Separate cases: add. Overlap of two cases: subtract it once.
2. Each object counted d times: divide by d. "At least one" = all − none.
3. Row of n: n!. Row of k from n: n!/(n − k)!. Round table of n ≥ 1 distinct guests, rotations equivalent: (n − 1)!. Choose k from n: C(n, k).
4. C(n, k) = C(n − 1, k − 1) + C(n − 1, k), C(n, k) = C(n, n − k), C(n, 0) = C(n, n) = 1, C(n, k) = 0 when k < 0 or k > n.
5. Modulo a prime p > N, where the tables cover indices 0..N and n ≤ N: C(n, k) = fact[n] · invFact[k] · invFact[n − k], with invFact[n] = fact[n]^(p − 2) and invFact[i − 1] = invFact[i] · i.
6. Pigeonhole: N objects in m boxes put at least ⌈N/m⌉ in some box.

**Costs.**

| Task | Time | Memory |
|---|---|---|
| C(n, k) exactly, multiplicative loop (n ≤ 61) | O(k) | O(1) |
| Pascal's triangle up to row N | O(N²) | O(N²) |
| Factorial and inverse factorial tables up to N | O(N + log MOD) | O(N) |
| One C(n, k) from the tables | O(1) | |
| Power b^e modulo a prime | O(log e) | O(1) |
| Sum of all stretch totals by contributions | O(n) | O(1) |
| Shortest stretch with sum divisible by n | O(n) | O(n) |

**Snippets.** `committee.contest.cpp` (`buildPascal`, `binom`: exact C(n, k) for n ≤ 66), `shuffles.contest.cpp` (`Comb`: factorials and inverse factorials modulo 10^9 + 7, with `C(n, k)` and `P(n, k)`), `doorcodes.contest.cpp` (`doorCodes`: running powers instead of `pow`), `stretch.contest.cpp` (prefix remainders with a `last` array).

**The three most common bugs.**
1. **Overflow before reduction.** In `a * b % MOD`, the multiplication happens first. For `MOD = 1,000,000,007`, reduce both factors and multiply in `long long`.
2. **Dividing remainders.** To divide by `b` modulo `m`, multiply by its inverse. That inverse exists exactly when `gcd(b, m) = 1`. For the factorial tables here, a prime `p > n` guarantees this for every factor.
3. **Counting some objects twice, or dividing when the overcount is not the same for everyone.** Check the formula against a brute force on every n from 0 to 6.

### Practice assignment · Five problems

Each task requires one complete C++20 program. These tasks check the decisions behind a count: splitting and complementing cases, distinguishing ordered roles from an unordered group, choosing non-adjacent positions modulo a prime, counting contributions, and using prefix remainders to find an interval.

Open `learn/work/CMB-01/Practice`, write your solution in `01.cpp` through `05.cpp`, and run `node check.mjs 01` from that folder. The checker uses the sample, boundary cases and a maximum-size case. Matching them gives evidence about your program; try a changed input of your own before moving on.

#### 01 · Matched badges

Read `t` (`1 ≤ t ≤ 10^5`). Each question contains four integers `A D lo hi` (`1 ≤ A`, `0 ≤ D`, `A + D ≤ 12`, `2 ≤ lo ≤ hi ≤ 10`). A badge is a string over A distinct letters and D distinct digits. Repeated symbols are allowed. Its length lies between lo and hi inclusive, the first and last symbols must be the **same letter**, and it must contain at least one digit somewhere. Print the number of valid strings for each question, as an exact integer.

**Sample input**

```input
3
2 1 2 4
1 2 3 3
2 0 2 5
```

**Sample output**

```output
12
2
0
```

The first question permits lengths two, three and four. At length two there are no middle symbols, so a valid badge cannot contain a digit. At length three and four, choose one letter for both ends, then count the middle strings containing a digit.

<details class="spoiler">
<summary>Hint for 01</summary>

Fix a length L. The two ends together give A choices. There are L − 2 free middle positions. Count all middle strings and subtract those made entirely of letters. Different lengths are disjoint cases. Avoid floating-point powers.

</details>

<details class="spoiler">
<summary>More tests for 01</summary>

**Only two positions.**

```input
1
3 5 2 2
```

```output
0
```

**Several allowed lengths.**

```input
1
1 1 3 5
```

```output
11
```

**No digits available.**

```input
1
4 0 2 10
```

```output
0
```

**Large alphabet and longer badges.**

```input
1
11 1 9 10
```

```output
2551641972
```

</details>

#### 02 · Panel with two roles

Read `t` (`1 ≤ t ≤ 10^5`). Each question gives `s j k` (`0 ≤ s, j`, `s + j ≤ 30`, `0 ≤ k ≤ 30`). From s senior and j junior club members, choose an unordered panel of exactly k distinct people, containing at least one from each group. Then name a chair and a reporter from the panel. These must be two different people. The chair and reporter are distinct roles. Print the exact number of different panels with their assigned roles. If no such choice exists, print zero.

**Sample input**

```input
3
3 2 3
2 1 2
0 5 3
```

**Sample output**

```output
54
4
0
```

For the second question, there are two possible panels containing one senior and one junior. Either member can be the chair, leaving the other as the reporter.

<details class="spoiler">
<summary>Hint for 02</summary>

First count the unordered groups with the required membership. When k is at least two, all-senior and all-junior groups are disjoint bad cases. After selecting a group, there are k choices for chair and k − 1 for reporter. Keep invalid binomial coefficients equal to zero.

</details>

<details class="spoiler">
<summary>More tests for 02</summary>

**Empty panel and too few roles.**

```input
2
0 0 0
1 1 1
```

```output
0
0
```

**Everyone chosen.**

```input
1
2 2 4
```

```output
12
```

**Too many members requested.**

```input
1
3 3 7
```

```output
0
```

**Large exact count.**

```input
1
15 15 15
```

```output
32574678780
```

</details>

#### 03 · Spaced sensors

Read `t` (`1 ≤ t ≤ 10^5`). Each line gives `n k` (`0 ≤ n ≤ 10^6`, `0 ≤ k ≤ n + 1`). A trail has n numbered locations in a row. Choose exactly k of them for identical sensors, with no two selected locations adjacent. Print the number of different selections modulo 1,000,000,007. Selecting no locations is allowed and has exactly one possible result.

**Sample input**

```input
4
5 2
3 2
4 3
0 0
```

**Sample output**

```output
6
1
0
1
```

For n = 3 and k = 2, the only choice is the first and third locations. For n = 4 and k = 3, there is no choice that leaves a gap between all selected locations.

<details class="spoiler">
<summary>Hint for 03</summary>

If the chosen positions in one-based indexing are x₁ &lt; x₂ &lt; … &lt; x_k, remove one reserved gap after every earlier sensor. Map them to y_i = x_i − (i − 1). The result is an ordinary k-subset of positions 1 through n − k + 1. Check whether there are enough positions and precompute factorials and inverse factorials for all questions.

</details>

<details class="spoiler">
<summary>More tests for 03</summary>

**Empty choice and tiny trails.**

```input
3
1 0
1 1
0 1
```

```output
1
1
0
```

**Exactly enough room versus one sensor too many.**

```input
2
10 5
10 6
```

```output
6
0
```

**Small and large k.**

```input
2
100 2
100 100
```

```output
4851
0
```

**A large binomial coefficient.**

```input
1
1000 20
```

```output
161561588
```

</details>

#### 04 · Weighted interval records

Read `n` (`1 ≤ n ≤ 2·10^5`) and n signed integers `a[i]` (`-10^9 ≤ a[i] ≤ 10^9`). For each non-empty consecutive interval from l to r, its record is its **length multiplied by its sum**. Print the sum of all interval records, modulo 1,000,000,007, as a non-negative remainder.

**Sample input**

```input
3
2 -1 4
```

**Sample output**

```output
28
```

The single-element intervals contribute 2, −1 and 4. Length-two intervals have sums 1 and 3, and each is multiplied by two. The full interval has sum 5, multiplied by three.

<details class="spoiler">
<summary>Hint for 04</summary>

Fix zero-based position i. It appears in (i + 1)(n − i) intervals. Across all choices of the left and right ends, the average interval length is (n + 1)/2: sum the right endpoints minus the left endpoints plus one. Multiply this total weight by a[i] and add over i. Perform the division by two using the modular inverse of 2, and reduce intermediate products.

</details>

<details class="spoiler">
<summary>More tests for 04</summary>

**One negative record.**

```input
1
-7
```

```output
1000000000
```

**All zero.**

```input
4
0 0 0 0
```

```output
0
```

**All one.**

```input
4
1 1 1 1
```

```output
50
```

**Values near the limit.**

```input
4
1000000000 -1000000000 1000000000 1000000000
```

```output
999999867
```

</details>

#### 05 · Longest balanced run

Read `n m` (`1 ≤ n, m ≤ 2·10^5`) and n integers `a[i]` (`-10^9 ≤ a[i] ≤ 10^9`). Find a non-empty consecutive interval whose sum is divisible by m. Print its one-based inclusive endpoints l and r. Choose the **longest** such interval, and among ties choose the smallest l. If none exists, print `-1`. When n ≥ m, you should be able to explain why failure is impossible.

**Sample input**

```input
5 4
2 -1 4 5 -3
```

**Sample output**

```output
2 4
```

Every candidate is determined by two prefix positions whose sums have equal remainders. Compare candidate lengths before deciding which endpoints to print.

<details class="spoiler">
<summary>Hint for 05</summary>

The shortest version in [[CMB-01.07]] remembers the latest prefix index per remainder. Change that choice for the longest version. Remember the empty prefix, keep the remainder non-negative, and think about why processing endpoints in increasing order handles the tie rule. If at least m array elements exist, there are more prefixes than remainder classes.

</details>

<details class="spoiler">
<summary>More tests for 05</summary>

**A genuinely impossible case.**

```input
1 3
1
```

```output
-1
```

**Modulus one.**

```input
1 1
12
```

```output
1 1
```

**Several possible intervals.**

```input
5 3
1 2 1 2 1
```

```output
1 4
```

**Negative running sums.**

```input
6 5
-2 7 -5 3 -3 1
```

```output
1 5
```

</details>

#### Where to return if you get stuck

For 01, use the sum and complement rules in [[CMB-01.01]]. For 02, revisit ordered choices in [[CMB-01.02]] and choosing groups in [[CMB-01.03]]. For 03, write the reversible position mapping before opening [[CMB-01.04]]. For 04, draw the contribution sheet from [[CMB-01.05]] and compare the exact and modular calculations in [[CMB-01.04]]. For 05, retrace the prefix-pair proof in [[CMB-01.07]]. Once you solve the five tasks, reconstruct the identities of [[CMB-01.06]] and explain why each formula counts the same collection in two ways.
