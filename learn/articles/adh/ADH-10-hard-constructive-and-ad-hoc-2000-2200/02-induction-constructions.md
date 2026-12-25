---
id: ADH-10.02
title: "Induction constructions"
level: L6
hard: false
prereqs: [ADH-10.01]
cues: ["induction construction", "recursive tiling", "L-tromino", "divide into quadrants", "build from smaller"]
---

> [!story] The tiler's hole
> A square courtyard has 8 × 8 cells. One cell holds a fountain. The tiler has only L-shaped stones that cover three cells. Can the rest be covered exactly, wherever the fountain stands?
>
> The number fits: 64 − 1 = 63 = 21 · 3. But fitting numbers prove nothing. Starting in a corner and laying stone after stone usually ends with a gap that has the wrong shape. A better plan begins with one stone in the **middle**.

### The picture: one stone makes four equal problems

> [!picture] Give every quarter its own hole
> Divide the yard into four quarters. Only one contains the fountain. Lay one stone so that it takes one cell from each of the three others.
>
> | In the courtyard | In the program |
> |---|---|
> | the yard | a board of size `2^k` |
> | the fountain | the missing cell |
> | the first stone at the centre | the piece that covers three centre cells |
> | a quarter with one cell already covered | the same problem with size `2^(k−1)` |
> | a yard of 1 × 1 | nothing left to do |

![The centre stone gives each of the three other quarters one covered cell](img/tromino.svg)

### The idea in plain words

**Construction by induction** means: suppose you can solve the smaller problem, and show how to build the larger one from it. The program is a recursion, and the proof has the same shape as the program. The difficult part is to choose the statement so that the smaller problems really are of the **same kind**. Here the statement must say "with a hole in **any** place".

### A tiny example by hand

A 2 × 2 board with one hole is a single stone. A 4 × 4 board needs one stone in the middle and then four boards of size 2.

{{trace: ADH-10/tromino.trace.md}}

> [!pause] Predict first
> How many stones does a board of size 16 need?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `(256 − 1)/3 = 85`. Or from the recursion: `1 + 4·21 = 85`.
>
> </details>

Look at the 4 × 4 board with the hole in the upper left corner. The four centre cells are (1,1), (1,2), (2,1) and (2,2), counted from 0. The hole lies in the upper left quarter, so the first stone covers (1,2), (2,1) and (2,2). Now each quarter has exactly one cell that must not be covered any more: the hole or a cell of the first stone. Each quarter is a 2 × 2 board with one hole.

### The precise version

**Statement S(k).** A board of `2^k × 2^k` cells with one missing cell, at any place, can be covered by L-stones.

1. For `k = 0` the board consists only of the missing cell. Nothing is laid.
2. For larger `k`, divide it into four quarters of size `2^(k−1)`. At the centre, each quarter has one corner cell.
3. Lay a stone over the three corner cells that belong to the quarters **without** the hole.
4. Solve each quarter. Its missing cell is the real hole or the corner cell just covered.

{{code: ADH-10/tromino.teach.cpp region=solve}}

The loop variable `q` counts the quarters 0 to 3. `q / 2` tells upper or lower half, `q % 2` left or right half. The cell `(cr, cc)` is the corner of the quarter at the centre. The first loop lays the stone, the second one solves the quarters.

The variable `id` numbers the stones. It is passed by reference, so that each stone in the whole recursion gets its own number. `piece` keeps the number of the central stone while the recursion raises `id`.

### Why it works

**In one breath.** The central stone turns one board with a hole into four smaller boards with a hole.

**In more detail.** The three centre cells of the quarters without the hole form an L, because the four centre cells form a 2 × 2 square and one of them is left out. So the stone fits. After it, every quarter has exactly one cell that is missing or covered. By `S(k − 1)`, each quarter can be completed. The quarters do not overlap and cover the whole board. So `S(k)` holds, and by induction it holds for every `k`.

A by-product: `4^k − 1` is always divisible by 3.

**Check on the tiny example.** For `k = 1` the quarters have size 1, and the central stone is the only one. ✓

### What it costs

There are `(4^k − 1)/3` stones, and each needs constant work. So the time is proportional to the number of cells. The depth of the recursion is only `k`.

### Example problem E1: the courtyard

> **Problem.** Given `k` and the position of the missing cell, cover the board with L-stones and print the board with a number for each stone.
>
> Limits in the local tests: `k ≤ 5`, the hole at any place.
>
> Example: `k = 1` with the hole at (0, 0) gives the rows `0 1` and `1 1`.

**From first reading to a plan.** Powers of two and the words "any cell" point to a division into halves. The size of the output is the number of cells, so linear time is required and possible.

**Testing.** Each solution is checked, not compared: every stone number appears exactly three times, the three cells form an L, and only the hole stays 0. A checker is the only useful test here, since there are many correct coverings.

{{code: ADH-10/tromino.contest.cpp region=snippet}}

### Choosing the right statement

Suppose you try to prove only: "With the hole in the **corner**, the board can be covered." The central stone leaves quarters whose holes lie at the centre of the big board. For each quarter, that is again a corner. So this weaker statement also works by itself.

Now try "with the hole in the **middle**". The quarter with the hole has it in its corner, not in its middle. The induction breaks. You must either prove the more general statement or two statements together.

A general rule: **if the step fails because the smaller problem is slightly different, make the statement stronger.** It sounds odd that a stronger statement is easier to prove. But in the induction you also get to **use** the stronger statement.

