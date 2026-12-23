---
id: ADH-03.04
title: "Proving impossibility by parity or counting"
level: L2
hard: false
prereqs: [ADH-03.03]
cues: ["proving impossibility by parity or counting", "prove no solution exists", "print -1 safely", "invariant", "parity argument", "odd number of ones", "double counting", "count the same thing two ways", "colouring argument", "chessboard colouring", "necessary but not sufficient", "lower bound on moves", "necessary condition", "extremal bound", "impossible case"]
---

### When the answer is "no"

Many constructive problems allow the output "there is no answer". Every such problem hides a trap: you must print that marker **exactly when** no object exists. Print it too early and you fail the tests that have an answer. Print an object when none exists and you fail the others.

You met the simplest way to prove "no" in [[ADH-03.01]]: a **bound**. The four smallest different positive numbers add up to 10, so no four of them add up to 9. This section adds three more tools. They cover almost every first-step impossibility proof:

1. **An invariant** (often a parity): a quantity that no allowed move can change. If the start and the goal differ in that quantity, the goal is unreachable.
2. **Counting two ways**: count the same set of things in two different ways, and the two results must be equal. If your conditions make them unequal, the object cannot exist.
3. **A colouring**: colour the cells so that every piece covers a fixed mix of colours. If the board has a different mix, it cannot be covered.

A proof by one of these tools has a fixed shape. You name a **quantity**, you show that it behaves in a certain way, and you point out that the target contradicts it. Then, because a proof of "no" is no help when the answer is "yes", you also need to know that **when the tool does not forbid the goal, a construction exists**. A condition is *necessary* if every answer must satisfy it, and *sufficient* if satisfying it guarantees an answer. Impossibility proofs give you necessary conditions. A full solution needs both.

> [!picture]
> **Everyday picture: a shoe rack where shoes can only go in or out in pairs.** A rack holds shoes. Whenever you change it, you add a pair, remove a pair, or swap one shoe for another (the count does not change). The number of shoes on the rack is always even if it started even, and odd if it started odd. A rack that starts with an odd number of shoes can never be emptied, however long you play with it. The thing that cannot change, odd or even, is the **invariant**.
>
> | At the rack | In the problem |
> |---|---|
> | the number of shoes | a quantity about the state, such as the count of ones |
> | adding or removing a pair, or swapping one shoe | one allowed move, changing the quantity by `−2`, `0` or `+2` |
> | odd stays odd | the parity of the quantity is invariant |
> | an empty rack | the goal state, quantity 0 (even) |
> | an odd rack cannot become empty | the goal is unreachable: print the impossible marker |
> | moves that change the count by one | a move that breaks the invariant; the argument would fail |

![A number line of counts of ones from 0 to 8. Even counts are on the upper row, odd counts on the lower row. Moves go between counts on the same row, changing the count by minus 2, 0 or plus 2, and never from one row to the other. The goal count 0 is on the even row.](img/rack.svg)

### The idea in plain words

**Invariants.** A move changes the state. Ask: *what stays the same?* Typical candidates are:

- the **parity** of a count (the number of ones, the number of misplaced items);
- a **sum** modulo a number (for example modulo 3);
- a **difference** between two counts;
- the **alternating sum** of a row.

You test a candidate by checking **one move**: does it change the quantity? If the answer is "never" (or "always by a multiple of `m`"), you have an invariant. Then compare the start and the goal. If they disagree, the goal cannot be reached.

**An example with a full solution: flipping pairs.** A strip of cells holds 0s and 1s. One move flips two **neighbouring** cells. The goal: make every cell 0, in as few moves as possible.

- *Impossible when the number of ones is odd.* A move flips two cells, so the number of ones changes by `−2`, `0` or `+2` (two ones become zeros, one of each swaps, or two zeros become ones). Its parity cannot change. The goal has 0 ones, which is even. So an odd count is impossible.
- *The cost.* Number the boundaries between cells `1, …, n − 1`, and let `P_i` be the parity of the number of ones in cells `1, …, i`. A move on cells `j` and `j + 1` flips the prefix parity at exactly one boundary, `j`: every prefix that contains both cells or neither keeps its parity. In the goal, all `P_i` are 0. So **each boundary where** `P_i = 1` **needs at least one move**: that is a lower bound.
- *The matching construction.* Scan from the left. If cell `i` holds a 1, flip cells `i` and `i + 1`. This uses one move per boundary where `P_i = 1` and clears cell `i` for good. If the number of ones was even, the last cell ends at 0. So the lower bound is reached: the answer is the number of boundaries with an odd prefix, which also equals the sum of the distances between the 1st and 2nd one, the 3rd and 4th one, and so on.

