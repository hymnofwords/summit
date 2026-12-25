---
id: DS-11.02
title: "Combining algorithms by a size threshold"
level: L5
hard: false
prereqs: [DS-11.01]
cues: ["heavy and light", "size threshold", "two algorithms one for big one for small", "frequent colours", "n sqrt n", "large degree vertices"]
---

> [!story] The matchmaker's two methods
> A town hall keeps a street of houses, each flying a coloured flag. Citizens ask: how close do a red flag and a blue flag get? A few colours hang on thousands of houses, most on only a handful.
>
> For two rare colours, the clerk walks both short lists. For a very common colour, walking its list again and again is wasteful, so the clerk prepares one table for it in advance.

Many problems have two natural algorithms, each good in one regime. A **threshold** decides which to use for each item. Because the large items are few and the small items are short, both sides stay around `√n`.

### The picture: two queues at a counter

> [!picture] Heavy and light
> At most `n / B` colours can have `B` or more houses, because there are only `n` houses in all. Every other colour has a list shorter than `B`.
>
> | In the town | In the program |
> |---|---|
> | a colour with many houses | heavy |
> | a colour with few houses | light |
> | the prepared table | precomputed answers from a heavy colour |
> | walking two lists | merging two sorted position lists |
> | the limit for "many" | the threshold `B` |

![Heavy colours are few and get tables; light colours have short lists that are merged when asked.](img/threshold.svg)

### The idea in plain words

**Count the expensive things.** If a colour is heavy, there are few of its kind: at most `n / B`. Spending `O(n)` on each costs `O(n^2 / B)` in total.

**Bound the cheap things.** If both colours are light, merging their lists takes at most `2B` steps per question.

**Choose** `B` **to balance.** With `B = √n`, preparation is `O(n√n)` and each question `O(√n)` or `O(1)`.

### A tiny example by hand

Colours `1 2 3 1 1 1 2` at positions 0 to 6. With limit 3, only colour 1 is heavy.

> [!pause] Before the table: predict
> What is the closest that colour 1 comes to colour 2? To colour 3?

{{trace: DS-11/threshold.trace.md}}

Two sweeps give every position its distance to the nearest house of colour 1. Then one pass takes the smallest distance per colour. Any question involving colour 1 is now a single lookup.

### The precise version

1. List the positions of each colour.
2. For each colour with at least `B` positions: sweep left and right to find each position's distance to it, then record the minimum for every other colour.
3. For a query `(x, y)`: if either is heavy, read its table. Otherwise merge the two lists, always advancing the smaller position.

{{code: DS-11/threshold.teach.cpp region=solve}}

Rules to remember:

1. **Heavy means** `count >= B`**.**
2. **Either side being heavy is enough,** since distance is symmetric.
3. **A missing colour gives** `-1`**.**
4. **The merge only needs to advance the smaller pointer.**

### Why it works

**In one breath.** Heavy colours are rare by counting, light lists are short by definition.

**Proof of the bounds.** The colour lists partition the `n` positions, so fewer than or equal to `n / B` colours have at least `B` positions. Each table costs `O(n)` time and `O(colours)` memory, giving `O(n^2 / B)` time in total. A light-light query merges lists of length below `B`, so `O(B)`.

**Why the merge is correct.** Both lists are sorted. If `p < q` are the current positions, every later position in the second list is farther from `p` than `q` is. So `p` has seen its best partner and may be discarded.

**Check on the tiny example.** Positions of colour 2 are `1, 6`, of colour 3 `2`: merging gives `|1-2| = 1`. ✓

### What it costs

| part | cost with `B = √n` |
|:---|:---|
| tables | `O(n√n)` time, up to `O(√n x colours)` memory |
| heavy query | `O(1)` or `O(log)` |
| light query | `O(√n)` |

For `n = q = 10^5`, about `3 * 10^7` steps each side.

### Example problem E1: the flags

> **Problem.** Given colours at positions `1..n` and `q` questions `(x, y)`, print the smallest `|i - j|` with colour `x` at `i` and colour `y` at `j`, or `-1`.
>
> Limits: `1 ≤ n, q ≤ 10^5`.
>
> Example: colours `1 2 3 1 1 1 2`, question `(1, 2)` gives `1`.

**Plan.** Tables for heavy colours, merges for the rest.

**Testing.** The program was compared with all pairs of positions, with one colour made very common.

**Contest version.**

{{code: DS-11/threshold.contest.cpp region=snippet}}

**Caching.** Repeated identical light queries can be cached, though the bound does not need it.

