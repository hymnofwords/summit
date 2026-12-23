---
id: ADH-08.08
title: "Describing what every valid answer must look like"
level: L5
hard: false
prereqs: [ADH-08.07]
cues: ["every 2x2 block must satisfy", "every window of k has the same sum", "complete a partially filled table", "count or optimise over all valid objects"]
---

> [!story] A price list with holes
> A shop keeps prices in a table with sizes down the side and colours across the top. A rule says that in any 2 × 2 block, the two diagonals have equal sums. Half the table is blank and a few cells are filled. Can the blanks be filled so the rule holds?
>
> You could try to fill cells one at a time, when three corners of a block are known. That gets stuck with many blanks, and can miss contradictions entirely.

A better question comes first: **what do all valid tables look like?** Once you can write every one with a short formula, the rest is arithmetic.

### The picture

> [!picture] A fare chart built from two lists
> A bus company sets a boarding fee for each stop and an exit fee for each destination. The fare is the two added together. The whole chart is decided by two short lists, however large it looks.
>
> | On the chart | In the table |
> |---|---|
> | boarding fees | one number `a[i]` per row |
> | exit fees | one number `b[j]` per column |
> | a printed fare | cell `a[i] + b[j]` |
> | a known fare | an equation between two fees |
> | raising all boarding fees and lowering all exit fees equally | a change that alters no fare |
>
> **Where the picture breaks:** a company chooses the fees. Here you must **prove** that every rule-abiding chart comes from two lists.

### The idea in plain words

The 2 × 2 rule says that the step from one column to the next is the same in every row. So each row is the first row shifted by a constant. That means cell `(i, j)` is a row number plus a column number. Now each filled cell ties one row number to one column number.

### A tiny example by hand

Four cells of a 3 × 3 table are given: (1,1) = 7, (1,3) = 4, (2,3) = 9, (3,1) = 2. Set `a` of row 1 to 0 and chase the clues.

{{trace: ADH-08/08.trace.md}}

![A three by three table with a number for each row and each column, every cell being their sum.](img/08.svg)

*Six numbers explain nine cells.*

### The precise version

**Claim.** An $n \times m$ table satisfies $T_{i,j} + T_{i+1,j+1} = T_{i,j+1} + T_{i+1,j}$ everywhere exactly when there are $a_i, b_j$ with $T_{i,j} = a_i + b_j$.

Read it from both ends. If the table is built from row numbers and column numbers, both diagonal sums are $a_i + a_{i+1} + b_j + b_{j+1}$, so the condition holds.

For the other direction, take the first column as the row numbers. For each column, let $b_j$ be the first entry of that column minus the top-left entry. The condition fixes every other cell from three cells that are already known. So the first row and the first column decide the whole table, and the table of sums $a_i + b_j$ is the only one that fits.

### Why it works

> [!why] Both directions
> **If** it is a sum, both diagonals equal `a[i] + a[i+1] + b[j] + b[j+1]`.
>
> **Only if:** the rule rearranges to `T[i+1][j+1] − T[i+1][j] = T[i][j+1] − T[i][j]`. So the step between columns `j` and `j + 1` is the same in all rows. Take `a[i] = T[i][0]` and `b[j] = T[0][j] − T[0][0]`. Then `T[i][j] = a[i] + b[j]`.

So a partial table can be completed exactly when the equations `a[i] + b[j] = value` have a solution. Treat rows and columns as vertices and each clue as an edge. Set one vertex in each group to 0 and spread differences. A second route to a vertex must agree. It is the search from [[ADH-08.04]] with subtraction in place of XOR.

### The proof, walked through the example

Start with `a[1] = 0`. The clue at (1, 1) gives `b[1] = 7`, and the clue at (1, 3) gives `b[3] = 4`. The clue at (2, 3) then gives `a[2] = 9 − 4 = 5`. The clue at (3, 1) gives `a[3] = 2 − 7 = −5`.

