## The 60-second version

**When the exact best is out of reach, start with any valid answer and keep improving it.**

Make a small change, compute only how much the score moves, keep it if it helps and sometimes even if it hurts, with that willingness shrinking over time. This is **local search** and **simulated annealing**. It gives good answers and no proof. The full lesson is [[RARE-13.01]].

## Use this when

**The score grades quality** and many outputs are accepted.

**The problem is a known hard one** such as routing, packing, scheduling or partitioning, with sizes too large for exact search.

**A small change to a solution can be scored quickly.**

**Not this article:**
- Problems that demand the exact optimum on small limits: use exact search, see [[SRC-01]].
- Problems with a provable greedy rule: see [[GRD-03]].

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Write a scorer** and any valid answer. Submit it.
2. **Improve the start** with a greedy construction.
3. **List small moves** that keep the answer valid.
4. **Derive the change in score** for each move.
5. **Climb** until no move helps and measure the result.
6. **Add temperature,** sized from typical bad changes.
7. **Count moves per second** and make the slowest step faster.
8. **If it stalls,** change the move set before the schedule.

## Cheat card

| Item | Rule |
|---|---|
| accept a worse move by d | chance exp(-d/T) |
| schedule | T0 times (T1/T0) to the fraction elapsed |
| start temperature | near a typical bad change |
| end temperature | far below the smallest useful change |
| tour move | reverse a slice, two edges change |
| cut move | flip a vertex, sum over its neighbours |
| output | best solution seen, not the last |
| safety | compare with a full scorer while debugging |

**The three most common bugs.** Updating the solution before computing the change. A sign error between minimising and maximising. Printing the last state in place of the best.

**Before you submit.** Run the smallest inputs: one city, two cities, identical points, a graph with no edges. Check that the output is valid in each. Leave a margin under the time limit.

### A tuning routine that fits a contest

**Keep a fixed test set** of ten or twenty inputs made with the published generator.

**Record the average score** for each version, along with the number of moves tried per second.

**Change one thing at a time,** and keep a change only if the average improves on several seeds.

**Spend effort where it pays.** A faster delta or a better move usually beats hours of adjusting two temperatures.

### What a heuristic cannot tell you

It cannot say how far its answer is from the best. If that matters, compute a simple bound, for example the total of positive edge weights for a cut, or a spanning tree length as a lower bound for a tour, and compare.

### When to stop improving

Plot the average score against the time you have spent. Early changes, such as a correct delta and a greedy start, give large gains. Later ones give little. When a full round of experiments moves the average by less than the spread between seeds, the remaining time is better spent checking that the program can never print an invalid answer or run over the limit.

### A worked first hour

**Minutes one to ten.** Read the input, print the most boring valid answer, and write the function that scores it exactly as the statement does. Check the score of one small case by hand, because a wrong scorer poisons every later step.

**Minutes ten to twenty-five.** Build a greedy answer. For a tour, always walk to the nearest unvisited place. For a cut or a split, place items one by one on the side that currently helps more. The gain over the boring answer is usually large and costs very little code.

**Minutes twenty-five to forty-five.** Add one move and its change in score. In a debug build recompute the full score after every accepted move and stop on the first disagreement. Only then remove the check.

**The rest of the hour.** Add the temperature schedule and a timer, count moves, and try a second move. Keep the earlier program; if the new one scores worse on your test set, submit the old one.

### Reading the score

A **relative score** compares you with the best competitor on each test, so a small improvement on every test is worth more than a large one on a few. An **absolute score** adds raw values, so the largest inputs may dominate, and tuning should be done on inputs of that size. Some tasks give nothing for an invalid answer on a test, which makes a safe fallback more valuable than the last percent of quality.

### Questions to ask of a new task

What is one solution, written as a data structure? Which edits keep it legal? Which part of the score does an edit touch, and can the rest be cached? How many edits per second are likely? Is there an easy bound that shows how much room is left? Answering these five on paper takes a few minutes and settles most of the design before any code is typed.

### Habits that save a submission

