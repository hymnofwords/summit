---
id: DP-09.01
title: "When the best split point only moves one way"
level: L6
hard: true
prereqs: [DS-09]
cues: ["best split point only moves one way", "monotone argmin", "opt is non-decreasing", "split array into k blocks", "layered partition DP", "restrict the scan"]
---

> [!story] The road gang
> A road gang must divide a long stretch of road into two shifts. The first shift takes the first few pieces, the second shift takes the rest, and each shift is tired in proportion to the square of its total work.
>
> The foreman finds the best place to change shift for the first four pieces of road. Then two more pieces are added to the job. Should the foreman look for the change-over point all over again, or can it only have moved in one direction?

Many dynamic programs choose a split point by trying all of them. When the best split point never moves backwards as the problem grows, most of those tries are wasted, and this whole article is about not making them.

### The picture: a marker that only walks forwards

> [!picture] A marker on the road
> As the road grows, the change-over marker stays where it is or moves on. It never walks back.
>
> | On the road | In the program |
> |---|---|
> | pieces of road | values `a` |
> | the first `i` pieces | a prefix |
> | the change-over marker | the best cut `j` |
> | a longer road | a larger `i` |
> | the marker never walking back | `opt[i] <= opt[i+1]` |

![For longer prefixes the best last cut never moves left.](img/split.svg)

### The idea in plain words

**Name the best cut.** For each prefix `i`, call `opt[i]` the smallest cut `j` that gives the cheapest result.

**If** `opt` **never decreases,** then when looking for `opt[i]` there is no point trying cuts below `opt[i-1]`. The next two lessons turn that single fact into two different speed-ups. This lesson is about the fact itself: what it says, why it holds here, and how to check it before trusting it.

### A tiny example by hand

Values `4, 1, 1, 3, 2, 3`, to be cut into two blocks, each costing the square of its sum.

> [!pause] Before the table: predict
> For the whole array of six values, after which value is the best cut?

{{trace: DP-09/split.trace.md}}

Reading the last column from the top: 1, 1, 1, 2, 3. It climbs and never falls. The answer for the whole array is 100, from the blocks `4, 1, 1` with sum 6 and `3, 2, 3` with sum 8.

### The precise version

Let `P` be the prefix sums, so block `j+1 .. i` has sum `P_i - P_j`. With `t` blocks,

`dp[t][i] = min over j of dp[t-1][j] + (P_i - P_j)^2`, where `t-1 <= j < i`.

Define `opt[t][i]` as the smallest `j` that attains the minimum. The claim is `opt[t][i] <= opt[t][i+1]` whenever the values are not negative. The code below keeps one layer at a time and starts each scan at the previous best cut.

{{code: DP-09/split.teach.cpp region=solve}}

Rules to remember:

1. **Values must not be negative** for this cost; otherwise the claim can fail.
2. **Take the smallest best cut** on ties, by using a strict `<` while scanning upwards.
3. **The claim is inside one layer:** it compares `opt[t][i]` with `opt[t][i+1]`, not different block counts.
4. **Restricting the scan does not improve the worst case** by itself; it prepares the ground for methods that do.

### Why it works

**In one breath.** Moving the right end further right makes a long last block grow in cost faster than a short one, so the better choice can only shift towards the shorter block, that is, towards a larger cut.

**In more detail.** Take two cuts `x < y` and two ends `i < i'`, with `y < i`. Because `P` never decreases, the squares satisfy

`(P_i - P_x)^2 + (P_i' - P_y)^2 <= (P_i' - P_x)^2 + (P_i - P_y)^2`,

since the difference of the two sides is `2 (P_y - P_x)(P_i' - P_i)`, which is not negative. Add `dp[t-1][x] + dp[t-1][y]` to both sides and rearrange:

`V(y, i') - V(x, i') <= V(y, i) - V(x, i)`,

where `V(j, i)` is the total cost of choosing cut `j` for end `i`. So if the later cut `y` was strictly better than `x` at `i`, the right side is negative, the left side is negative too, and `y` is still strictly better at `i'`. The smallest best cut therefore cannot fall.

**Check on the tiny example.** In the table, cut 2 beats cut 1 first at five values, and it stays better at six: `106 < 116`. ✓

