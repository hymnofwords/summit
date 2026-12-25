---
id: DP-11.02
title: "Divide-and-conquer optimisation and the Aliens trick on hard DPs"
level: L8
hard: true
prereqs: [DP-11.01]
cues: ["divide and conquer optimisation", "aliens trick", "WQS binary search", "Lagrangian relaxation", "split into k blocks", "monotone optimum", "quadrangle inequality"]
---

> [!story] Cutting the film reel
> An archivist must cut a long reel into exactly `k` boxes, in order. A box costs the square of the total minutes it holds, so the boxes should be balanced. The obvious table has a row for every number of boxes and tries every cut point: for a hundred thousand scenes this is far too slow.
>
> There are two escapes. One notices that the best cut point only moves to the right as the reel grows. The other stops counting boxes at all, charges a fee per box, and tunes the fee until the right number of boxes comes out.

**Divide and conquer optimisation** speeds up each layer of a partition DP when the best split is monotone. The **Aliens trick** (also called WQS binary search) removes the dimension that counts blocks when the answer is convex in that count.

### Part 1: divide and conquer optimisation

Compute one layer at a time. For the layer with `g` blocks, `dp[i]` is the best of `prev[j] + (p[i]-p[j])^2`.

### The picture: halving the search

> [!picture] Halving the search
> Solve the middle row first; it splits both the rows and the candidate cuts.
>
> | In the picture | In the program |
> |---|---|
> | the middle scene | `mid` |
> | its best cut | `best` |
> | left half | rows below `mid`, cuts up to `best` |
> | right half | rows above `mid`, cuts from `best` |
> | no cut ever tried twice per level | `O(n)` work per level |

![Solving the middle first narrows both halves.](img/dnc.svg)

### The idea in plain words (divide and conquer)

Let `opt(i)` be the best cut for prefix `i`. If `opt` never decreases, then knowing `opt(mid)` bounds the search for every other row. Recursing on halves gives `log n` levels, each doing about `n` work.

### A tiny example by hand (divide and conquer)

Values `4 1 3 2`, two blocks.

> [!pause] Predict before the table: divide and conquer
> Where is the best cut for the prefix of length 4?

<details class="answer">
<summary>Then check</summary>

After the second element: `(4+1)^2 + (3+2)^2 = 50`.

</details>

{{trace: DP-11/dnc.trace.md}}

The best cuts for lengths 2, 3, 4 are 1, 1, 2: they never move left.

### The precise version (divide and conquer)

`solve(lo, hi, optLo, optHi)` handles rows `lo..hi` knowing their cuts lie in `optLo..optHi`. It scans that range for the middle row, then recurses with the range split at the winner.

{{code: DP-11/dnc.teach.cpp region=solve}}

Rules to remember:

1. **Verify monotonicity** before trusting it.
2. **Use the previous layer only.**
3. **Keep the scan range below mid.**
4. **Infinity must not overflow when added.**

### Why it works (divide and conquer)

**In one breath.** A monotone best cut lets the answer for one row limit the answers for all others.

**In more detail.** Each call scans at most `optHi - optLo + 1` candidates. At one depth of the recursion, the candidate ranges of the different calls overlap only at their ends, so their total length is at most `n` plus the number of calls. There are about `log n` depths. Monotonicity itself follows from the quadrangle inequality: if cut `j` beats a smaller cut `j0` for row `i`, then it also beats it for every later row.

**Check on the tiny example.** For 4 1 3 2 the middle row picks cut 1, and the right half then starts its scan at 1. ✓

### What it costs (divide and conquer)

`O(k n log n)` time and `O(n)` memory for the values. Recovering the cuts needs `O(kn)` memory or a second divide and conquer.

### Example problem E1: balanced boxes

> **Problem.** Split an array of non-negative values into exactly `k` blocks to minimise the sum of squared block sums.
>
> Limits: `n ≤ 10^5`, small `k`; `n ≤ 12` in the tests.
>
> Example: `k = 1` gives the square of the total.