Column 2 has no clue at all. It forms a group of its own, so its number is free, and the code left it at 0. That is why the table is one of infinitely many completions.

Now add the clue (3, 3) = 5. Rows 3 and column 3 are already joined through `3 → column 1 → row 1 → column 3`. That route forces `a[3] + b[3] = −5 + 4 = −1`. The new clue says 5. Two routes disagree, so there is no table. On the picture of rows and columns as vertices, the four clues formed a tree, and the fifth closed a cycle. Only a cycle can contradict.

When a task says "fill the blanks" and contradictions are possible, look for this: how many clues can be freely chosen before one is forced? Here it is one fewer than the number of rows and columns joined together.

### What it costs

With `k` clues it is $O(n + m + k)$, even when the table has $10^{10}$ cells. Values add along paths of up to `n + m` edges, so use `long long`.

### The code

{{code: ADH-08/additive.hpp region=solve}}

The trick of storing `−b[j]` turns each clue into a difference between two unknowns.

### Example problem E1: equal windows

> **Problem.** Given `a` of length `n` and `k`, change as few entries as possible so that every block of `k` neighbours has the same sum.

**Describe the valid arrays.** Two neighbouring blocks share `k − 1` entries. Their sums are equal exactly when `a[i] = a[i + k]`. So the array must repeat with period `k`, and any array of period `k` is valid.

**Optimise over the description.** The positions split into `k` classes by `i mod k`. The classes do not affect each other. In each, keep the most common value and change the rest.

{{code: ADH-08/periodic.hpp region=solve}}

With a map the cost is $O(n \log n)$.

The whole problem was in the first paragraph. After the description, the code is a count.

### How to find the description

1. Compare two overlapping pieces of the rule. What they share cancels.
2. Ask what is free. Choose a small set of cells and see what is forced.
3. Generate all valid objects of size 4 or 5 by brute force and **read** them.
4. State the family, then prove both directions: every member is valid, and every valid object is a member.

The second direction is the one people skip. Without it your optimisation may search too small a set.

Once you have the family you can count it, optimise over it, or complete a partial one. Each is a different question on the same description.

### Example problem E2: even blocks

> **Problem.** Count the 0/1 tables of size `n × m` in which every 2 × 2 block holds an even number of ones.

**Describe.** In each block, the four cells XOR to 0. Rearranged: `T[i][j] XOR T[i][j+1]` is the same in every row. So each row is either equal to the first row, or its complement. That is, `T[i][j] = r[i] XOR c[j]`.

**Count tables, not labels.** There are `2^n` choices of `r` and `2^m` of `c`. Flipping every `r` and every `c` gives the same table. So there are `2^(n + m − 1)` tables. Exhaustive counting gives 8 for 2 × 2, 32 for 3 × 3 and 64 for 3 × 4, as predicted.

**Complete a partial table.** A filled cell says `r[i] XOR c[j] = value`. That is a clue from [[ADH-08.04]] between a row vertex and a column vertex. If the clues are consistent and form `g` connected groups of vertices, each group has one free bit, and one shift is redundant. The number of completions is `2^(g − 1)`.

With no clues, every row and column is its own group, `g = n + m`, and the formula returns the total count. Checking a formula against its own special cases costs a minute and catches many off-by-one errors.

The sum version and the XOR version are one idea in two arithmetics. Subtraction and XOR both let you move a term across the equals sign, and that is all the derivation needed.

### Worked example: a table made by whole rows and columns

A table starts with zeros. A move adds 1 to a whole row or to a whole column. Can you reach the table below, and with how few moves?

| | | |
|---|---|---|
| 2 | 3 | 2 |
| 3 | 4 | 3 |

**Describe.** Let `a[i]` be the number of moves on row `i`, and `b[j]` on column `j`. Then the cell shows `a[i] + b[j]`. Which row or column came first does not matter. So the reachable tables are exactly those sums, with no negative numbers.

**What is free?** If you lower every `a` by 1 and raise every `b` by 1, the table stays the same. That is the only freedom. So there is a single dial to turn.

