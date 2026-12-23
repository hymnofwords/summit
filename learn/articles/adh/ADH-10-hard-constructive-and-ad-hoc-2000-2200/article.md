## The 60-second version

A constructive problem does not ask "how many?" but "show me one". An ad hoc problem fits no standard algorithm. At this level both have the same structure: a short program and a long thought.

The thought nearly always has two halves:

1. **What is impossible?** An invariant, a colouring or a count shows a limit that nobody can beat: [[ADH-10.01]], [[ADH-10.05]].
2. **How do I reach the rest?** A construction, by induction ([[ADH-10.02]]), from standard shapes ([[ADH-10.03]]), bit by bit ([[ADH-10.04]]), or from a pattern in a grid ([[ADH-10.07]]).

Three lessons connect the halves. A clever order often needs an exchange proof: [[ADH-10.06]]. Permutations fall into cycles, and the number of cycles is limit and plan in one: [[ADH-10.08]]. And [[ADH-10.09]] shows how to use the limit as a building instruction.

## Use this when

- **The statement says "print any",** "if there are several answers", or "in at most `2n` operations".
- **The limits are large,** up to 10^5 or 10^6, and still there is no known algorithm for the task.
- **The statement is short and the operation is odd:** replace two numbers, flip a row, exchange three.
- **The answer for small cases is surprisingly regular.**

**Not this article:**

- First steps with constructive problems: [[ADH-03]] and [[ADH-04]]; middle level: [[ADH-06]].
- "Smallest cost" with weights on everything: rather DP or greedy, [[GRD-03]].
- A game with two players: the GAM topics.

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Solve the sizes 1 to 6 by hand or by search.** Write the answers in a table, also which sizes are impossible.
2. **Carry out one operation on a general state.** Write down what changes. What stays the same is an invariant.
3. **Look at the end.** What does the goal look like just before the last step? Work backwards from there.
4. **Read the numbers in the statement.** `n + 1` moves, `2^18`, "`n` is a multiple of 4": these are hints.
5. **Ask for the largest conflict.** Which elements must all be treated separately? That gives a limit.
6. **Try the simplest object:** sorted, all equal, one large value, a star, a path, a chessboard.
7. **Can you remove one or two elements** and get the same problem again? Then use induction.
8. **Almost right?** Repair at the end with a reserved element, or change the pattern at one seam.
9. **Nothing works?** Assume that it is impossible, and try to prove that. The place where the proof fails shows the construction.

## Cheat card

| You see | Try | Watch out for |
|---|---|---|
| "replace a and b by …" | parity, gcd, product, XOR as invariant | an invariant only forbids |
| tiles or pieces | colouring that suits the piece | balanced does not mean possible |
| size `2^k`, or "for every n" | induction, stronger statement | enough starting cases |
| degrees, distances, number of edges | star, path, chain with leaves | sums and small `n` |
| XOR, AND, OR | bit by bit, last number repairs | repeated numbers, allowed range |
| an order with gains and losses | gains first, then swap neighbours | groups in the comparator |
| a grid with a condition on neighbours | chessboard, one colour first | the seam and `n = 2` |
| rows and columns with equal counts | cyclic shift | count the total in two ways |
| swapping any two | cycles | neighbours mean inversions |
| "as few groups as possible" | the largest conflict | the limit may not be reached |

**The mistakes that cost the most time**

1. Coding a pattern that was tested by eye only.
2. Finding an invariant and forgetting the construction, or the other way round.
3. Missing a small exception such as `n = 2`.
4. Looking for the smallest number of moves when the statement allows more.

**Before you submit.** Write a checker that reads the input and your output and tests every condition of the statement. Run it for all sizes up to 50 and a few large ones. Compare the "impossible" answers with a search for the small sizes. Then check the format: counting from 0 or 1, the number of moves on its own line, an empty list for zero moves.

**How to practise.** These problems do not get easier through reading. Take one, work for 45 minutes with paper, and write down each idea, the bad ones too. If you then read the solution, do not note the solution itself but the **question** that would have led you there. "What stays the same?" is worth more than any single trick. After 30 problems, sort your questions. You will find that fewer than ten of them cover almost everything.

**When to stop.** In a contest, a constructive problem without progress after 20 minutes rarely opens in the next 20. Write down the table of small answers, leave it, and come back with fresh eyes. The table is the part you will need again.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/ADH-10/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The treasurer