**Plan.** Layered DP with the recursive scan.

**Testing.** Compared with the cubic table.

**Contest version.**

{{code: DP-11/dnc.contest.cpp region=snippet}}

### Why negative values break it

With negative numbers the prefix sums are not monotone and the quadrangle inequality can fail. The code would still run and print something plausible. Check the statement: "non-negative" is part of the algorithm.

### Cost that must be maintained

Sometimes `cost(j, i)` cannot be computed in constant time, for example the number of equal pairs inside a segment. Keep a window with two pointers and move it to the requested ends; the recursion visits ranges in an order that keeps the total movement `O(n log n)` per layer.

### Knuth optimisation

For interval DPs, `opt[l][r-1] ≤ opt[l][r] ≤ opt[l+1][r]` gives `O(n^2)` from `O(n^3)`. It is a cousin of the same monotonicity.

### Part 2: the Aliens trick

Forget `k`. Charge a fee `λ` for every block and find the cheapest split with any number of blocks.

### The picture: pricing the boxes

> [!picture] Pricing the boxes
> Raise the price of a box until the archivist buys exactly as many as wanted.
>
> | In the picture | In the program |
> |---|---|
> | price per box | the fee `λ` |
> | cheapest plan | penalised DP |
> | number of boxes bought | the block count of the optimum |
> | higher price | fewer boxes |
> | refund | subtract `λ k` at the end |

![A fee per block tilts the convex cost until the wanted count is lowest.](img/aliens.svg)

### The idea in plain words (Aliens trick)

If `f(k)` is the best cost with `k` blocks and it is convex, then for a suitable slope `λ` the point `k` is a minimiser of `f(k) + λ k`. Binary search for that slope.

### A tiny example by hand (Aliens trick)

Values `4 1 3 2`: `f = 100, 50, 36, 30` for one to four blocks.

> [!pause] Predict before the table: Aliens trick
> For which fee range is two blocks the best?

<details class="answer">
<summary>Then check</summary>

Between the savings 14 and 50: then a second block pays and a third does not.

</details>

{{trace: DP-11/aliens.trace.md}}

The savings 50, 14, 6 shrink: that is convexity.

### The precise version (Aliens trick)

Run the penalised DP returning the pair (cost, fewest blocks). Search the smallest integer `λ` whose block count is at most `k`. The answer is `value(λ) - λ k`, even when the count returned is below `k`, because all counts on a flat piece of the same slope share that line.

{{code: DP-11/aliens.teach.cpp region=solve}}

Rules to remember:

1. **Convexity is required**; test it.
2. **Break ties consistently** (here fewest blocks).
3. **Subtract** `λ k`**, not** `λ` **times the count found.**
4. **Integer costs allow integer fees.**

### Why it works (Aliens trick)

**In one breath.** A convex sequence is touched by a line of every slope, so choosing the slope chooses the point.

**In more detail.** For convex `f`, the savings `f(k-1) - f(k)` do not increase. With fee `λ`, adding a block is worth it exactly while the saving exceeds `λ`. So the fewest-block optimum is the first `k` whose next saving is at most `λ`. The smallest `λ` with that count at most `k` is at most the saving of block `k` and at least that of block `k+1`, so `k` itself is an optimum for it, and `value(λ) - λ k = f(k)`.

**Check on the tiny example.** With `k = 3` the search stops at a fee of 6, where the count may be 3, and `value - 18 = 36`. ✓

### What it costs (Aliens trick)

The inner DP here is `O(n^2)` for clarity, so the total is `O(n^2 log C)`. With a hull trick inside it becomes `O(n log C)`, which handles `n = 10^5` for any `k`.

### Example problem E2: balanced boxes again

> **Problem.** The same split problem, with `k` possibly large.
>
> Limits: `n ≤ 10^5` in contests with a fast inner DP; `n ≤ 12` in the tests.
>
> Example: `k = n` gives the sum of squares.

