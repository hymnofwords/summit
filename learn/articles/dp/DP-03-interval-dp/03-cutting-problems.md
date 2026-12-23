---
id: DP-03.03
title: "Cutting problems"
level: L4
hard: false
prereqs: [DP-03.01]
cues: ["cut a stick at given points", "cost of a cut is the length of the piece", "order of cuts matters", "choose the first cut", "first cut splits into independent pieces", "dp over sorted cut positions", "walls dp[i][j]", "cubic interval dp with a split point", "think in reverse: glue pieces", "choose which operation happens first or last"]
---

> [!story] The plank at the sawmill
> A sawmill gets a plank 10 units long and an order with three cut marks, at 2, 4 and 7. The saw charges by the length of the piece it cuts: a cut in a piece 10 units long costs 10, a cut in a piece 4 units long costs 4. The marks may be cut in any order. Which order is cheapest?
>
> Cutting left to right costs `10 + 8 + 6 = 24`. Cutting 4 first costs `10 + 4 + 6 = 20`. There are six orders for three marks; with ten marks there are 3,628,800.

The question has the shape of the games in section 02, with a new ingredient: **a split point**. To fill one cell we try every possible place to split the stretch, which adds a loop and makes the table cubic.

### The picture: the plank and its walls

> [!picture] A plank with walls at the marks
> Draw the plank with a vertical wall at every mark and at both ends. A piece of plank between two walls is described by the two wall numbers `i` and `j`. To handle such a piece you must choose which mark inside it to cut **first**. That cut costs the whole length of the piece and leaves two smaller pieces, which are now independent: nothing done in one of them changes the other.
>
> | On the plank | In the program |
> |---|---|
> | the walls: both ends and every mark | `pos[0..k+1]` |
> | a piece between wall `i` and wall `j` | `cost[i][j]` |
> | the mark cut first | the split `mid` with `i < mid < j` |
> | the cost of that cut | `pos[j] - pos[i]` |
> | the two pieces that remain | `cost[i][mid]` and `cost[mid][j]` |
> | a piece with no mark inside | `cost[i][i + 1] = 0` |

![A plank of length 10 with marks at 2, 4 and 7. The whole plank is cut at 4 for a cost of 10. The piece 0 to 4 is then cut at 2 for 4 and the piece 4 to 10 is cut at 7 for 6. The total is 20.](img/plank.svg)

### The idea in plain words

**Choose the first cut.** The cheapest way to cut a piece is: pick the mark to cut first, pay the length of the piece, and then cut the two halves as cheaply as you can. The two halves never meet again, so they are separate questions.

**One cell per piece.** A piece is fixed by its two walls. With `k` marks there are `k + 2` walls and about `(k + 2)²/2` pieces.

**Try every first cut.** For a piece with `g - 1` marks inside (`g = j - i`) there are `g - 1` choices of first cut. The cell is the smallest cost over them, plus the length.

**Order of filling.** A piece reads smaller pieces, so fill by the number of walls between: `gap = j - i` from 2 up to `k + 1`.

**In reverse, it is gluing.** Cutting a plank at the marks gives pieces of lengths 2, 2, 3 and 3. Run time backwards and you glue neighbouring pieces, paying the length of the new piece. The cheapest gluing of those four lengths costs 20, the same number. Section 04 uses this view.

### A tiny example by hand

Plank of length 10, marks 2, 4 and 7. The walls sit at 0, 2, 4, 7 and 10.

> [!pause] Before the table: predict
> The piece from 0 to 7 contains the marks 2 and 4. What does it cost to cut it, and which mark goes first?

{{trace: DP-03/sticks.trace.md}}

The piece from 0 to 7 has length 7. If 2 goes first, the rest is the piece 2 to 7 with the mark 4, cost 5, so the total is `7 + 5 = 12`. If 4 goes first, the rest is the piece 0 to 4 with the mark 2, cost 4, so the total is `7 + 4 = 11`. The cell holds 11.

For the whole plank the three first cuts give `10 + 13 = 23`, `10 + 10 = 20` and `10 + 11 = 21`. The cheapest is 20, with the first cut at 4. The trace lists the order that comes out: 4 first, then 2 and 7.

### The precise version

**Cheapest cutting with cost equal to piece length.**
1. List the walls: `pos[0] = 0`, the `k` marks in increasing order, `pos[k + 1] = L`.
2. For every `i`, `cost[i][i + 1] = 0`.
3. For `gap = 2, 3, ..., k + 1`, for every `i` with `j = i + gap` at most `k + 1`:
   `cost[i][j] = (pos[j] - pos[i]) + min over mid in (i, j) of (cost[i][mid] + cost[mid][j])`.