The shape of that solution is worth memorising: **an invariant says when it is impossible, a counting argument gives a lower bound, and a construction meets the bound.** Together they give a complete answer.

**Counting two ways.** Suppose an `n` by `m` grid must have exactly `a` marks in every row and `b` in every column. Count all the marks. By rows there are `n·a` of them. By columns there are `m·b`. Both are the same number, so `n·a = m·b`. If the numbers do not satisfy this equation, no grid exists. Also `a ≤ m` (a row cannot hold more marks than it has cells) and `b ≤ n`. These conditions are also **sufficient**. To build the grid when they hold, fill the marks row by row, `a` at a time, taking columns in a continuing cycle `0, 1, …, m − 1, 0, 1, …`. Each row gets `a ≤ m` different columns, and after `n` rows the cycle has wound round exactly `n·a / m = b` times, so every column has `b` marks. The counting condition is both necessary and sufficient here, which is the best case.

**Colouring.** Colour a board like a chessboard, by the parity of `row + column`. A domino covers two neighbouring cells, which always have different colours, so it covers one of each. If a board has 30 cells of one colour and 32 of the other, no set of dominoes can cover it. The classic example is an 8 by 8 board with two opposite corners removed. The removed corners have the same colour, so what is left has 30 and 32 cells of the two colours.

**Necessary is not sufficient.** Balanced colours do not guarantee a tiling. A strip like `...##.` (three cells in a row, a gap, and a single cell) has two cells of each colour, yet the isolated cell can never be covered. Whenever an impossibility argument gives only a necessary condition, you still need a construction, or a search, for the cases it does not rule out.

**How to look for an invariant.** Work through the allowed move and ask these questions in order:

1. Does it change the **total** (a sum, a count)? By how much? Is that always even, or a multiple of 3?
2. Does it keep the **number of cells of each colour** the same, for some colouring?
3. Does it keep some **ordering** or **pairing** the same?
4. Does it do the same thing to a position and to its neighbour, so that a **difference** between two quantities stays put?

Test each guess on one move, then on the smallest board where the problem gets interesting. Finally, confirm the claim by **brute force** on small cases: a search over all states that finds the goal exactly when your invariant allows it.

### The precise version

The fewest flips on a strip, or `-1` when the parity forbids it:

{{code: ADH-03/impossible.cpp region=flip-strip}}

A breadth-first search over every state, to check the formula on small strips:

{{code: ADH-03/impossible.cpp region=bfs-check}}

The counting test for `a` marks per row and `b` per column:

{{code: ADH-03/impossible.cpp region=count-test}}

And the colour count of a board, with an exhaustive domino search to confirm the claims on small boards:

{{code: ADH-03/impossible.cpp region=colour-balance}}

{{trace: ADH-03/impossible.trace.md}}

The first table runs seven strips through the formula: `0110` takes 1 move, `1001` takes 3, `0101101` takes 4, `100000001` takes 8, and the strips with three ones are impossible. The next lines show the 8 by 8 board with two corners removed (30 cells of one colour, 32 of the other), and the balanced but untileable strip `...##.`. The following table lists five size and mark combinations for the counting test. The last line says that the formula matched a full search on 2,000 random strips, the counting test matched brute force on every grid of up to 16 cells, and unbalanced boards were never tileable.

### Example 1 · Flipping pairs on a strip

Take the strip `0101101`. It has four ones, an even number, so the answer is not impossible. The ones are at positions 2, 4, 5 and 7 (counting from 1).

- Pair the first two ones: positions 2 and 4, distance 2.
- Pair the last two ones: positions 5 and 7, distance 2.
- Total: `2 + 2 = 4` moves.

By prefixes: after cell 1 the prefix has 0 ones (parity 0); after cell 2, 1 (odd); after cell 3, 1 (odd); after cell 4, 2 (even); after cell 5, 3 (odd); after cell 6, 3 (odd); after cell 7, 4 (even, and we do not count the last boundary). The boundaries after cells 2, 3, 5 and 6 are odd: four of them, matching the answer 4.

Now the strip `0101001`. It has three ones, so the parity argument says **impossible**. Try to find a way anyway, and you will see why you cannot: whatever you flip, the count stays odd. The search program confirms: from this strip, no sequence of moves reaches all zeros.

The strip `100000001` has two ones far apart. The only way to move a one is to flip it with its neighbour, which pushes it one step. The two ones must meet, 8 steps apart, so the answer is 8, as the formula says.

### Example 2 · Counting two ways