**Plan.** Binary search on the fee.

**Testing.** Compared with the same cubic table as part one.

**Contest version.**

{{code: DP-11/aliens.contest.cpp region=snippet}}

### Collinear points

If three consecutive counts lie on a straight line, no fee selects the middle one uniquely. That is why the answer subtracts `λ k` with the intended `k`: the line through that fee passes through the middle point too. Using the returned count there gives a wrong value.

### Real costs

With non-integer costs, binary search over reals for about a hundred steps, or search over a scaled integer.

### Where else it appears

Choosing exactly `k` edges of one colour in a spanning tree, buying exactly `k` items in a matching with convex cost, and placing exactly `k` segments to cover points all use it.

### Putting it together

Both attack the same recurrence `dp[g][i] = min_j dp[g-1][j] + cost(j, i)`. Divide and conquer keeps the layers and makes each one `O(n log n)`, for `O(k n log n)` overall. The Aliens trick removes the layers and pays a logarithm of the cost range instead, for `O(T log C)` where `T` is one penalised run. When `k` is small, divide and conquer wins. When `k` is as large as `n`, the Aliens trick wins, especially if the penalised run can use a hull trick and be linear.

Both need the same kind of condition on the cost: roughly, that lengthening a segment on the left matters more when it is already long on the right. This is called the quadrangle inequality: `cost(a,c) + cost(b,d) ≤ cost(a,d) + cost(b,c)` for `a ≤ b ≤ c ≤ d`. It gives monotone split points and also convexity in the number of blocks.

### What to check before using either

Print the best split index for every `i` on random inputs from the slow DP. If it ever moves left, divide and conquer is wrong. Print the cost against `k` too: if the differences do not shrink steadily, the fee search will skip some values of `k`.

### Worked example: one full layer

Take the values `4 1 3 2` and two blocks. The first layer is the square of each prefix sum: 0, 16, 25, 64, 100. The second layer calls `solve(2, 4, 1, 3)`. The middle row is 3: cuts 1 and 2 give `16 + 16 = 32` and `25 + 9 = 34`, so the best is 1. The left call handles row 2 with cuts limited to at most 1: `16 + 1 = 17`. The right call handles row 4 with cuts from 1 to 3: `16 + 36 = 52`, `25 + 25 = 50`, `64 + 4 = 68`, so the best is 2 and the cost 50.

### Worked example: the fee search

Now solve the same data with the fee method for two blocks. A fee of 0 always takes four blocks, since splitting only lowers a sum of squares. A fee of 100 takes one block: joining everything costs `100 + 100`, while two blocks cost `50 + 200`. At a fee of 20 the totals are `120`, `90`, `96`, `110` for one to four blocks, so two blocks win. The answer is `90 - 2 · 20 = 50`, equal to the layered DP. Notice that the whole range of fees between 14 and 49 would have given the same answer, and the binary search lands at the lowest fee whose block count is at most two.

### Choosing in a contest

Look at `k` first. If `n · k` fits in the time limit with a logarithm, write divide and conquer: it is short and has no subtle tie rules. If `k` can be near `n` and `n` is large, you need the fee search, and then the inner DP must itself be fast, usually a hull trick that also returns the count.

### Where the picture breaks

> [!picture] Where the two pictures stop
> Both rest on a shape that must be proved or tested.
>
> | The picture says | What to remember |
> |---|---|
> | the best cut marches right | only when the cost satisfies the quadrangle inequality |
> | price controls demand smoothly | counts jump across flat pieces |
> | halving the work | the range overlap costs a constant |
> | any split is allowed | blocks stay contiguous |

### Mistakes and misconceptions

> [!watch] Taking the monotone cuts for granted
> Without the property the method returns a value that is too large, and no error. For a new cost function, run the plain `O(n²)` version on random small inputs, print the best cuts, and check that they never move left. Then look for the proof.

