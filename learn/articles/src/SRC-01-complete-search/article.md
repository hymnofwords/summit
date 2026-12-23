## The 60-second version

**What is one candidate, and how many times should it appear?** Complete search generates candidates, tests them and keeps the best or counts the valid ones. For unordered pairs of distinct positions, use `i < j`. That produces exactly n(n − 1)/2 candidates. Multiply the count by the cost of checking each one before deciding whether the search fits.

- Name the four parts first: the **candidates**, the **test**, the **score**, and what to **keep** (a maximum, a counter, an early return, a list) ([[SRC-01.01]]).
- Start `best` with the first valid score. A separate `found` flag lets you distinguish an empty result from a genuine score of zero. Estimate the cost when every candidate needs a test ([[SRC-01.01]]).
- If the forward direction is easy, **turn the problem around**: try every input and compare with the wanted output ([[SRC-01.01]]).
- **Count first**: candidates `C` times the cost of one test `T`, against about 10⁸ steps per second ([[SRC-01.02]]).
- Pairs are about `n²/2`, triples about `n³/6`, subsets `2ⁿ`, orders `n!`. So `n ≤ 10` suggests orders, `n ≤ 20` subsets, a few hundred triples, a few thousand pairs ([[SRC-01.02]]).
- For pairs let `j` start at `i + 1`, and for triples `k` at `j + 1`. Loop over positions, not values, and add in `long long` ([[SRC-01.03]]).
- For subsets use recursion (take or leave, **undo** after the call) or a bitmask loop `0 … 2ⁿ − 1` with bit `i` for item `i` ([[SRC-01.04]]).
- **Prune** a branch only when no completion can succeed, and carry the running sum so the test is cheap ([[SRC-01.04]]).
- For orders use `next_permutation` on a **sorted** vector inside `do … while`, or recursion with a `used` array. Fix the first stop of a cycle ([[SRC-01.05]]).
- **Fix a parameter**: pick the one number that makes the rest easy, and try its values. Shrink the range by arguing that the best value is one of the input numbers ([[SRC-01.06]]).
- Write the slow version too, and compare it with the quick idea on small random inputs. A counterexample is the best clue you can get ([[SRC-01.07]]).

## Use this when

**You are on Ladder days 99 to 103.** Day 99: [[SRC-01.01]] and [[SRC-01.02]]. Day 100: [[SRC-01.03]]. Day 101: [[SRC-01.04]]. Day 102: [[SRC-01.05]]. Day 103 is a practice day: read [[SRC-01.06]] and [[SRC-01.07]], write your notes page in your own words, then use the four tasks below.

**The limits are small.** `n ≤ 10`, `n ≤ 20`, `n ≤ 300` or `n ≤ 2000` is a hint. Count the candidates for the method that the limit suggests: [[SRC-01.02]].

**The question is about a choice of some items.** Each item is in or out: [[SRC-01.04]].

**The question is about an order.** Visiting, seating, scheduling: [[SRC-01.05]].

**You can state the answer if you know one number.** Fix it and loop: [[SRC-01.06]].

**You have a clever idea and are not sure.** Check it against a brute force on small inputs: [[SRC-01.07]].

