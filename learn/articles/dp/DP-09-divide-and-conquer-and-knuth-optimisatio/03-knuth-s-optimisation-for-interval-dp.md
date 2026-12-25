---
id: DP-09.03
title: "Knuth's optimisation for interval DP"
level: L6
hard: true
prereqs: [DP-09.02]
cues: ["Knuth's optimisation", "interval DP O(n^3) to O(n^2)", "opt between neighbours", "merging adjacent piles", "optimal binary search tree", "two-sided split bound"]
---

> [!story] The hay stacks
> A farmer has a row of hay stacks and may only combine two that stand next to each other. Combining them costs as much effort as the size of the new stack. In what order should they be joined to leave one stack with the least total effort?
>
> The farmer checks every possible last join for every stretch of the row. For a row of a few thousand stacks that is billions of checks. Yet the best last join of a stretch is always found close to the best joins of the two stretches just shorter than it.

Interval dynamic programs try every split of every interval, which is cubic. When the best split is squeezed between the best splits of two smaller intervals, the total work falls to quadratic with a change of two loop limits.

### The picture: squeezed between neighbours

> [!picture] A fence on both sides
> To cut a stretch of the row, look only between the cut used when its right end is removed and the cut used when its left end is removed.
>
> | In the field | In the table |
> |---|---|
> | a stretch of stacks | interval `i .. j` |
> | the last join | split `k` |
> | the stretch without its last stack | `opt[i][j-1]`, the left fence |
> | the stretch without its first stack | `opt[i+1][j]`, the right fence |
> | effort to join | `w(i, j)`, the total size |

![The best split of an interval lies between those of the two intervals one shorter.](img/knuth.svg)

### The idea in plain words

**Keep the best split of every interval.** When computing interval `i .. j`, the two shorter intervals `i .. j-1` and `i+1 .. j` are already done. Try only the splits from the first one's best split to the second one's best split.

**The bound is two-sided,** unlike the layered methods, and it needs no recursion.

### A tiny example by hand

Piles `4, 2, 3, 5`, positions counted from 0.

> [!pause] Before the table: predict
> For the whole row, which splits need to be tried?

{{trace: DP-09/knuth.trace.md}}

The last row tries splits 0 to 2 and picks split 1: join `4, 2` and `3, 5` first, then the two results. The total is 28.

### The precise version

`dp[i][j] = min over i <= k < j of dp[i][k] + dp[k+1][j] + w(i, j)`, with `dp[i][i] = 0`. Here `w(i, j)` is the sum of the piles `i .. j`.

**Knuth's bound:** `opt[i][j-1] <= opt[i][j] <= opt[i+1][j]`.

It holds when `w` satisfies the quadrangle inequality and never decreases as the interval grows. Sums of non-negative numbers satisfy both. The base of the recursion is `opt[i][i] = i`.

{{code: DP-09/knuth.teach.cpp region=solve}}

Rules to remember:

1. **Fill intervals by increasing length.**
2. **Set** `opt[i][i] = i` before the loops.
3. **Cap the right fence at** `j - 1`**,** because a split at `j` leaves an empty part.
4. **Keep the leftmost best split** with a strict `<`.
5. **Check both conditions** on `w`; a sum with negative numbers is not monotone.

### Why it works

**In one breath.** Each interval scans only the gap between two neighbouring best splits, and these gaps add up like a telescope to a linear amount for every length.

**In more detail.** **The bound.** The proof has two steps. First, if `w` satisfies the quadrangle inequality and is monotone on nested intervals, then `dp` satisfies the quadrangle inequality too, by induction on the length, exchanging the splits of two overlapping intervals. Second, once `dp` satisfies it, a split that is better for a shorter interval stays better when the right end moves out, which is the same exchange argument as in the first lesson; this gives the left fence. Reflecting the row gives the right fence.

**The count.** For a fixed length `L`, the work is the sum over `i` of `opt[i+1][i+L-1] - opt[i][i+L-2] + 1`. The terms telescope: almost everything cancels, leaving at most `n` plus the number of intervals. So one length costs `O(n)`, and all lengths cost `O(n^2)`.

**Check on the tiny example.** For `0 .. 3` the fences are `opt[0][2] = 0` and `opt[1][3] = 2`, and the best split 1 lies between. ✓

### What it costs

`O(n^2)` time and `O(n^2)` memory. For `n = 3000` that is about nine million cells in each of two tables, a little over 100 MB with 64-bit values and 32-bit splits. The cubic version would need about `4.5 * 10^9` inner steps.

| `n` | cubic | Knuth |
|---:|---:|---:|
| 200 | 1.3·10^6 | 4·10^4 |
| 3,000 | 4.5·10^9 | 9·10^6 |
| 5,000 | 2·10^10 | 2.5·10^7 |

### Example problem E1: merging piles

> **Problem.** Given `n` piles in a row, repeatedly merge two neighbours; a merge costs the size of the new pile. Print the smallest total cost.
>
> Limits: `n <= 8` in the tests; sizes up to `10^9`.
>
> Example: two piles `3 4` cost 7.