> [!watch] Overwriting the layer in place
> `dp[k][i]` needs `dp[k-1][j]`. In one array, a cell that is already updated counts one block too many: the "best with 2 blocks" suddenly uses 3. Keep two arrays and swap them after each layer.

> [!watch] Subtracting the fee for the wrong number of blocks
> For the values `1 1 1 1` the best costs are 16, 8, 6, 4 for 1 to 4 blocks. You want three blocks. With fee 2, two, three and four blocks all cost 12, and the DP may return the count 2. `12 - 2·2 = 8` is wrong, `12 - 3·2 = 6` is right. Always subtract `k` times the fee.

> [!watch] Breaking ties sometimes one way, sometimes the other
> At fee 2 in the example above, the counts 2, 3 and 4 are all possible. If ties fall at random, the count may rise again when the fee rises, and the binary search goes wrong. Compare pairs (cost, count), so the smaller count always wins.

> [!watch] A fee range that is too small
> To force a single block, the fee must exceed the gain of the first cut. For values with the sum 10^6 that gain can be near 10^12. With an upper limit of 10^9 the search never gets down to one block. Use the square of the total as the limit, and check that `n` times it still fits.

> [!watch] Allowing negative values
> For `-1 -2 -2 2` in two blocks, the best cut of the first three is after two elements, but for all four it is after one. The cut moves left, and divide and conquer misses it. Squared sums keep the property only when all values are 0 or more.

> [!watch] Allowing empty blocks
> "Exactly 3 blocks" for two elements is impossible. A DP that accepts empty blocks returns the cost for two and hides the error. Let the last cut satisfy `j < i`, and start with infinity for impossible counts.

### Check yourself

**1. Predict.** What fee forces a single block?

<details class="answer">
<summary>Larger than any saving</summary>

Any fee above twice the square of the total. A second block can never save that much.

</details>

**2. True or false.** Divide and conquer needs convexity in k.

<details class="answer">
<summary>Different condition</summary>

False. It needs best cuts that never move left. Convexity in the number of blocks is the condition of the Aliens trick.

</details>

**3. Find the bug.** Recursing with `optLo` for the right half.

<details class="answer">
<summary>Range</summary>

It should pass `best`. With `optLo` the answer is still right, but too many cuts are tested, and the speed is lost.

</details>

**4. What changes if....** we maximise?

<details class="answer">
<summary>Concavity</summary>

The best values must be concave in the number of blocks: each further block brings less. The fee is then subtracted for every block.

</details>

**5. Compute by hand.** `f(2)` for values 1 1 1 1.

<details class="answer">
<summary>Halves</summary>

8: two blocks of two, `2² + 2²`. The split 1 and 3 would cost 10.

</details>

**6. Explain it back.** Why fewest blocks in ties?

<details class="answer">
<summary>Monotone count</summary>

Then the count depends only on the fee and never rises with it. Binary search needs exactly that.

</details>

**7. Cost.** n = 10^5, k = 100?

<details class="answer">
<summary>Layers</summary>

About 1.7·10^8 cost evaluations: 100 layers, each with `10^5 · 17`.

</details>

### Change one thing

Change "exactly k" to "at most k". Predict. With non-negative values more blocks never hurt, so the answer is `f(k)` anyway; with a per-block fee in the statement, run once with that fee.

### Variants and extensions

- **Hull inside the fee search.** With a fee per group the layers vanish. What remains is a simple recurrence for the hull trick ([[DP-08.02]]).
- **Intervals.** Knuth's condition bounds the split from both sides ([[DP-09.03]]).
- **Without the logarithm.** SMAWK computes one layer in linear time ([[RARE-06.01]]).
- **A cost without formula.** Move two borders as in Mo's algorithm. In this recursion they travel only `n log n` steps in all.

### What to practise next

- Tabulate `f(k)` for a small array.
- Plot the best cuts.
- Continue with slope trick.

### Quick recap

- Monotone cuts: halve the work.
- Convex in k: price the blocks.
- Tie break by count.
- Test the assumption.