Can a 3 by 5 grid have exactly 2 marks in every row and exactly 1 mark in every column?

Count the marks by rows: `3 · 2 = 6`. By columns: `5 · 1 = 5`. These differ, so **no**. You do not need to try a single grid.

What about 4 rows and 6 columns, with 3 marks per row and 2 per column? By rows `4 · 3 = 12`. By columns `6 · 2 = 12`. They agree, and `3 ≤ 6` and `2 ≤ 4`, so a grid exists. Build it by the cycling rule: row 0 takes columns 0, 1, 2; row 1 takes 3, 4, 5; row 2 wraps and takes 0, 1, 2; row 3 takes 3, 4, 5. Each column has exactly two marks.

And a case where the equation holds but the grid still cannot exist: 3 by 3 with 4 marks in each row and column. `3 · 4 = 3 · 4`, but `a = 4 > m = 3`: a row of length 3 cannot hold 4 marks. So the three conditions together are what matter, and the demo checks all three on every grid up to 16 cells.

### Example 3 · Colouring a board

Is it possible to tile an 8 by 8 board with the two opposite corners removed using 31 dominoes?

Colour the cells by `(row + column)` modulo 2. The two removed corners, `(0, 0)` and `(7, 7)`, both have an even sum, so they have the same colour. The board now has 30 cells of that colour and 32 of the other. Each domino covers one of each, so 31 dominoes cover 31 and 31. Impossible.

Now the weaker case: a one-row strip `...##.`. The cells are at positions 0, 1, 2 and 5. By colour: positions 0, 2 are even, 1, 5 are odd. Two and two. The colouring argument allows it. But look at the board: the single cell at position 5 has no neighbour to pair with. No tiling exists. **The colouring tool has no more to say here**, and the real reason is something else (an isolated cell). When the invariant is silent, try a second one, or search.

### Why the proofs have this shape

> [!why]
> **Why an invariant is enough, and why it is not always enough.** If a move cannot change a quantity, then any number of moves cannot either, because each step preserves it and the next step starts from the preserved value. That is a complete proof of "unreachable" for every goal that has a different value. It says nothing about goals that have the same value. For those, the quantity is a **necessary** condition, and you have to build a path. The flip-strip problem is a good case: the parity argument kills the odd strips, and a left-to-right scan solves all the even ones. Other problems are less kind: the invariant may leave hard cases open, which is why contests combine an invariant (for the "no") with a construction (for the "yes") and often a lower bound (for the cost).

### What it costs

| Task | Time | Memory |
|---|---|---|
| fewest flips on a strip of length `n` | `O(n)` | `O(1)` |
| the same by search (tests only) | `O(2^n · n)` | `O(2^n)` |
| the counting test | `O(1)` | `O(1)` |
| the colour count of a board | `O(cells)` | `O(1)` |
| a tiling search (tests only) | exponential | `O(depth)` |

The answer never exceeds `n − 1`, since the pairs of ones occupy separate stretches of the strip. Counts like this fit in an `int`.

### Where the picture breaks

- **A rack is a simple counter.** Real invariants can be modular (mod 3), or a vector of counts, or a sum with signs. Parity is only the first one to try.
- **A rack does not say how to empty it.** Even a rack that can be emptied needs a method, and the cheapest method may be hard to find. The scan from the left is that method for the flip strip.
- **The rack hides the lower bound.** "Even number of shoes" says nothing about how many moves are needed. The prefix-parity argument is a separate idea, and it is what makes the answer a formula.
- **A different move breaks everything.** If one more kind of move is allowed (flip a single cell), the invariant is gone. Re-read the move list after every change.
- **Impossible is a claim about all sequences.** You cannot support it by trying a few moves. Only a proof, or an exhaustive search on small sizes, counts.

### Common mistakes

> [!watch]
> **Printing the impossible marker from a failed heuristic.** Symptom: `-1` printed where an answer exists. Cause: a greedy construction got stuck, and the stuck state was read as impossibility. Fix: prove the claim, then test it against brute force on small inputs.

> [!watch]
> **Treating a necessary condition as sufficient.** Symptom: an object is printed that fails the checker, or none is found when the condition holds. Cause: the argument only rules out some cases. Fix: after the condition passes, build the object, and verify with the checker.

> [!watch]
> **Choosing a quantity that a move can change.** Symptom: a proof that falls apart on the first move you test. Cause: the quantity was picked from the picture, not from the rule. Fix: apply one move and compute the quantity before and after.