> [!pause] Quick check
> You want to show that a certain sum is below 2, and the step from `n` to `n + 1` fails, since "below 2" plus a positive number may exceed 2. What helps?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A sharper claim, for example "the sum is at most `2 − 1/n`". Now there is room for the next term: the claim for `n` leaves `1/n` free.
>
> </details>

### Four ways to grow a construction

**From n to n + 1.** Solve for `n` and insert one new element. Example: a list of all orders of 1 … n, in which neighbours differ by one swap. Put `n + 1` into every place of each old order, once from right to left and once from left to right.

**From n to n + 2 or n + 4.** Solve the small cases by hand and add a block. Example: give each of the numbers 1 … n a sign so that the total is 0. Four numbers in a row `a, a+1, a+2, a+3` cancel with the signs `+ − − +`. So a solution for `n` gives one for `n + 4`. The bases are `n = 3` (`1 + 2 − 3`) and `n = 4`.

**From n to 2n.** Copy and change. Example: the **Gray code**, a list of all bit strings of length `n` in which neighbours differ in one bit. Write the list with 0 in front, and then the list **backwards** with 1 in front. At the seam only the first bit changes.

**By removing something special.** In a tree, take away a leaf, solve the rest, and put the leaf back. In a graph, take away a vertex of small degree. The first step is often hidden: prove that such a vertex always exists.

### Where the picture breaks

> [!picture] Where the tiler differs
> The recursion is a plan for the proof and need not be the order of work.
>
> | The picture suggests | What is true |
> |---|---|
> | the yard can have any size | a board of 5 × 5 with a hole works for some places only; the method needs powers of two |
> | the hole is a nuisance | without it the area is not divisible by 3, and nothing works |
> | one starting case is enough | a step from `n` to `n + 4` needs four starting cases |
> | the solution is unique | usually there are many; a judge needs a checker |

### Mistakes and misconceptions

> [!watch] Laying the first stone in the wrong quarter
> If the stone covers the corner of the quarter **with** the hole, that quarter has two missing cells and another has none. The count is no longer divisible by 3, and the recursion ends with cells it cannot cover.

> [!watch] Forgetting starting cases
> The step "from n to n + 4" with only the case `n = 4` proves the claim for 4, 8, 12, … The case 3 gives 3, 7, 11, … Check that every `n` that should work can be reached.

> [!watch] Using the step where it does not apply
> The signs `+ − − +` need four new numbers in a row. From `n = 1` you reach 5, but `n = 1` has no solution, so nothing is proved about 5. Indeed the sum 15 is odd, and no signs work.

> [!watch] Resetting the stone number
> If `id` is passed by value, the quarters use the same numbers. The board looks covered, but the checker finds six or more cells with one number.

> [!watch] Confusing rows and columns
> `cr` is computed from `q / 2` and `cc` from `q % 2`. If they are exchanged, a hole on the diagonal still works, and tests with the hole at (0, 0) pass. Test holes off the diagonal.

> [!watch] Proving with an example
> "It works for 2, 4 and 8, so it always works" is a guess. The step from any `k − 1` to `k` is the proof, and it is also the program.

> [!watch] Copying large boards in the recursion
> A board of size 2^10 has about a million cells, and the recursion makes 349,525 calls. If the board is passed **by value**, each call copies it: more than 3·10^11 cells. The picture is right for size 8 and never appears for 1024. Pass a reference, the corner of the part and its size.

### Check yourself

**1. Predict.** How deep is the recursion for a board of size 1024?

<details class="answer">
<summary>Answer</summary>

10 levels below the first call, since `2^10 = 1024`.

</details>

**2. Compute by hand.** A 4 × 4 board has the hole at (3, 0). Which cells does the first stone cover?

<details class="answer">
<summary>Answer</summary>

The hole is in the lower left quarter. The stone covers (1, 1), (1, 2) and (2, 2).

</details>

**3. True or false.** A 6 × 6 board with one hole can be covered.

<details class="answer">
<summary>Answer</summary>

False. The other 35 squares would have to be covered by stones of 3, and 35 is not divisible by 3.

</details>

**4. Compute by hand.** Write the Gray code for 2 bits and build the one for 3 bits.

<details class="answer">
<summary>Answer</summary>

`00, 01, 11, 10`. For 3 bits: `000, 001, 011, 010` and then backwards with 1: `110, 111, 101, 100`.

</details>

**5. Find the bug.** A proof says: "Remove any vertex of the tree, solve the rest, add the vertex again."

<details class="answer">
<summary>Answer</summary>

Removing an inner vertex cuts the tree into several parts, so the rest is no longer a tree. Remove a leaf.

</details>

**6. What changes if.** you need signs for 1 … n with total 1 instead of 0?

<details class="answer">
<summary>Answer</summary>

The same step by 4 works. The bases are `n = 1` (`+1`) and `n = 2` (`−1 + 2`). So it works for `n ≡ 1, 2 (mod 4)`, where the sum is odd.

</details>

**7. Explain it back.** Why is it easier to prove "a hole anywhere" than "a hole in the middle"?

<details class="answer">
<summary>Answer</summary>

Because the smaller boards have their holes in various places. The step may use only what the statement promises.

</details>

### Change one thing

The yard has 2^k × 2^k cells, but the missing cell is not given: you may choose it yourself. Predict what becomes easier.

Nothing in the program. Choose a corner and use the same recursion. With a corner, all four quarters look alike apart from rotation, so you could even copy one solved quarter four times.

### Quick recap

- Assume the smaller problem is solved, and build the larger one from it.
- The program is the proof read as a recursion.
- If the step does not fit, make the statement stronger.
- Count the starting cases: a step of size `s` needs `s` of them.
- Test constructions with a checker, not by comparing outputs.