4. The answer is `cost[0][k + 1]`.

{{code: DP-03/sticks.teach.cpp region=solve}}

Rules to remember:

1. **Sort the marks first.** The pieces are stretches only if the walls are in order.
2. **The split is a wall, not a position.** `mid` runs over wall numbers strictly between `i` and `j`.
3. **The cost of the cut is paid once, at the top of the piece.** It is `pos[j] - pos[i]`, not the sum over the sub-pieces.
4. **Choose what comes first (or last) so that the rest falls apart.** In this problem the *first* cut splits the piece in two independent halves. Other problems need the *last* operation instead.

### Why it works

**In one breath.** In any order of cuts, the first cut inside a piece splits it into two parts that are cut independently, so the best order is a best first cut plus best orders for the two parts.

**Proof.** We show `cost[i][j]` is the least total cost of cutting every mark strictly between wall `i` and wall `j`, by induction on the gap `j - i`.

- *Base case.* With no mark inside (`gap = 1`), nothing is cut and the cost is 0.
- *Step.* Take any order of cuts for the piece. Its first cut is at some mark `mid` and costs `pos[j] - pos[i]`. After it, the marks left of `mid` are cut only in the piece `i..mid`, and the marks right of it only in `mid..j`. The costs of those cuts depend only on the order *inside* each part, so the total is the first cut plus an order of the left part plus an order of the right part. By the induction hypothesis the best choices inside the parts cost `cost[i][mid]` and `cost[mid][j]`. Taking the best over `mid` gives the cell. ∎

**Why the two parts are independent.** A cut in the left part changes the length of pieces in the left part only. The cost of a cut is the length of the piece it lands in, which does not depend on what was done in the other part.

**Check on the tiny example.** The three first cuts for the whole plank give 23, 20 and 21; the cheapest is 20. ✓ The six orders of the three marks, run through a simulation, cost 20, 21, 22, 23 and 24, and 20 is the smallest.

### What it costs

There are `O(k²)` pieces and each tries `O(k)` splits: `O(k³)` time and `O(k²)` memory. For `k = 1000` marks that is about `1.7 * 10^8` basic steps, fine in a few seconds; for `k = 5000` it is too slow without the speed-up of section 06. The brute force over orders grows as `k!`: 5,040 for 7 marks against 36 pieces for the table, and 3,628,800 against 66 for 10 marks.

### Example problem E1: the plank

> **Problem.** A plank of length `L` is cut at `k` given marks, in any order. A cut costs the length of the piece it cuts. Find the least total cost of making all the cuts.
>
> Limits: `0 ≤ k ≤ 400`, `L ≤ 10^9`, marks strictly between 0 and `L`, in increasing order.
>
> Example: `L = 10`, marks `2 4 7` gives 20. `L = 10`, marks `3 7` gives 17. `L = 100`, marks `25 50 75` gives 200.

**Plan.** The wall table above.

The program was compared with a brute force that tries every order of the cuts and simulates the plank with a set of cut positions. The random inputs have a length from 2 to 41 and up to 7 marks. The hand-made inputs include one mark in a plank of length 2 (2), one mark in the middle of length 10 (10), marks `3 7` (17), `2 4 7` (20), a plank of 100 cut at its quarters (200), a plank of 7 cut at every unit (20) and a plank of 40 cut at 1 and 39 (79).

**Cost.** `O(k³)` time, `O(k²)` memory.

**Contest version.**