> [!watch]
> **Forgetting boundary conditions in the counting test.** Symptom: wrong answers when `a > m` or `b > n`. Cause: only `n·a = m·b` was tested. Fix: also check `a ≤ m` and `b ≤ n`.

> [!watch]
> **Adding up the distances between all pairs of ones.** Symptom: a huge answer on strips with many ones. Cause: every pair was counted, not only the 1st with the 2nd, the 3rd with the 4th, and so on. Fix: pair the ones off in order, or count the boundaries with an odd prefix.

> [!watch]
> **Never checking the proof by search.** Symptom: a confident invariant that is wrong on some small input. Cause: the argument had a gap. Fix: run a breadth-first search on every state for sizes up to 10 to 12, and compare.

> [!watch] **Showing that one way fails.** Symptom: "I swapped the first two and it got worse, so it is impossible". Cause: an impossibility must cover **all** ways. Fix: find a quantity that no move can change, or count what is needed and what is there. For the domino board: 32 black and 30 white squares, and each domino covers one of each.


### Check yourself

**How do you prove a construction cannot work?** Arrange four red and two blue beads in a line with no two reds touching. After a few failed attempts, what would convince you that every arrangement fails?

<details class="answer">
<summary>Show the reasoning</summary>

Place the two blues first. They leave three gaps, including the two ends. Each gap can hold at most one red, so four reds cannot fit. With three reds, RBRBR reaches the bound. The same gap count gives both the obstruction and a construction at equality.

</details>

1. **Q1:** A move on a strip flips two neighbouring cells. The strip `1101` has three ones. Can it be turned into all zeros?

<details class="answer">
<summary>Show answer</summary>

No. Three is odd, and a move changes the number of ones by `−2`, `0` or `+2`, so the count stays odd and never reaches 0.

</details>

2. **Q2:** What is the fewest number of moves for `1001`?

<details class="answer">
<summary>Show answer</summary>

The two ones are 3 apart, so 3 moves. By prefixes: after cells 1, 2 and 3 the prefix parity is 1, so three boundaries need a move.

</details>

3. **Q3:** Is there a 5 by 4 grid with 2 marks in every row and 3 marks in every column?

<details class="answer">
<summary>Show answer</summary>

By rows `5 · 2 = 10`. By columns `4 · 3 = 12`. These differ, so no.

</details>

4. **Q4:** A board has 17 cells of one colour and 15 of the other. Can it be tiled by dominoes?

<details class="answer">
<summary>Show answer</summary>

No. Every domino covers one cell of each colour, so a tiling needs equal numbers. The counts differ by 2, which no tiling can fix.

</details>

5. **Q5:** A board has equal colour counts. Does that guarantee a tiling?

<details class="answer">
<summary>Show answer</summary>

No. The strip `...##.` has two cells of each colour but an isolated cell. Equal colours are necessary, not sufficient.

</details>

### Variants and extensions

- **Other moduli.** If a move always changes a total by a multiple of 3, the total modulo 3 is an invariant. The same test works for any modulus.
- **Alternating sums.** Moves on neighbouring cells that add `+1` to both can leave an alternating sum unchanged. Look for it when parity is not enough.
- **Counting with pairs.** Counting pairs two ways is the engine of many bounds, and it is the double counting of [[CMB-01]].
- **Lower bounds from boundaries.** Each move can fix only one boundary, so the number of bad boundaries bounds the moves from below. The same pattern appears in many "fewest moves" problems.
- **Harder impossibility.** The hard constructive articles combine several invariants with a construction ([[ADH-12]]).
- **Parity in number theory.** Odd and even arguments about sums and products are collected in [[NT-01.01]].

### What to practise next

- **Drill 1:** by hand, find the fewest flips for `110101` and for `1000001`, and write each boundary's prefix parity.
- **Drill 2:** write the search for strips of up to 12 cells and compare it with the formula on all `2^12` strips ([[CON-03.07]]).
- **Drill 3:** for an `n` by `m` grid, `a` per row and `b` per column, write the cycling construction and run it through a checker for all small `n`, `m`, `a`, `b` where the conditions hold.

### Quick recap

- Print the impossible marker only when you have a proof, and test the proof on small cases.
- An invariant is a quantity no move can change. If the start and goal differ in it, the goal is unreachable.
- Count the same objects two ways; if the totals cannot agree, no object exists. Also check the per-line limits.
- A colouring that every piece covers evenly rules out boards with unequal colour counts.
- These give necessary conditions. Pair them with a construction, and with a lower bound when the problem asks for the fewest moves.
- Flipping neighbouring pairs: odd count is impossible, otherwise the answer is the number of boundaries with an odd prefix.