**Not this article:**
- Searching with heavy pruning, such as board puzzles: backtracking in a later article.
- Counting the number of ways with a table: dynamic programming, later.
- Estimating step counts in detail and constraint tables: [[CPX-01]].
- Building the random tester itself: [[CON-03]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **What is one candidate?** A value, a pair, a triple, a subset, an order, a parameter. If you cannot say it in one sentence, the loop cannot be written ([[SRC-01.01]]).
2. **How many candidates are there, and what does one test cost?** Multiply, and compare with 10⁸ ([[SRC-01.02]]).
3. **Is each candidate visited exactly once?** Check the loop bounds on `n = 3` by hand. `j = i + 1` for unordered pairs ([[SRC-01.03]]).
4. **Is the empty case right?** Does the empty subset count, and what is `best` when nothing is valid ([[SRC-01.01]], [[SRC-01.04]])?
5. **Is every change undone?** `pop_back` and `used[i] = false` after the recursive call ([[SRC-01.04]], [[SRC-01.05]]).
6. **Is** `next_permutation` **started from a sorted vector, in a** `do … while`**?** ([[SRC-01.05]])
7. **Is a prune or a candidate shortcut really safe?** Compare it with the plain search on small inputs ([[SRC-01.06]], [[SRC-01.07]]).
8. **Are the types big enough?** Sums of three values up to `10⁹` need `long long` ([[LNG-04.03]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| each unordered pair of positions | `for (i = 0; i < n; ++i) for (j = i + 1; j < n; ++j)` |
| each triple of positions | `for (k = j + 1; k < n; ++k)` as a third loop |
| all subsets by mask | `for (int mask = 0; mask < (1 << n); ++mask)` |
| is item `i` in the subset | `mask >> i & 1` |
| size of the subset | `std::popcount((unsigned)mask)` |
| all submasks of `mask` | `for (int s = mask; ; s = (s - 1) & mask) { … if (s == 0) break; }` |
| all subsets by recursion | take: `push_back`, call, `pop_back`; leave: call |
| all orders | `sort(v.begin(), v.end()); do { … } while (next_permutation(v.begin(), v.end()));` |
| fix the first stop of a cycle | permute `1 … n − 1` and keep `0` in front |
| the best so far | `best = max(best, score)` inside the `if (valid)` |
| a safe start for a minimum | `LLONG_MAX`, or a `found` flag |
| a block sum | `prefix[end + 1] - prefix[start]` |
| a 64-bit constant | `1LL << i` |

**Numbers to remember.** Pairs `n(n−1)/2`, triples `n(n−1)(n−2)/6`, subsets `2ⁿ` (2²⁰ ≈ 10⁶), orders `n!` (10! ≈ 3.6·10⁶, 11! ≈ 4·10⁷). About 10⁸ simple steps per second.

**The three most common mistakes.** A loop bound that visits a pair twice or pairs a position with itself. A missing undo in a recursive search. A test that is correct and a candidate count that is too big.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise triples (01), subsets (02), orders with rules (03), and a fixed parameter (04). Plan about an hour and a half for all four. For each, write the number of candidates and the cost of a test before you write the loop ([[SRC-01.02]]).

**Run your code locally.** Open `learn/work/SRC-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Three that make the target

Read `n` and `T` (`3 ≤ n ≤ 300`, `−3 · 10^9 ≤ T ≤ 3 · 10^9`), then `n` integers `a₁ … aₙ` with `|aᵢ| ≤ 10^9`. Count the triples of **different positions** `i < j < k` for which `aᵢ + aⱼ + aₖ = T`. Equal values at different positions are different items. Print the count.

**Sample input**

```input
5 6
1 1 4 2 3
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

Three nested loops with `j` starting at `i + 1` and `k` at `j + 1` visit each triple once. There are at most `300 · 299 · 298 / 6 ≈ 4.4 · 10⁶` of them, which is tiny, so no cleverness is needed. Read the numbers as `long long`, and add them as `long long` as well: three values near 10⁹ already pass what an `int` can hold. The answer can also be large, so keep the counter in `long long`. Check the sample by hand: the triples are `(1, 1, 4)` and two copies of `(1, 2, 3)`, one for each `1`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Equal values, different positions

```input
4 6
2 2 2 2
```

```output
4
```

**Test 2** — Sums beyond 32 bits

```input
3 3000000000
1000000000 1000000000 1000000000
```

```output
1
```

**Test 3** — Negative numbers

```input
5 -3
-1 -1 -1 0 1
```

```output
1
```

**Test 4** — No triple at all

```input
4 100
1 2 3 4
```

```output
0
```

</details>

#### 02 · Subset sums

Read `n` and `S` (`1 ≤ n ≤ 20`, `1 ≤ S ≤ 2 · 10^10`), then `n` positive integers, each at most `10^9`. Count the subsets of the **positions** whose values add up to exactly `S`. Equal values at different positions are different items. Print the count.

**Sample input**

```input
5 10
1 2 3 4 5
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

There are `2²⁰ ≈ 10⁶` subsets, so look at all of them: a bitmask loop with an inner loop over the items costs about `2 · 10⁷` steps, or a recursion that carries the sum costs `2²¹`. Keep the running sum in `long long`: twenty values of `10⁹` reach `2 · 10¹⁰`, far over an `int`. The test is an exact match, `sum == S`, not `sum <= S`. The full set of items is one of the subsets, so the loop must reach the largest mask, `2ⁿ − 1`. For the sample the three subsets are `{1, 4, 5}`, `{2, 3, 5}` and `{1, 2, 3, 4}`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The whole set is the only answer

```input
3 6
1 2 3
```

```output
1
```

**Test 2** — Sums beyond 32 bits

```input
3 3000000000
1000000000 1000000000 1000000000
```

```output
1
```

**Test 3** — Equal values are separate items

```input
4 2
1 1 1 1
```

```output
6
```

**Test 4** — No subset works

```input
3 100
5 6 7
```

```output
0
```

</details>

#### 03 · Delivery route

Read `n` (`2 ≤ n ≤ 9`), then an `n × n` matrix `d`, where `d[i][j]` (`1 ≤ d ≤ 1000` off the diagonal, and `0` on it) is the distance from stop `i` to stop `j`; it need not equal `d[j][i]`. Then read `m` (`0 ≤ m ≤ 100`) and `m` rules, each a pair `a b` with `a ≠ b`, meaning stop `a` must be visited **before** stop `b`. The driver starts at stop 1, visits every other stop exactly once, and does not return. Print the smallest total distance, or `-1` if no order obeys all the rules.

**Sample input**

```input
4
0 3 8 4
3 0 2 9
8 2 0 5
4 9 5 0
1
3 2
```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 03</summary>

Stop 1 is always first, so there are at most `8! = 40,320` orders of the other stops. Generate them with `next_permutation` on `2 … n`, or with recursion and a `used` array. For each order, write down the position of every stop, then check each rule as `position[a] < position[b]`; stop 1 has position 0. Add the distances of consecutive stops only, with no leg back to stop 1. Start the best value as `-1` (or a large number and convert at the end) so that *no valid order* prints `-1`. In the sample the rule `3 2` rules out the cheap order `1 2 3 4`, and the best valid order is `1 4 3 2` with length `4 + 5 + 2 = 11`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Rules that cannot both hold

```input
3
0 1 1
1 0 1
1 1 0
2
2 3
3 2
```

```output
-1
```

**Test 2** — The start is fixed at stop 1

```input
3
0 5 1
1 0 9
9 1 0
0
```

```output
2
```

**Test 3** — A rule that changes the best order

```input
3
0 10 1
1 0 1
1 1 0
1
3 2
```

```output
2
```

**Test 4** — Two stops and one rule

```input
2
0 7
1 0
1
1 2
```

```output
7
```

</details>

#### 04 · Ticket price

Read `n` (`1 ≤ n ≤ 2 · 10^5`), then `n` customer values (`1 ≤ value ≤ 10^9`). You set **one price** `p` (a whole number). A customer buys if `value ≥ p`, and then pays `p`. Print two numbers: the largest total money you can earn, and the **smallest** price that earns it.

**Sample input**

```input
5
4 9 4 2 7
```

**Sample output**

```output
16 4
```

<details class="spoiler">
<summary>Hint for 04</summary>

The price is the parameter to fix. Trying every whole price up to 10⁹ is too slow, but the best price is always one of the customer values: raising a price that is between two values keeps the same buyers and earns more from each. Sort the values. For the value at position `i` in sorted order, the customers who buy are those at position `i` and later, so there are `n − i` of them. Try each distinct value once, take `value · (n − i)` with `long long` (it can reach `2 · 10¹⁴`), and update only on a **strictly** larger total, going upward through the values, so that ties keep the smaller price. Skip a value equal to the previous one, since its first copy already counts every buyer.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Tied totals: the smallest price wins

```input
3
6 3 2
```

```output
6 2
```

**Test 2** — A cheap price with many buyers ties

```input
5
1 1 1 1 5
```

```output
5 1
```

**Test 3** — Everyone pays exactly the price

```input
3
5 5 5
```

```output
15 5
```

**Test 4** — Large values

```input
4
1000000000 1000000000 1000000000 1000000000
```

```output
4000000000 1000000000
```

</details>