### What it costs

The restricted scan is still `O(k n^2)` in the worst case: if every best cut is the first one, each scan runs over everything. In typical data the cuts advance and the work falls a good deal, but a judge will not rely on typical data.

| method | time for `k` layers | needs |
|:---|:---|:---|
| try every cut | `O(k n^2)` | nothing |
| start at the previous best | `O(k n^2)` worst, often faster | monotone cuts |
| divide and conquer | `O(k n log n)` | monotone cuts |
| Knuth, for intervals | `O(n^2)` | a two-sided bound |

### Example problem E1: two shifts and more

> **Problem.** Split `n` non-negative values, in order, into exactly `k` blocks. A block costs the square of its sum. Print the smallest total.
>
> Limits: `n <= 10` in the tests; values up to 1000.
>
> Example: values `1 2 3 4` in four blocks cost `1 + 4 + 9 + 16 = 30`.

**Plan.** One layer per block count; scan from the previous best cut.

**Testing.** The program was compared with trying every way of placing `k-1` cuts, on random small arrays with many zeros and many repeated values.

**Contest version.**

{{code: DP-09/split.contest.cpp region=snippet}}

### Watching a claim fail

Allow negative values and the claim breaks. Take values `1, 1, 2, -1` in two blocks. For the first three values the two cuts cost `1 + 9 = 10` and `4 + 4 = 8`, so the best cut is after the second value. For all four values the three cuts cost `1 + 4 = 5`, `4 + 1 = 5` and `16 + 1 = 17`, so the smallest best cut is after the **first** value. It moved backwards, and a scan that started at the previous best cut would never look there.

The lesson is not these particular numbers. It is that **the proof used** `P` **never decreasing,** and without that step the inequality has the wrong sign. A later negative value can shrink a long block and make an early cut attractive again.

### How to test the claim before using it

When you meet a new cost, do this before writing any clever code.

1. Write the plain quadratic recurrence.
2. Record `opt` for every state, taking the smallest on ties.
3. Generate thousands of small random inputs inside the problem's limits.
4. Assert `opt[i] <= opt[i+1]` in every layer.

If the assertion ever fires, stop: neither divide and conquer nor Knuth applies as it stands. If it survives a few thousand tests with values chosen near the limits, with zeros and repeats, you have good evidence, which you can then turn into a proof using the fourth lesson.

> [!pause] Predict before reading on
> If all values are zero, where is the best cut for every prefix?

<details class="answer">
<summary>Then check</summary>

Every cut costs zero, so the smallest legal cut is chosen each time. The sequence is constant, which counts as never decreasing.

</details>

### Why ties need care

Suppose two cuts give the same total. If the program sometimes keeps the larger one and sometimes the smaller one, the recorded sequence can go down even though a monotone choice exists. A later search window then starts past the true answer. Always pick the same end, and pick the smaller cut when scanning upwards with `<`.

### A second way to see it

Draw, for each cut `j`, the cost `V(j, i)` as a function of the end `i`. The inequality says that as `i` grows, the curve of a later cut rises more slowly than the curve of an earlier cut. Once a later cut drops below an earlier one, it stays below. That is the same picture as lines of different slopes in the convex hull trick, without requiring the curves to be straight.

### When the number of blocks changes

There is a second monotonicity that sometimes holds: `opt[t][i] <= opt[t+1][i]`, more blocks push the last cut to the right. Together with the first it gives a two-sided window `opt[t-1][i] <= opt[t][i] <= opt[t][i+1]`, which is the Knuth idea applied to layers. It needs its own proof, which follows from the same quadrangle condition studied in the fourth lesson.

The experiment on paper costs ten minutes. A wrong assumption about the cuts costs the whole evening.

Keep the test program in a safe place, because the next three sections of this topic use it again.

### Where the picture breaks

> [!picture] Where the marker does walk back
> The picture assumes each new piece of road can only push the change-over onwards.
>
> | The picture says | What to remember |
> |---|---|
> | the marker never walks back | only under a condition on the cost |
> | more road means more work | negative values break this |
> | one best marker | ties give several; choose consistently |
> | walking forwards saves time | only a better search strategy saves the worst case |