### Where the same split appears

**Graph degrees.** A vertex is heavy if its degree is at least `√m`. There are at most `2m / √m` of them. Triangle counting, "count of red neighbours" with recolouring, and many online graph questions split this way. For "recolour a vertex, ask how many neighbours are red": a light vertex tells all its neighbours when it changes; a heavy vertex does not, and each vertex checks its few heavy neighbours when asked.

**Step sizes.** Sum `a[s], a[s+k], a[s+2k], ...`. A large step visits few elements, so loop. A small step has few values, so precompute a table of suffix sums for each. Both sides cost about `√n`.

**Coin values.** Small coin values are handled by DP over residues, large ones by trying their few possible counts.

### Worked example: choosing the threshold

With `n = 10^5` and `q = 10^5` queries, tables cost `n^2 / B` and light queries cost `q B`. Setting them equal gives `B = n / √q`, about 316. If there were only `10^3` queries, `B` should be larger, about 3,000: few tables are worth preparing. If memory is tight, raise `B`, since fewer tables are kept.

### Worked example: the neighbour count

Graph with edges `1-2, 1-3, 1-4, 1-5, 2-3`, threshold 3. Vertex 1 is heavy, the rest light. Every vertex keeps a counter of red **light** neighbours. Colour 2 red: it tells 1 and 3. Colour 1 red: it is heavy and tells nobody. A query at 3 returns its counter, 1, plus a check of its heavy neighbours, vertex 1, which is red: total 2. ✓

### Three ways to spot the trick

The first sign is a bound on a **sum of sizes**: "the total length of all strings is at most `10^5`", "the number of edges is at most `2 * 10^5`". Only a few members of such a family can be large.

The second sign is two slow solutions that are slow for opposite reasons. One costs the size of an item, the other the number of items of its kind.

The third is a limit near `10^5` with a generous time limit, where `3 * 10^7` steps are welcome and `10^10` are not. When you see any of these, write down both algorithms, state their costs as formulas in `B`, and solve for the `B` that makes them equal.

### Watch the memory of the table

With `n = 10^5` and `B = 316` there are at most 316 heavy colours. A table "heavy against every colour" may need `316 · 10^5` entries, about 126 MB with 4 bytes each. Yet if you handle the queries offline, one heavy colour at a time, a single row of 400 KB is enough. Group the queries by their heavy partner first.

### Where the picture breaks

> [!picture] Where the split stops paying
> The method relies on a fixed total.
>
> | The picture says | What to remember |
> |---|---|
> | few colours can be heavy | only because the counts add to `n` |
> | tables stay valid | if colours change, tables must be updated or rebuilt |
> | walking two lists | for other quantities, the light side may need a different method |
> | `√n` is best | measure: the constants of the two sides differ, so tune `B` |

### Mistakes and misconceptions

> [!watch] Building a table for every colour
> With 100,000 houses in 100,000 colours, a sweep of length `n` per colour costs 10^10 steps. The light colours gain nothing from it, since their lists are short anyway. Sweep only for colours with at least `B` houses; there are at most `n / B`.

> [!watch] Checking only whether x is heavy
> Ask for a light `x` with 2 houses and a heavy `y` with 90,000. The merge walks through 90,002 entries, and 100,000 such questions time out. The question is symmetric: if `y` is heavy, use the table of `y`.

> [!watch] Advancing the larger pointer
> Take the lists `1 9` and `5 10`. The first distance is 4. Moving on in the list with the larger value gives (1, 10), and the end: answer 4. Moving the **smaller** one gives (9, 5), then (9, 10): answer 1. Only a larger partner can bring the smaller value closer to its neighbour.

> [!watch] Reserving a table of colours times colours
> For 100,000 colours that is 10^10 cells, 40 GB. Give rows only to heavy colours: with `B = 316` there are at most 316 rows of 100,000 `int`, about 126 MB. If that is still too much, raise `B`.

> [!watch] Special code for x equal to y
> You may expect the distance between two **different** houses of colour `x`. If the statement asks for the closest pair of an `x` house and a `y` house, one house counts for both, and the answer is 0. Both methods return 0 by themselves. Read which version is meant before you add an `if`.

> [!watch] Believing that the threshold must be exactly √n
> A merge step reads memory in order and is much cheaper than a random table access. So the best `B` may be 1,000 instead of 316. The answers do not depend on it. Make `B` a constant and time three values on the largest input.