**Choose.** Turning it changes the number of moves by 3 − 2 = 1 per click, because there are 3 columns and 2 rows. So use the rows as much as possible. The smallest number in row 1 is 2 and in row 2 it is 3. So `a = 2, 3`, and what remains is `b = 0, 1, 0`. Total 6. With the dial turned the other way, `a = 0, 1` and `b = 2, 3, 2`, which is 8.

A question about long sequences of moves has become: one number, two ends, take the better one.

### Where the picture breaks

The chart can be shifted: add `t` to all `a` and subtract `t` from all `b`, and no fare changes. So the lists are not unique, even when the table is. Count **tables**, not pairs of lists.

### Mistakes and misconceptions

> [!watch] Filling only blocks with three known cells
> Corners 1, 2, 3, 5 of a 3 × 3 table have no block with three known cells. They are still inconsistent, since the fourth corner must be 4.

> [!watch] Losing the minus sign
> A clue says `a[i] + b[j] = value`. The search works with differences and finds `-b[j]`. If you return it as `b[j]`, the cell (1,3) becomes `0 - 4` instead of 4. Put the values back into the given cells and compare before you print.

> [!watch] Searching from a single row
> If two groups of rows and columns share no clue, a search from row 1 never reaches the second group. Its numbers stay unset, and contradictions there go unnoticed. Start again from each unseen row and column, with the value 0.

> [!watch] Copying the first block
> For `1 2 2 2 2 2` with `k = 2`, forcing the first block `1 2` costs 2 changes. The best costs 1.

> [!watch] One most common value for everything
> For `1 2 1 2 1 2` with `k = 2`, nothing needs changing. A global mode changes 3.

> [!watch] Proving only one direction
> "Every table `a[i] + b[j]` is valid" does not say that all valid tables look like this. If there were others, your completion could miss a solution and print "impossible". You also need: every valid table can be written in this form.

> [!watch] Adding up clues in `int`
> A chain of 200,000 clues, each up to 10^9, can lead to values near 2·10^14. The given numbers all fit, and the computed ones do not. Use `long long` for `a` and `b`.

### Check yourself

**1. Is** the table with rows `1 2` and `3 5` valid?

<details class="answer">
<summary>Compare the diagonals</summary>

No. The two diagonals must have the same sum, but `1 + 5 = 6` and `2 + 3 = 5`.

</details>

**2. How many** free numbers describe a valid 4 × 6 table?

<details class="answer">
<summary>Lists, less one shift</summary>

`4 + 6 − 1 = 9`. One of the ten numbers is not free, because adding 1 to all rows and subtracting 1 from all columns changes nothing.

</details>

**3. Every** block of 3 sums to the same. What is `a[7]` in terms of earlier entries?

<details class="answer">
<summary>Step back by k</summary>

`a[7] = a[4] = a[1]`. Moving the block by one place removes one number and adds one, and the sum stays the same.

</details>

**4. If** the common sum is also prescribed, what changes in E1?

<details class="answer">
<summary>Are classes still independent?</summary>

No. The k chosen values must add to the sum, which ties the classes together. You need a DP over classes.

</details>

**5. With no** clues, can the table be completed?

<details class="answer">
<summary>Choose anything valid</summary>

Yes, for example with zeros everywhere. Any two lists of numbers would do.

</details>

**6. Explain** why a contradiction must show up on a cycle.

<details class="answer">
<summary>Trees never clash</summary>

In a tree there is one route to each vertex, so no second value can appear.

</details>

### Change one thing

Ask for equal **XOR** across diagonals instead of equal sums. What is the description, and which lines of the search change?

**Book shelf.** [[book:ZTZ:92|Zeitz, pages 76–79]] works a problem where the structure of every valid sequence is deduced first. [[ADH-04.05]] introduced the habit on rings.

> [!pause] Before moving on
> Describe, prove both directions, then optimise. The last lesson describes what squaring does to circles.