Numbers 1..n are on a board. Replace two by their difference until one remains. Print the smallest possible final number.

One integer `n`.

**Sample input**

```input
4

```

**Sample output**

```output
0
```

<details class="spoiler">
<summary>Hint for 01</summary>

Look at the parity of the sum.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
5

```

```output
1
```

**Test 2** — An edge case

```input
1

```

```output
1
```

**Test 3** — A random case

```input
2

```

```output
1
```

**Test 4** — A larger case

```input
7

```

```output
0
```

**Test 5** — Another large case

```input
40

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02 · The hiker</summary>

#### 02 · The hiker

Each task needs `need` energy to start and then changes it by `delta`. Print the smallest starting energy that allows all tasks in some order.

The first line holds `n`, then pairs `need delta` with `need ≥ -delta`.

**Sample input**

```input
2
5 -5
3 2

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Gains first, then losses by what remains.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2
5 10
12 1

```

```output
5
```

**Test 2** — An edge case

```input
2
10 -1
10 -9

```

```output
11
```

**Test 3** — A random case

```input
6
1 -1
9 7
10 -10
8 -1
6 1
11 -11

```

```output
15
```

**Test 4** — A larger case

```input
3
10 -1
10 -9
2 4

```

```output
7
```

**Test 5** — Another large case

```input
2
7 8
3 -1

```

```output
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The coat room</summary>

#### 03 · The coat room

Print the fewest swaps that sort a permutation.

The first line holds `n`, then the permutation of 1..n.

**Sample input**

```input
3
3 1 2

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Count cycles.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
4
4 3 2 1

```

```output
2
```

**Test 2** — An edge case

```input
1
1

```

```output
0
```

**Test 3** — A random case

```input
2
1 2

```

```output
0
```

**Test 4** — A larger case

```input
5
2 3 4 5 1

```

```output
4
```

**Test 5** — Another large case

```input
4
2 1 3 4

```

```output
1
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The sorting office</summary>

#### 04 · The sorting office

Split 1..n into the fewest groups with no number dividing another in the same group. Print the count.

One integer `n`.

**Sample input**

```input
7

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Powers of two force it.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
8

```

```output
4
```

**Test 2** — An edge case

```input
1

```

```output
1
```

**Test 3** — A random case

```input
100

```

```output
7
```

**Test 4** — A larger case

```input
256

```

```output
9
```

**Test 5** — Another large case

```input
10

```

```output
4
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The floorboards</summary>

#### 05 · The floorboards

Two cells of an `h × w` board are removed (numbered row by row from 0). Can the rest be tiled by dominoes? Print YES or NO.

Four integers `h w a b`, with `h, w ≥ 2`.

**Sample input**

```input
2 2 0 1

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 05</summary>

Colour and area parity.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2 2 0 3

```

```output
NO
```

**Test 2** — An edge case

```input
3 3 0 1

```

```output
NO
```

**Test 3** — A random case

```input
4 4 0 15

```

```output
NO
```

**Test 4** — A larger case

```input
2 4 0 4

```

```output
YES
```

**Test 5** — Another large case

```input
5 4 7 12

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The road planner</summary>

#### 06 · The road planner

Does a tree with the given degrees exist? Print YES or NO.

The first line holds `n`, then the degrees.

**Sample input**

```input
5
3 2 1 1 1

```

**Sample output**

```output
YES
```

<details class="spoiler">
<summary>Hint for 06</summary>

Sum is `2n - 2` and no zero.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
2
1 1

```

```output
YES
```

**Test 2** — An edge case

```input
3
2 2 2

```

```output
NO
```

**Test 3** — A random case

```input
4
2 2 2 0

```

```output
NO
```

**Test 4** — A larger case

```input
4
3 1 1 1

```

```output
YES
```

**Test 5** — Another large case

```input
6
3 3 1 1 1 1

```

```output
YES
```

</details>

</details>

### Where to return if you get stuck

- Task 01: parity in [[ADH-10.01]].
- Task 02: the exchange in [[ADH-10.06]].
- Task 03: cycles in [[ADH-10.08]].
- Task 04: the bound in [[ADH-10.09]].
- Task 05: the colours in [[ADH-10.05]].
- Task 06: the degree sum in [[ADH-10.03]].