> [!watch] Forgetting that questions can repeat
> The bound `2B` per light pair is only about one question. If the same expensive pair comes 10^5 times, you pay each time. Storing answers in a map keyed by `(min(x, y), max(x, y))` costs little and removes the repeats.

### Check yourself

**1. Predict.** At most how many colours have 100 or more houses when `n = 10,000`?

<details class="answer">
<summary>Divide</summary>

`100`, because 101 colours with 100 houses each would need 10,100 houses.

</details>

**2. True or false.** A light-light query costs `O(B)`.

<details class="answer">
<summary>Merge</summary>

True. Both lists are shorter than `B`, and each step of the merge moves one pointer forward, so there are fewer than `2B` steps.

</details>

**3. Find the bug.** `if (where[x].size() >= limit) return table[x][y]; return merge(x, y);`

<details class="answer">
<summary>Other side</summary>

A heavy `y` is not used. With a light `x` and a heavy `y` the merge walks through the long list. Test `y` too, and return `table[y][x]`.

</details>

**4. What changes if...** you want the number of pairs within distance `d`?

<details class="answer">
<summary>Tables of counts</summary>

The tables of the heavy ones then store **how many** partners lie within `d`, not the smallest distance. For two light lists, two pointers move along and count.

</details>

**5. Compute by hand.** `B` for `n = 10^6`, `q = 10^4`.

<details class="answer">
<summary>n over root q</summary>

`10^4`. Preparation costs `n²/B` and the questions `q · B`; they are equal at `B = n / √q = 10^6 / 100`.

</details>

**6. Explain it back.** Why are heavy items few?

<details class="answer">
<summary>Shared total</summary>

Each heavy item takes at least `B` of the `n` positions, and no position is used twice. So there are at most `n / B` of them.

</details>

### A second worked problem: step sums

An array is fixed. Each question gives a start `s` and a step `k`, and asks for `a[s] + a[s+k] + a[s+2k] + ...`.

**Plan A, walk.** Visit the positions one by one. The cost is about `n / k`, cheap for a large step and hopeless for `k = 1`.

**Plan B, prepare.** For one step `k`, fill `T[i] = a[i] + T[i+k]` from right to left. It costs `O(n)` once, and every question with that step is then a lookup.

Plan B for every step costs `n^2`. So use it only for steps below `B`, and walk for the rest. Preparation is `n B`, a walk is `n / B`, and with `n` questions both totals are balanced at `B = √n`.

Take `1 2 3 4 5 6` with `B = 3`. Steps 1 and 2 are prepared. For step 2 the table is `9, 12, 8, 10, 5, 6`. The question `s = 2, k = 2`, counting from 1, reads `T[1] = 12`, which is `2 + 4 + 6`. The question `k = 4, s = 1` walks: `1 + 5 = 6`.

### Why the threshold is forgiving

Suppose the true balance is `B = 300` and you choose 600. The heavy side halves and the light side doubles. The total rises by a quarter. Even a factor of four only doubles it. So you need the order of magnitude, nothing finer.

The constants do matter. A table sweep reads memory in order, which processors handle very well. A merge of two lists jumps between two places and branches unpredictably. In practice the best threshold is often smaller on the side with the cheaper step. Time three values on a large random input and keep the best.

### Proving a split is complete

Every question must fall into exactly one branch, and each branch must be correct by itself. Write the cases out: heavy and anything, light and light, missing colour. A common error is a fourth case nobody handled, such as `x = y`. Here both branches give 0 for it, which you can check from the sweep: each position of colour `x` has distance 0 to its own colour.

### Change one thing

Flags can change colour between queries. Predict the difficulty. A colour can move between heavy and light, and tables go stale. Either rebuild every `√q` changes, as in the next section, or keep light-side updates cheap and recompute heavy answers lazily.

### Variants and extensions

- **Heavy and light vertices.** A vertex with more than `√m` edges is heavy, and there are fewer than `2√m` of them ([[DS-16.05]]).
- **Every `d`-th element.** For small steps `d`, prepare the sums. For large steps, jump: at most `n/d` elements are met.
- **Few different sizes in a knapsack.** If all sizes add up to `S`, there are only about `√(2S)` different ones ([[DS-11.07]]).
- **Bitsets for the heavy side.** Give each heavy vertex a bitset of its neighbours. Common neighbours then cost `n/64` steps.

### What to practise next

- Implement the neighbour-count example.
- Time thresholds 50, 300 and 2000.
- Continue with rebuilding.

### Quick recap

- Two algorithms, one threshold.
- Heavy things are few, light things are short.
- Balance preparation against query cost.
- Works whenever sizes share a fixed total.