Print the answer even if the loop is interrupted early, by keeping the best state in a form that can be written out at any moment. Flush the output once at the end. Keep the memory of one solution small, so copying the best one stays cheap. Note the seed and settings of each submitted version, so that a good result can be reproduced and improved later.

### Practice assignment · Three problems

Three tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 and 03 are folded.

**Run your code locally.** Open `learn/work/RARE-13/Practice`, write your solution in `01.cpp` (through `03.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Walking the loop

Houses are visited in the order given and back to the start. Apply each reversal of positions i..j (counting from 0, with 1 <= i <= j < n) and print the loop length after it, distances rounded to the nearest integer.

`n q`, then n lines `x y`, then q lines `i j`.

**Sample input**

```input
4 1
0 0
10 10
10 0
0 10
1 2

```

**Sample output**

```output
40
```

<details class="spoiler">
<summary>Hint for 01</summary>

Only two edges change.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
4 2
0 0
5 0
5 5
0 5
1 3
1 3

```

```output
20
20
```

**Test 2** — An edge case

```input
4 1
0 0
3 4
6 8
9 12
2 2

```

```output
30
```

**Test 3** — A random case

```input
5 1
1 1
1 1
1 1
1 1
1 1
2 3

```

```output
0
```

**Test 4** — A larger case

```input
6 2
0 0
9 0
0 9
9 9
4 4
2 7
1 5
2 4

```

```output
49
41
```

**Test 5** — Another large case

```input
5 3
0 0
1 1
7 2
3 9
8 8
1 4
2 3
1 2

```

```output
31
34
27
```

</details>

<details class="spoiler">
<summary>Task 02 · Flipping sides</summary>

#### 02 · Flipping sides

All vertices start on side 0. After each flip print the total weight of edges whose ends are on different sides.

`n m q`, then m lines `a b w`, then q vertices.

**Sample input**

```input
3 3 3
0 1 1
1 2 1
0 2 1
0
1
2

```

**Sample output**

```output
2
2
0
```

<details class="spoiler">
<summary>Hint for 02</summary>

Sum the gain before toggling.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
2 1 2
0 1 5
0
0

```

```output
5
0
```

**Test 2** — An edge case

```input
2 1 2
0 1 5
0
1

```

```output
5
0
```

**Test 3** — A random case

```input
3 2 2
0 1 -4
1 2 7
1
0

```

```output
3
7
```

**Test 4** — A larger case

```input
4 3 4
0 1 2
0 1 3
2 3 -1
0
2
3
0

```

```output
5
4
5
0
```

**Test 5** — Another large case

```input
4 4 4
0 1 1
1 2 10
2 3 1
3 0 10
0
1
1
2

```

```output
11
20
11
22
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Climb until stuck</summary>

#### 03 · Climb until stuck

Repeatedly flip the lowest-numbered vertex whose flip increases the cut. Print the final cut, then the sides.

`n m`, then m lines `a b w`, then n sides.

**Sample input**

```input
4 4
0 1 1
1 2 10
2 3 1
3 0 10
0 0 0 0

```

**Sample output**

```output
20
1 1 0 0
```

<details class="spoiler">
<summary>Hint for 03</summary>

Keep a gain array and restart the scan after a flip.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2 1
0 1 5
0 0

```

```output
5
1 0
```

**Test 2** — An edge case

```input
2 1
0 1 -5
0 1

```

```output
0
1 1
```

**Test 3** — A random case

```input
3 3
0 1 1
1 2 1
0 2 1
0 0 0

```

```output
2
1 0 0
```

**Test 4** — A larger case

```input
3 2
0 1 3
0 2 3
1 1 1

```

```output
6
0 1 1
```

**Test 5** — Another large case

```input
5 6
0 1 4
1 2 6
2 3 5
3 4 7
4 0 3
1 3 -2
0 0 0 0 0

```

```output
22
1 0 1 0 1
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the two-edge change in [[RARE-13.01]].
- Task 02: the flip gain in [[RARE-13.01]].
- Task 03: keeping gains up to date in [[RARE-13.01]].