**Plan.** Interval DP with the two fences.

**Testing.** The program was compared with a search over every order of merging on random short rows, including rows of zeros.

**Contest version.**

{{code: DP-09/knuth.contest.cpp region=snippet}}

### The whole table by hand

| interval | candidates | chosen |
|:---:|:---|:---:|
| 0 to 1 | split 0: `0 + 0 + 6` | 6 |
| 1 to 2 | split 1: `0 + 0 + 5` | 5 |
| 2 to 3 | split 2: `0 + 0 + 8` | 8 |
| 0 to 2 | split 0: `0 + 5 + 9 = 14`; split 1: `6 + 0 + 9 = 15` | 14 |
| 1 to 3 | split 1: `0 + 8 + 10 = 18`; split 2: `5 + 0 + 10 = 15` | 15 |
| 0 to 3 | split 0: `0 + 15 + 14 = 29`; split 1: `6 + 8 + 14 = 28`; split 2: `14 + 0 + 14 = 28` | 28 |

Splits 1 and 2 tie at 28, and the leftmost is kept. That choice keeps the recorded splits consistent for larger intervals.

> [!pause] Predict before reading on
> If the piles are all equal, where do you expect the splits to fall?

<details class="answer">
<summary>Then check</summary>

Near the middle. Balanced merging keeps every pile small for as long as possible.

</details>

### Where else it appears

**Optimal binary search trees.** Keys in order have access frequencies; choose the root of each interval. The recurrence is `dp[i][j] = min over r of dp[i][r-1] + dp[r+1][j] + w(i, j)`, with `w` the total frequency. The fences are the roots of the two shorter intervals.

**Cutting a rod or a log** at given marks, where each cut costs the current length, is the same recurrence read backwards.

**Splitting into** `k` **groups** in layers: here the fences are `opt[t-1][i]` below and `opt[t][i+1]` above, so positions must be computed from large `i` to small within each layer.

### What it does not speed up

Merging piles that need **not** be neighbours is Huffman coding, solved greedily with a priority queue, far faster. Interval problems whose cost depends on the split point itself, such as multiplying a chain of matrices where the cost is `p_i * p_k * p_j`, do not satisfy the conditions: the split appears in the cost, and Knuth gives wrong answers there.

### Testing

Keep the cubic loop and change only the two limits. Compare the two answers and the two split tables on thousands of small random inputs. A single disagreement means the conditions do not hold.

### The index trap

Half-open intervals `[i, j)` change the fences to `opt[i][j-1]` and `opt[i+1][j]` with the same meaning, but the base case and the cap move by one. Choose one convention and keep it through the whole function.

### Worked example: the best search tree

Four keys in sorted order are looked up 3, 1, 4 and 2 times. A search tree shall make the total number of comparisons as small as possible. A key at the root costs one comparison per look-up, a key below it two, and so on.

For an interval, choose a root `r`. All keys of the interval go one level deeper, so the cost is

`c[i][j] = min over r of c[i][r-1] + c[r+1][j] + (sum of the look-ups from i to j)`.

| interval | candidates for the root | best | root |
|:---:|:---|:---:|:---:|
| 0 to 1 | 5, 7 | 5 | 0 |
| 1 to 2 | 9, 6 | 6 | 2 |
| 2 to 3 | 8, 10 | 8 | 2 |
| 0 to 2 | 14, 15, 13 | 13 | 2 |
| 1 to 3 | 15, 10, 13 | 10 | 2 |
| 0 to 3 | 20, 21, 17, 23 | 17 | 2 |

Now with the fences. For `0 to 3` the roots of `0 to 2` and `1 to 3` are both 2. So **one** candidate is enough instead of four, and it gives `5 + 2 + 10 = 17`. ✓

Check by hand: root key 2 (4 look-ups, 1 comparison each), below it key 0 on the left and key 3 on the right (3 and 2 look-ups, 2 comparisons), and key 1 below key 0 (1 look-up, 3 comparisons): `4 + 6 + 4 + 3 = 17`. ✓

Notice that the most frequent key became the root here. That is **not** a rule. With the look-ups `3, 2, 2` the first key is the most frequent. As the root it gives `3 + 4 + 6 = 13`. The middle key as the root gives `2 + 6 + 4 = 12`.

### Why does the total stay quadratic?

For intervals of one length `L`, the windows are `opt[i][j-1] .. opt[i+1][j]`. Write them down one after the other: the end of the window for `i` is the start of the window for `i + 1`. So the windows form a chain from left to right. Their lengths add up to at most `n` plus one per interval, about `2n`. There are `n` lengths, so about `2n²` in total.

For `n = 5,000` this gives 50 million steps in place of 20 billion. Memory becomes the limit then: two tables with 25 million entries each. Store `opt` as `short`: that saves half of the second one.

### Worked example: piles in a circle

