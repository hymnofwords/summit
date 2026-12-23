---
id: PRB-02.01
title: "Indicator variables"
level: L5
hard: false
prereqs: [PRB-01.06]
cues: ["expected number of", "expected number of pairs", "indicator variable", "expected number of distinct colours", "probability that at least one", "average number of blocks"]
---

> [!story] The night market lanterns
> A row of lanterns hangs over a market street. Each lantern works with its own chance, and the failures are independent. A **block** is a longest run of neighbouring lit lanterns. The organiser asks how many blocks to expect on an average night.
>
> With 100 lanterns there are 2^100 patterns of lit and dark. No computer can list them. Yet the answer is one pass over the row.

The natural first attempt is to find the chance of 1 block, then of 2 blocks, and so on, and average them. Each of those chances is a tangle. You would need to know where every block begins and ends at once.

This lesson takes the other road. It never asks how many blocks there are. It asks one small question at each position and adds the answers.

### The picture: a panel of warning lamps

> [!picture] One lamp for each place to look
> [[PRB-01.05]] showed a machine with a meter. Now bolt a row of small lamps beside the meter. Each lamp watches one place and lights when the thing you care about happens there. The number you want is the number of lit lamps.
>
> | On the panel | In probability |
> |---|---|
> | one night on the market | one outcome |
> | one lamp | one indicator variable |
> | lamp lit | the indicator is 1 |
> | lamp dark | the indicator is 0 |
> | count of lit lamps | the quantity you want, a sum of indicators |
> | fraction of nights a lamp is lit | the chance of its event |

**Where the picture breaks.** Real lamps are wired separately. These lamps may be linked in any way at all. Two neighbouring "a block starts here" lamps can never be lit together. That linking does not matter for the average count. It matters very much for the spread, which [[PRB-02.06]] measures.

### The idea in plain words

Write the number you want as a sum of yes-or-no facts. An **indicator** is the number 1 when a fact is true and 0 when it is false. The average of an indicator is the chance that its fact is true. Linearity says the average of a sum is the sum of the averages. So add the chances, one per place.

For the lanterns, the fact at position `i` is: a block starts here. A block starts at `i` when lantern `i` is lit and the one before it is not. Position 0 has a wall before it, which is never lit.

![Seven lanterns, lit or dark, with a 1 under each position where a new block begins. The three ones equal the three blocks.](img/01.svg)

### A tiny example by hand

Take three lanterns, each lit with chance one half. All eight patterns are then equally likely.

> [!pause] Predict first
> Which of the three "a block starts here" lamps is lit most often? How often is the first one lit?
>
> <details class="answer">
> <summary>The first lamp</summary>
>
> The first one is lit whenever lantern 0 is lit: 4 patterns of 8. The others need "lit after dark", which happens in 2 of 8.
>
> </details>

{{trace: PRB-02/01.trace.md}}

Read the table two ways. Adding along each row gives the number of blocks in that pattern. Adding down each column gives how often one lamp is lit. Both must reach the same grand total, because they add the same ones and zeros.

That is the whole trick. The rows are what the question asks for. The columns are what you can compute.

### The precise version

For an event $A$, the indicator $I_A$ is 1 if $A$ happens and 0 otherwise. Its expected value is

$$E[I_A] = 1 \cdot P(A) + 0 \cdot (1 - P(A)) = P(A).$$

In words: the average of a yes-or-no number is the chance of yes.

Indicators also turn logic into arithmetic. Each line below holds for every single outcome, so you can average both sides.

| Logic | Arithmetic |
|---|---|
| not $A$ | $1 - I_A$ |
| $A$ and $B$ | $I_A \cdot I_B$ |
| $A$ or $B$ | $1 - (1 - I_A)(1 - I_B)$ |
| how many of $A_1, \ldots, A_n$ happen | $I_{A_1} + \cdots + I_{A_n}$ |
| number of happening **pairs** | the sum of $I_{A_i} I_{A_j}$ over $i < j$ |

The second line gives a useful fact: $E[I_A I_B] = P(A \text{ and } B)$. For independent events this is $P(A) P(B)$. For dependent events you must find the chance of both directly.

The method, in three steps.

1. Name the objects you could count: positions, pairs, colours, boxes.
2. For one object, find the chance that it counts.
3. Add the chances over all objects.

For the lanterns, lantern `i` is lit with chance $p_i$, and position `i` starts a block with chance $p_i (1 - p_{i-1})$, taking $p_{-1} = 0$. The two factors multiply because the lanterns are independent.