### Mistakes and misconceptions

> [!watch] Assuming moving cuts for every cost
> Let a block cost its largest value, and take `2 2 1 2` in two blocks. The smallest best cuts for the prefixes of length 2, 3 and 4 are 1, 2, 1: the cut goes back. The property belongs to the cost, not to the problem type. Test it on small arrays first.

> [!watch] Comparing cuts of different layers
> The best cut for two blocks and the one for three blocks of the same prefix may lie far apart. The rule here says only: within **one** layer, a longer prefix does not cut earlier. Keep `opt` for the present layer and start it anew for the next.

> [!watch] Breaking ties in both ways
> If two cuts cost the same, `<=` records the later one. For the next prefix the smaller one may be the only good one, and you start too far to the right. Decide on the smallest best cut, with `<`, and keep to it everywhere.

> [!watch] Negative values under a squared sum
> For `-1 -2 -2 2` the best cut of the first three values is after two, and for all four after one. The proof uses prefix sums that never fall. With negative numbers they do, and the shortened search misses the best cut.

> [!watch] Testing only sorted arrays
> `1 2 3 4 5` behaves well for almost every cost. The counterexample for "largest value" was `2 2 1 2`, with a dip. Try **all** arrays of length up to 5 with values from 1 to 4. That takes a second and finds nearly everything.

> [!watch] Believing that the shortened scan is linear
> Starting at `opt[i-1]` saves work, but the scan still runs up to `i`. If the best cut stays near the start, each prefix scans almost everything, and the layer costs `n²/2` steps. The next two lessons bound the search from **both** sides.

> [!watch] Starting the scan too early
> For three blocks the last cut cannot come after one value, since two blocks need two values. The entry there is infinite or, worse, 0 from an old run. Start at `t - 1`, and fill impossible entries with infinity.

### Check yourself

**1. Predict.** For values `2, 2, 2, 2` in two blocks, where is the best cut of the whole array?

<details class="answer">
<summary>Balance</summary>

After the second value: `16 + 16 = 32`. A cut after one value would cost `4 + 36 = 40`.

</details>

**2. True or false.** If `opt` is non-decreasing then the dp values are non-decreasing too.

<details class="answer">
<summary>Two different things</summary>

They are separate facts; here the dp values do increase, but monotone cuts do not imply it in general.

</details>

**3. Find the bug.** `for j from opt[i-1] + 1`.

<details class="answer">
<summary>Same cut</summary>

The last best cut may be the best one again. Start at `opt[i-1]`, not one after it.

</details>

**4. What changes if....** blocks may be empty?

<details class="answer">
<summary>Start of range</summary>

The range of cuts now includes `j = i`, and the lower limit becomes 0, because an empty block costs nothing.

</details>

**5. Compute by hand.** Cost of `4, 1, 1 | 3, 2, 3`.

<details class="answer">
<summary>Squares</summary>

`36 + 64 = 100`.

</details>

**6. Explain it back.** Why must the later cut, once better, stay better?

<details class="answer">
<summary>Difference</summary>

The gap between its cost and the earlier one can only shrink or become more negative as the end moves right.

</details>

**7. Spot the condition.** Which property of `P` did the proof use?

<details class="answer">
<summary>Order</summary>

That it never falls. This is why the values must be 0 or more: a negative one would make the sums go down.

</details>

### Change one thing

Make each block cost its sum, not its square. Predict what happens to `opt`. Every split then costs the same total, so all cuts tie and the smallest one is always chosen. The claim is true, and the problem needs no speed-up at all.

### Variants and extensions

- **Cost by the largest value** in a block, with its own monotonicity check.
- **Weighted blocks,** where the cost multiplies a sum by a length.
- **A limit on block length,** which adds a moving lower bound.
- **Circles.** Write the array twice in a row. An arc is then an interval of length up to `n`.

### What to practise next

- Add an `opt` table and an assertion to an old partition solution.
- Try to break monotonicity with negative values.
- Continue with divide and conquer.

### Quick recap

- `opt` is the smallest best cut.
- With non-negative values and squared sums it never decreases.
- Prove it or test it before using it.
- The next two lessons turn it into speed.