If the piles stand in a circle, every merge order leaves one gap between two neighbours that is never merged across. So write the row twice, `4, 2, 3, 5, 4, 2, 3, 5`, fill the table for intervals up to length 4, and take the best of the four intervals of that length. In this example all four starting points give 28.

The table has twice the side but only the lower half of the lengths is needed. The fences stay valid, because the doubled row is an ordinary row of piles.

### Where the picture breaks

> [!picture] Where the fences fail
> The fences exist only for costs of the right shape.
>
> | The picture says | What to remember |
> |---|---|
> | the best cut is near the neighbours' | only under the two conditions on `w` |
> | any two stacks may join | only neighbours here |
> | the effort is the total size | costs that depend on the split break it |
> | faster means better | for tiny `n` the cubic code is simpler and safe |

### Mistakes and misconceptions

> [!watch] Using it for matrix chains
> For the sizes 4, 5, 3, 3, 2 the shortened search gives 102, but 88 is possible. The price of a split there depends on **where** you split, and the fences do not hold. The method needs a price that depends only on the ends of the interval.

> [!watch] Not setting `opt[i][i]`
> An interval of length 2 looks at `opt[i][i]` and `opt[i+1][i+1]`. If they are 0, the search for the interval 5 to 6 starts at split 0, outside of it, and adds costs that make no sense. Set `opt[i][i] = i` first.

> [!watch] Looping over the start on the outside
> For the interval 0 to 3 you need 1 to 3. If `i` runs from 0 upwards on the outside, row 1 is still empty. Loop over the **length** on the outside, from short to long, or let `i` run downwards.

> [!watch] Not stopping at `j - 1`
> For length 2 the right fence is `opt[j][j] = j`. A split at `j` leaves the right part empty, and `cost[j+1][j]` is read, a cell that means nothing. Take the smaller of the fence and `j - 1`.

> [!watch] Negative weights
> For the piles -2, -3, 0, -3 the best total is -18, but the shortened search finds -16. With negative numbers a longer interval can weigh less than a shorter one inside it, and the proof breaks. Test that all weights are 0 or more.

> [!watch] Totals in `int`
> A thousand piles of 10^9 are merged in at least ten rounds, and each round moves 10^12. The total is near 10^13, thousands of times more than an `int` holds. Use `long long` for costs, sums and infinity.

> [!watch] Forgetting the memory
> For `n = 10^4` each table has 10^8 cells. The costs in 8 bytes and the splits in 4 take 1.2 GB. The time, about 10^8 steps, would be fine. The method is for `n` up to about 5,000. For merging piles alone, there is a faster special algorithm.

### Check yourself

**1. Predict.** Cost of merging `1, 1, 1, 1`?

<details class="answer">
<summary>Pairs first</summary>

`2 + 2 + 4 = 8`: two pairs first, then the two results.

</details>

**2. True or false.** The bound is one-sided, like divide and conquer.

<details class="answer">
<summary>Two fences</summary>

False: it has both a lower and an upper limit.

</details>

**3. Find the bug.** `for k in opt[i][j-1] .. opt[i+1][j]` with no cap.

<details class="answer">
<summary>Empty part</summary>

At length 2 it allows `k = j`, and the right part is empty. Cap it at `j - 1`.

</details>

**4. What changes if....** the piles form a circle?

<details class="answer">
<summary>Double</summary>

Write the array twice in a row, and take the best interval of length `n`. Each way of cutting the circle open is one of them.

</details>

**5. Compute by hand.** Split 1 for piles `4, 2, 3, 5`.

<details class="answer">
<summary>Add</summary>

`6 + 8 + 14 = 28`: join 4 and 2, join 3 and 5, then both.

</details>

**6. Explain it back.** Why is the total `O(n^2)` and not `O(n^3)`?

<details class="answer">
<summary>Telescope</summary>

For each length the scanned ranges add up to about `n`.

</details>

**7. Spot the condition.** Which property do matrix chain costs lack?

<details class="answer">
<summary>Split term</summary>

The cost depends on the split point too, through the product of three sizes. Knuth's method needs a cost that belongs to the interval alone.

</details>

### Change one thing

Each merge now costs the size of the larger of the two piles. Predict whether Knuth still applies. The cost then depends on the split, so the standard conditions do not cover it; test against the cubic version, and expect counterexamples.

### Variants and extensions

- **A fixed number of parts.** Then the best split lies between those of `dp[k − 1][i]` and `dp[k][i + 1]`. All layers together cost about `n² + nk`.
- **Search trees.** Knuth found the method for optimal binary search trees ([[DP-03.06]]).
- **Garsia-Wachs** as a still faster method for merging neighbours.
- **Circles.** Double the row. The fences still work, because each arc is a normal interval.

### What to practise next

- Fill the table for `2, 7, 1, 1` by hand.
- Add the fences to a cubic solution and compare.
- Continue with the quadrangle inequality.

### Quick recap

- Fences: `opt[i][j-1]` and `opt[i+1][j]`.
- Needs the quadrangle inequality and monotone `w`.
- `O(n^2)` by telescoping.
- Verify against the cubic code.