{{code: PRB-02/lanterns.hpp region=blocks}}

The variable `previous_lit` holds the chance for the lantern to the left. It starts at 0, which stands for the wall. No array of blocks is ever built.

### Why it works

> [!why] Add by columns, not by rows
> The average number of lit lamps is a double sum, over outcomes and over lamps. A double sum may be added in either order.

**What is being proved.** If $X = I_1 + \cdots + I_n$, then $E[X] = P(A_1) + \cdots + P(A_n)$, however the events are related.

**Steps.** By definition, $E[X] = \sum_w P(w) X(w)$, a sum over outcomes $w$. Replace $X(w)$ by $\sum_i I_i(w)$. Swap the two sums, which is safe because both are finite. The inner sum is now $\sum_w P(w) I_i(w)$. It adds the probabilities of exactly the outcomes where $A_i$ happens. That is $P(A_i)$.

No step used independence. That is why dependent lamps cause no trouble.

**Why each block is counted once.** Every block has one leftmost lantern. That lantern is lit and has a dark lantern or the wall before it. No other lantern in the block has that property. So lit start lamps and blocks match one to one.

That second argument is the part people skip. Before adding chances, check that each thing you count switches on exactly one lamp.

### What it costs

One pass and a few multiplications for each lantern, so O(n) time and O(1) extra memory. Listing patterns would cost 2^n times n. For n = 40 that is already about 4·10^13 steps.

### Example problem E1 · Marbles without putting back

> A bag holds `count[c]` marbles of each colour `c`. You draw `k` marbles without putting any back. Print the expected number of different colours you hold.
>
> Sample: counts 2, 2, 2 and k = 3 give 2.4.

**First attempt.** For each number of colours 1, 2, 3, count the draws that give exactly that many. With many colours this needs inclusion and exclusion over sets of colours, which grows as 2^m.

**Change the question.** Give each colour its own lamp: this colour appears in my hand. Then the answer is the sum, over colours, of the chance that the colour appears.

**One lamp.** "Appears" is awkward, because it covers one, two or more marbles. "Missing" is a single event: all `k` marbles come from the other colours. With `n` marbles in total and `c` of this colour,

$$P(\text{missing}) = \frac{n - c}{n} \cdot \frac{n - c - 1}{n - 1} \cdots \frac{n - c - k + 1}{n - k + 1}.$$

In words: the first draw avoids the colour, then the second does, and so on. Then the chance of appearing is one minus this.

{{code: PRB-02/colours.hpp region=solve}}

When the other colours run out, `others` reaches 0 and the product becomes 0. The colour is then certain to appear. The loop costs O(m·k).

The lamps here are strongly linked. Holding many colours early makes others less likely. Linearity ignores that, which is why the solution is four lines.

**Drawing with replacement is a different problem.** If each marble goes back, the chance of missing a colour is $((n-c)/n)^k$. For counts 2, 2, 2 and k = 3, that gives 19/9, about 2.111. Without putting back the answer is 12/5 = 2.4. Read the statement for the words "without replacement" or "distinct".

### Counting pairs, triples and structures

The same method counts things made of several parts. Give one lamp to each candidate, however large the candidate is.

- **Equal pairs.** One lamp per pair of positions, lit if their values match.
- **Triangles in a random graph.** One lamp per triple of vertices. Each edge exists with chance $p$, so a triple lights with chance $p^3$. The expected number of triangles is $\binom{n}{3} p^3$.
- **Boxes with exactly one ball.** One lamp per box. With 3 balls in 3 boxes, a box holds exactly one with chance $3 \cdot \frac{1}{3} \cdot (\frac{2}{3})^2 = \frac{4}{9}$. So expect 4/3 such boxes.

The number of lamps is what you pay. Pairs cost O(n²) lamps, but symmetry usually makes all their chances equal. Then you multiply instead of looping.

### A bonus: something at least as good as average exists

If the average number of lit lamps is 3.2, some outcome lights at least 4. An average cannot be above every value. This is called the **first moment method**, and it proves existence without building anything.

A clean case: colour each vertex of a graph red or blue with a fair coin. Give each edge a lamp "its ends differ". Each lamp has chance one half, so the average number of split edges is m/2. Therefore **some** colouring splits at least half the edges. [[book:CPH:242|CPH (p. 232 printed)]] uses exactly this to find such a colouring by retrying.

### Lamps with different chances

The lantern program allows a different chance for every position. That costs nothing, because linearity never asked for equal chances. Symmetry is a shortcut for when the chances happen to be equal, not a requirement.