{{code: DP-03/sticks.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the plank stops helping
> A plank is cut in one dimension and every cut costs its piece length.
>
> | The picture says | What to remember |
> |---|---|
> | the first cut splits into two independent parts | true when a cut costs depend only on the piece it lands in; if a cut affects its neighbours (as in problems where an item's value depends on what stays next to it), choose the **last** operation instead |
> | the pieces are in a row | a flat sheet cut in two directions has two dimensions of walls and a table of four indices |
> | the cost is the length | any cost that depends only on the piece (its length, its sum, a fixed fee) works with the same table |
> | all marks must be cut | some problems let you skip marks, which changes the table |
> | the table is cubic | when the best first cut moves monotonically, Knuth's speed-up makes it quadratic (section 06) |

### Mistakes and misconceptions

> [!watch] Cutting greedily at the middle
> The rule "always cut at the mark nearest the middle of the piece" looks sensible. On a plank of length 19 with marks 8, 10 and 14 it costs 38, while the best order costs 36. Greedy rules fail here because a cut also decides which pieces the later cuts land in.

> [!watch] Forgetting to pay for the first cut
> If the cell is just `min(cost[i][mid] + cost[mid][j])`, the length of the piece is never paid and every answer is 0. The piece length is added once for each piece, at its top.

> [!watch] Using positions instead of wall numbers for the split
> The split loop runs over wall numbers `i + 1 .. j - 1`. Looping over positions, for example `for x in pos[i] + 1 .. pos[j] - 1`, would take time proportional to the plank length, `10^9`, instead of the number of marks.

> [!watch] Unsorted marks
> The pieces are stretches only if the walls are in increasing order. A plank with marks given as `7 2 4` must be sorted before the table is built.

> [!watch] Overflow in the total
> Each cut costs up to `L`, and there are `k` cuts. With `L = 10^9` and a few hundred cuts the sum exceeds `2 * 10^9`. Use `long long`.

> [!watch] Reading a piece without marks
> A piece from wall `i` to wall `i + 1` has no mark inside. The loop over `mid` is empty, so the cell must stay at 0; do not run the main loop on gap 1.

> [!watch] Letting the cut stand on a wall
> If the loop over `mid` begins at `i`, the "cut" stands on the left wall. The right part is then the piece itself, and `cost[i][j]` reads its own, unfinished cell. With a table full of zeros the whole plank costs only its length. Begin at `i + 1` and end at `j - 1`.

### Check yourself

**1. Predict.** Plank of length 10, one mark at 5. What is the cost?

<details class="answer">
<summary>How many cuts are there?</summary>

10. There is one cut, in the whole plank of length 10.

</details>

**2. True or false.** The order of the cuts does not change the total cost.

<details class="answer">
<summary>Compare 20 and 24</summary>

False. The same three marks cost between 20 and 24 depending on the order, as the six orders show.

</details>

**3. Find the bug.** A program computes `cost[i][j] = min over mid of (cost[i][mid] + cost[mid][j] + pos[mid] - pos[i])`. What is wrong?

<details class="answer">
<summary>What is the cost of the first cut?</summary>

The first cut costs the whole piece, `pos[j] - pos[i]`, not the part to its left. With that bug the answer for the plank of length 10 with marks `3 7` is 7 instead of 17.

</details>

**4. What changes if...** a cut costs a fixed fee of 5 instead of the length of the piece?

<details class="answer">
<summary>Does the order matter now?</summary>

No. Every order costs `5k`. The table would still give that, and a loop over the table is not needed. The length-based cost is what makes the order matter.

</details>

**5. Compute by hand.** Plank of length 10, marks `3 7`. Cheapest cost?

<details class="answer">
<summary>Try both first cuts</summary>

17. Either first cut costs 10, and the remaining piece (length 7 or 7) costs 7: `10 + 7 = 17`.

</details>

**6. Explain it back.** In three sentences, say why the two parts after the first cut are independent.

<details class="answer">
<summary>What does a cut cost depend on?</summary>

A cut costs the length of the piece it lands in. A cut in the left part can only change pieces of the left part. So the best order inside the left part does not depend on what happens in the right part.

</details>

### Change one thing

Replace "cost = length of the piece" by "cost = 1 per cut". Predict first: what does the table print for the plank?

Every order costs 3 for three marks, so the answer is 3, whatever the positions. With the length cost, the same plank costs between 20 and 24. Output of `learn/work/DP-03/demos/v03.py`:

```text
table 20 left to right 24 best order 20
all orders: [20, 21, 22, 23, 24]
gluing 2 2 3 3: 20
```

### Variants and extensions

- **Gluing view.** The cost to cut equals the cost to glue pieces of lengths 2, 2, 3, 3 in a row, in the cheapest way; section 04.
- **Cuts in two directions.** A flat sheet needs four indices (a rectangle), and the table is `O(n² m² (n + m))`.
- **Choosing the last operation.** In problems where removing an item changes its neighbours' values, take the *last* item removed as the split.
- **Printing the order.** Store the best `mid` for each cell and walk back from the top, as the trace does.
- **Faster splits.** Knuth's speed-up, section 06, makes some cut tables quadratic.

### What to practise next

- Build the table by hand for marks `3 7` on a plank of 10 and compare with 17.
- Change the cost to the *square* of the piece length. Does the order still matter?
- Continue with the next section: merging neighbours with a cost.

### Quick recap

- The walls are the ends and the marks; a piece is a pair of walls.
- Choose the first cut, pay the whole piece, and the two halves become independent.
- `cost[i][j] = (pos[j] - pos[i]) + min over mid (cost[i][mid] + cost[mid][j])`.
- Fill by gap. `O(k³)` time, `O(k²)` memory.
- Greedy rules fail; the order of the cuts matters.