It helps to see both kinds side by side.

| Situation | Chance of one lamp | How to add |
|---|---|---|
| all items look alike, as in a shuffle | one formula | multiply by the number of lamps |
| each item has its own numbers | one formula with its index | loop over the lamps |
| the chance depends on a neighbour | a formula in two or three indices | loop, carrying the earlier value |

**Time the loop by the number of lamps.** One lamp per position is O(n). One lamp per pair is O(n²), which is fine for n = 5000 and hopeless for n = 2·10^5. When pairs are too many, group them by the value that decides their chance, and count each group.

**Rounding.** These programs add many small chances in `double`. The error stays around 10^-15 per operation, far below the usual tolerance of 10^-6. Subtracting nearly equal numbers is the thing to watch, and [[PRB-02.04]] shows a case where it bites.

### Where the picture breaks

The lamps give you the average count and nothing about its distribution. From E[X] = 1 you cannot say how often X is 0. In the trace, 1 pattern in 8 has no block and 1 pattern has two. Another process could give 0 or 2 half the time each, with the same average. Questions about "the chance of exactly k" need more than lamps.

The picture also tempts you to treat lamps as separate. For products, pairs or squares, the link between lamps is the whole difficulty.

### Mistakes and misconceptions

> [!watch] Counting lit items instead of blocks
> Three lanterns with chance one half have 1.5 lit lanterns on average but only 1 block. Make sure one lamp stands for one thing you count.

> [!watch] Forgetting the wall
> Without the starting 0, position 0 has no left neighbour. Code that reads `p[-1]` crashes or reads rubbish.

> [!watch] A circle of lanterns
> In a circle, the all-lit pattern is one block with no start at all. The formula with wrap-around gives 0 for three sure lanterns instead of 1. Add the chance that every lantern is lit.

> [!watch] Using your own lantern twice
> The start chance is $p_i (1 - p_{i-1})$, not $p_i (1 - p_i)$. The wrong form gives 0.75 instead of 1 on the three fair lanterns.

> [!watch] Adding chances to get "at least one"
> Three events of chance one half add to 1.5, which is no probability. The sum is the expected **number** of events. Use one minus the chance of none.

> [!watch] Multiplying chances of linked events
> In the middle of a long fair row, two neighbouring start lamps each have chance 0.25. The product 0.0625 is not the chance of both, which is 0.

> [!watch] Using linearity for a product
> For one fair flip let X be 1 for heads and Y be 1 for tails. Each has the average 1/2, but `X · Y` is always 0, not 1/4. Averages may always be added. They may be multiplied only if the two do not influence each other.

### Check yourself

**1. Compute.** What is the expected number of heads in 7 fair flips?

<details class="answer">
<summary>Seven lamps</summary>

7 × 1/2 = 3.5.

</details>

**2. Predict.** All lanterns work with chance 1. What does `expected_blocks` return for five lanterns?

<details class="answer">
<summary>Only one start</summary>

1. Only position 0 has a dark neighbour on its left.

</details>

**3. True or false.** "Linearity needs the lanterns to be independent."

<details class="answer">
<summary>Look at the proof</summary>

False. Independence was used to multiply $p_i$ by $1 - p_{i-1}$. Adding the lamp chances needs nothing.

</details>

**4. Find the bug.** A solution computes the chance of missing a colour as `pow((n - c) / n, k)` with integers `n`, `c`, `k`.

<details class="answer">
<summary>Two faults</summary>

Integer division gives 0 whenever `c` is positive. Also, this formula is for drawing with replacement.

</details>

**5. Which lamps?** Count the expected number of pairs of people who share a birthday among 23 people.

<details class="answer">
<summary>One lamp per pair</summary>

There are 253 pairs, each with chance 1/365. The expected number is 253/365, about 0.69.

</details>

**6. Explain it back.** Why do the row sums and column sums of the trace agree?

<details class="answer">
<summary>Same ones</summary>

They add the same table of ones and zeros in two different orders.

</details>

**Change one thing.** Hang the three fair lanterns in a circle. Predict the expected number of blocks before you compute it. The listing of all eight patterns gives 7/8, just below the straight row's 1. The two end lanterns now touch, so blocks can merge across the join.

### Book shelf for this lesson

[[book:MCS:890|MCS §19.5.2 (p. 882 printed)]] works the hat-check count with indicators. [[book:CLRS:202|CLRS §5.4]] uses them for birthdays, streaks and coupon collecting.

Next: [[PRB-02.02]] turns the same column-wise adding into a tool for totals, with no probability at all.
