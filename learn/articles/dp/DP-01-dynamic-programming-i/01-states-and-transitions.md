---
id: DP-01.01
title: "States and transitions"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["states and transitions", "dynamic programming", "what is a state", "what is a transition", "dp state", "dp table", "recurrence relation", "optimal substructure", "overlapping subproblems", "best sum with no two neighbours", "choose or skip", "number triangle", "maximum path sum in a triangle", "base case", "answer from smaller answers", "bottom-up table", "think of the last decision", "exhaustive recursion is too slow"]
---

> [!story] The save file
> You are playing a long game with save points. Every time you save, the file records exactly the things you need to carry on: your level, your health, the items in your bag. It does not record how you got there. If two different routes lead to the same level, health and bag, the two saves are the same file, and from that moment the game does not care which route you took. Now suppose the game asks you a question at every save point: "what is the best score you can still reach from here?" You answer it once, write the answer on the save, and never work it out again. Dynamic programming is that habit. A **state** is the content of one save file. A **transition** is the step from one save to the next. The table of answers is the shelf of saves.

Most of the work in a dynamic programming problem is not code. It is deciding what goes into the save file. The code that fills the table is short and nearly mechanical once the state is right. This section builds the vocabulary and the two basic moves on two small problems: choosing numbers with no two neighbours, and walking down a triangle of numbers. The next sections add the table versus recursion choice ([[DP-01.02]]), counting problems ([[DP-01.03]]), minimum-cost problems ([[DP-01.04]]) and more.

### The picture: a shelf of saved games

> [!picture] A shelf of saves
> A dynamic programming table is a shelf where every slot holds the answer to one question.
>
> | With the saved games | In dynamic programming |
> |---|---|
> | the content of one save file | a **state**: the few facts that describe where you are |
> | the question "best score still reachable from here" | the **value** stored for that state |
> | the step from one save to the next | a **transition** |
> | the very first save, before any move | the **base case** (a state whose value you know without any step) |
> | the last save, where the game is won | the state that holds the **answer** |
> | two routes that reach the same save | two different histories that share one state, so one stored value serves both |
> | loading a save instead of replaying the game | reading a table cell instead of recomputing |

![A row of six numbers, 2 7 9 3 1 8, above a table of seven cells holding 0, 2, 7, 11, 11, 12 and 19. A note says that each table cell is the larger of skipping the number or taking it plus the cell two to the left.](img/board.svg)

The picture shows the first problem of this section. The numbers are `2 7 9 3 1 8`. The task is to pick some of them, never two that stand next to each other, with the largest possible sum. The table below the row has one cell for each prefix of the row: `best[i]` is the largest sum you can reach using only the first `i` numbers. The trace fills the table from left to right and shows the two candidates for each cell.

{{trace: DP-01/pick.trace.md}}

Look at the row for `i = 4`. The fourth number is 3. Skipping it keeps the old best of 11. Taking it gives `3 + best[2] = 3 + 7 = 10`, which is worse. So `best[4] = 11`. Look at `i = 6`. The sixth number is 8. Taking it gives `8 + best[4] = 19`, far better than skipping it (12). Every cell is the winner of a contest between two numbers that are already on the shelf.

### The idea in plain words

**Break the problem at the last decision.** To solve a problem about a row of `n` things, look at the last thing and ask what happened to it. Here: either the last number is picked or it is not. If it is not picked, what is left is the same problem on `n - 1` numbers. If it is picked, its left neighbour must be skipped, so what is left is the same problem on `n - 2` numbers, plus the value of the last number. In both cases the leftover is a smaller copy of the original problem. That is the whole idea of dynamic programming: a big question splits into a few smaller questions of the same kind, and the answer is built from their answers.

**A state is a question; its value is the answer.** The question "what is the best sum using only the first `i` numbers" has one parameter, `i`. So the state is `i` alone, and there are `n + 1` states. Writing the state down as a sentence is the most useful habit in this whole topic. If you can say in one sentence what `best[i]` means, the recurrence nearly writes itself. If you cannot, no amount of code will help.

**A transition is a rule that fills one cell from earlier cells.** For this problem it reads: `best[i] = max(best[i-1], a[i] + best[i-2])`. The first term is the "skip" branch and the second is the "take" branch. The word *max* appears because we want the largest sum and the two branches are the only possibilities.

**The base case anchors the table.** With zero numbers the best sum is 0. With one number it is `max(0, a[1])`, because choosing nothing is allowed. In the code this falls out of treating `best[-1]` as 0 whenever the "take" branch looks two cells back from the start.

**Why a table at all.** Writing the recursion directly (try everything) is easy and correct. But it asks the same question again and again: `best[3]` is needed by both `best[4]` and `best[5]`. The table stores each answer once. The run table under the heading What it costs shows how large the difference is.

**Order of filling.** Each cell depends only on cells to its left, so we fill from left to right. In general you must fill the cells so that every cell is computed after the cells it needs. For a row that is the natural order. For a triangle it is bottom row first.

### A tiny example by hand

Numbers: `2 7 9 3 1 8`. Take `best[0] = 0`.

- `i = 1`, number 2. Skip: `best[0] = 0`. Take: `2 + 0 = 2` (there is no cell two to the left, so we add 0). `best[1] = 2`.
- `i = 2`, number 7. Skip: `best[1] = 2`. Take: `7 + best[0] = 7`. `best[2] = 7`.
- `i = 3`, number 9. Skip: `best[2] = 7`. Take: `9 + best[1] = 11`. `best[3] = 11`.
- `i = 4`, number 3. Skip: 11. Take: `3 + best[2] = 10`. `best[4] = 11`.
- `i = 5`, number 1. Skip: 11. Take: `1 + best[3] = 12`. `best[5] = 12`.
- `i = 6`, number 8. Skip: 12. Take: `8 + best[4] = 19`. `best[6] = 19`.

The answer is 19. To see which numbers were picked, walk back from the end: `best[6]` came from taking 8, so jump to `best[4]`; that equals `best[3]`, so 3 was skipped; `best[3]` came from taking 9, so jump to `best[1]`; that came from taking 2. The picked numbers are 2, 9 and 8, with sum 19.

### The precise version

First, the version that tries everything. From position `i` onward, either skip number `i` and continue at `i + 1`, or take it and continue at `i + 2`.

{{code: DP-01/snippets.cpp region=exhaustive-pick}}

Now the table version. It answers exactly the same question, but each state is computed once.

{{code: DP-01/snippets.cpp region=best-pick}}

The recipe for any dynamic programming solution, in six rules:

1. **Say what a state means in one sentence.** For example: "`best[i]` is the largest sum using only the first `i` numbers." Write it as a comment above the table.
2. **List the choices at the last (or first) step.** Every possible way the story can end must be covered, and no way twice.
3. **Write the transition.** Each choice turns into one term, and the terms are combined with `max`, `min` or `+`, depending on what the question asks for.
4. **Set the base cases.** They are the states whose value you know with no step at all.
5. **Fill the table in an order that respects the dependencies.** Every cell must be ready before it is read.
6. **Read the answer from the state that means "the whole problem".** Often that is the last cell, but not always.

A table can have more than one coordinate. Here is the second problem: a triangle of numbers, one number in the top row, two in the next, and so on. You start at the top, and at each step move to one of the two numbers directly below. The state is a cell `(r, c)`, and its value is the best sum of a walk that starts at that cell and goes down to the bottom row. The transition is `t[r][c] += max(t[r+1][c], t[r+1][c+1])`: you add the better of the two cells below. The table is filled from the bottom row upwards.

{{code: DP-01/snippets.cpp region=triangle}}

### Why it works

**In one breath.** The best answer for a state can be found by looking only at the best answers of the smaller states it depends on, because any choice that is part of the best solution leaves behind a solution to the smaller problem that must itself be the best.

**The full argument.** Two properties make dynamic programming correct.

*Property 1: optimal substructure.* Take the row problem on the first `i` numbers and any best solution `S` of it. Look at number `i`. If `S` does not use it, then `S` is a valid choice for the first `i - 1` numbers. It must also be a best one there: if some choice `T` on `i - 1` numbers had a larger sum, then `T` would also be valid for `i` numbers (it never uses number `i`), and it would beat `S`, which contradicts the choice of `S`. So the value of `S` is `best[i-1]`. If `S` does use number `i`, it cannot use number `i - 1`. Remove number `i` from `S`; what remains is a valid choice on the first `i - 2` numbers. Again it must be a best one there: if a better choice `T` on `i - 2` numbers existed, adding number `i` to `T` is still valid (number `i - 1` is not used) and gives a larger sum than `S`. So the value of `S` is `a[i] + best[i-2]`. Every best solution falls in one of the two cases, so `best[i]` is the larger of the two values. The two values are both achievable (take the best of the smaller problem and, in the second case, add number `i`), so the maximum is exactly `best[i]`. For the first number, the second case reads `a[1] + best[-1]`, and we treat `best[-1]` as 0.

*Property 2: the states are enough.* The statement "the best sum using the first `i` numbers" depends on the numbers and on `i` and on nothing else. In particular it does not depend on which of the earlier numbers were picked, because we only look at whether number `i - 1` is used, and that information has already been folded into the two cases. If the rule were different, say "no three picked numbers in a row", knowing `i` alone would not be enough: we would have to remember how many of the last numbers were taken. This is the first sign of the main skill: **a state must contain everything the future depends on, and nothing else.**

*The triangle.* The same argument works. The best walk from cell `(r, c)` goes first to `(r+1, c)` or to `(r+1, c+1)`. After the first step the rest of the walk must be a best walk from the cell it moved to, or we could swap in a better rest. So the value of `(r, c)` is its own number plus the larger of the two values below. On the bottom row there are no cells below, so the value is the cell's own number.

**Check on the tiny example.** For `2 7 9 3 1 8` the recurrence gave `0, 2, 7, 11, 11, 12, 19`. Check the last cell by brute force: the best choice is 2, 9, 8 (sum 19). Any choice with sum 20 or more would need at least three numbers from a row of six with no two neighbours, and the only such choices are positions `1 3 5`, `1 3 6`, `1 4 6` and `2 4 6`, with sums 12, 19, 13 and 18. So 19 is the best. The table agrees.

### What it costs

The table has `n + 1` cells and each cell takes constant work, so the time is `O(n)` and the memory is `O(n)`. Since a cell reads only the two cells before it, the memory can drop to two variables (this is the contest version in the example below). For the triangle with `n` rows there are about `n²/2` cells, each with constant work, so the time and memory are `O(n²)`.

The try-everything recursion has no such bound. The run below counts how many times the recursive function is called on random rows of numbers, next to the steps of the table.

{{code: DP-01/blowup.run.md}}

At `n = 40` the plain recursion makes more than half a billion calls, which takes seconds, while the table does 40 steps. Each extra 5 numbers multiplies the calls by about 11, which is exponential growth, while the table grows by 5 steps. That gap is why dynamic programming exists.

Value ranges: with `n` numbers each up to `10^9`, sums reach `10^9 · n`. For `n = 10^5` that is `10^14`, which needs `long long`. Use `long long` for every value in a dynamic programming table unless the limits plainly allow `int`.

### Example problem E1: no two neighbours

> **Problem.** You are given `n` integers (they may be negative). Choose some of them, possibly none, so that no two chosen numbers are neighbours in the list. Print the largest possible sum.
>
> Limits: `1 <= n <= 10^5`, `|a_i| <= 10^9`.
>
> Sample input: `5` and `2 7 9 3 1`. Sample output: `12`.

In the sample, picking 2, 9 and 1 gives 12. Picking 7 and 3 gives 10. Picking 7 and 1 gives 8. Nothing beats 12.

**Plan.**
1. **State.** `best[i]` is the largest sum using only the first `i` numbers, with the empty choice allowed.
2. **Transition.** `best[i] = max(best[i-1], a[i] + best[i-2])`, with `best[0] = 0` and the second term counted as `a[1]` for `i = 1`.
3. **Answer.** `best[n]`.

{{code: DP-01/nonadj.teach.cpp region=solve}}

Negative numbers are handled for free. If every number is negative, skipping always wins and the answer is 0, the empty choice. This is the reason the base case is 0 and not the first number.

The program was compared with a slow one that tries every subset of the numbers, rejects the subsets in which two chosen positions are neighbours (it checks `mask & (mask >> 1)`), and keeps the largest sum. The random inputs have 1 to 12 numbers from the range -9 to 9, in three modes: all non-negative, all non-positive, and mixed. The hand-made inputs include one positive and one negative number, two numbers, `5 1 5`, four negative numbers, the sample, six ones, `10 -100 10`, and `4 1 1 9 1 1 4`.

**Cost.** `O(n)` time and memory.

**Contest version.** Keep only the last two values in two variables.

{{code: DP-01/nonadj.contest.cpp region=snippet}}

### Example problem E2: the number triangle

> **Problem.** A triangle has `n` rows; row `r` holds `r` integers. Start at the single number in the top row. At each step move to the number directly below or the one below and to the right. Print the largest possible sum of the numbers on a walk from the top to the bottom row.
>
> Limits: `1 <= n <= 1000`, `|value| <= 10^6`.
>
> Sample input: `4` and the rows `3`, `7 4`, `2 4 6`, `8 5 9 3`. Sample output: `23`.

In the sample the best walk is `3, 7, 4, 9` with sum 23. The 4 in row 3 sits below and to the right of the 7, and the 9 sits below and to the right of that 4. The walk `3, 4, 6, 9` gives only 22, and `3, 7, 2, 8` gives 20.

**Plan.**
1. **State.** `t[r][c]` is the best sum of a walk that starts at that cell and goes down.
2. **Transition.** Add the larger of the two cells below. The last row stays as it is.
3. **Answer.** The top cell.

{{code: DP-01/triangle.teach.cpp region=solve}}

The program was compared with a slow one that follows every walk from the top by plain recursion and keeps the best sum. The random inputs have 1 to 9 rows with numbers from -9 to 9, in the same three modes as before. The hand-made inputs include a single positive and a single negative number, two rows, the sample triangle, four rows of negative numbers, four rows of ones, a triangle with a -100 in the middle, a five-row triangle, and two rows of zeros.

**Cost.** `O(n²)` time. The teaching version edits a copy of the triangle in place, so memory is `O(n²)`; the contest version keeps one row.

**Contest version.** Process the rows from the bottom and keep one row of best values.

{{code: DP-01/triangle.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the saved games stop helping
> The save file is a good picture of "remember what you need". It is less good in three places.
>
> | The saved games say | What the program must also handle |
> |---|---|
> | a save file records everything needed to carry on | the state you choose might leave something out; then two histories that look the same are in fact different, and the table gives wrong answers. Checking this is your job |
> | you save while playing forward | the table is often filled in the order that suits the dependencies, which can run backwards (the triangle is filled from the bottom row up) |
> | each save has one score | some problems need a pair of numbers per state (a best and a count) or several states per position, which comes in the next sections |
> | a save can be loaded any number of times | a table cell is read as often as needed, but it must be written before it is read; a wrong order of loops reads empty cells |

### Mistakes and misconceptions

> [!watch] Writing the code before the sentence
> If you cannot say what `best[i]` means in one sentence, stop. Write the sentence first. Many wrong dynamic programming solutions come from a table whose meaning changed halfway through the code.

> [!watch] Forgetting that skipping is allowed
> A common slip is to force the "take" branch for a negative number or to start the table with the first number instead of 0. The empty choice is a valid solution, so the base case is 0.

> [!watch] Reading a cell that is not filled yet
> `best[i-2]` for `i = 1` points before the table. Either shift the indices by one so that `best[0]` is the empty prefix, or handle `i = 1` as a special case. Reading outside the table is undefined behaviour in C++.

> [!watch] Using `int` for sums
> Sums of up to `10^5` numbers of size `10^9` do not fit in 32 bits. Make every table cell `long long`.

> [!watch] Mixing "best using the first i" with "best ending at i"
> These are two different states with different transitions. The first lets the last numbers be skipped; the second forces number `i` to be taken. Mixing them within one table gives answers that are sometimes right.

> [!watch] Believing dynamic programming is only for tables of numbers
> The idea is to answer each question once and reuse the answer. The table is one way to store answers. A later section shows the same idea written as recursion with a memory ([[DP-01.02]]).

> [!watch] Taking the largest number first
> In the row `4 5 4` the 5 is the largest. If you take it, both neighbours are forbidden, and you end with 5. The two 4s give 8. A good first choice can destroy two others. Let the table compare "take" and "skip" at each place.

### Check yourself

**1. State sentence.** Write the meaning of `best[i]` for the "no two neighbours" problem in one sentence. Then say how many states there are.

<details class="answer">
<summary>Show answer</summary>

"`best[i]` is the largest sum of a valid choice that uses only the first `i` numbers, the empty choice included." There are `n + 1` states, `i = 0` to `n`.

</details>

**2. The transition.** In `best[i] = max(best[i-1], a[i] + best[i-2])`, which term is the case where number `i` is not picked, and why does the other term use `i - 2`?

<details class="answer">
<summary>Show answer</summary>

The first term is "not picked": the rest is the same problem on `i - 1` numbers. The second term is "picked": number `i - 1` is then forbidden, so what is left is the problem on the first `i - 2` numbers.

</details>

**3. Hand run.** Fill the table for the row `4 1 1 9`.

<details class="answer">
<summary>Show answer</summary>

`best = 0, 4, 4, 5, 13`. For `i = 3` the take term is `1 + best[1] = 5`; for `i = 4` it is `9 + best[2] = 13`. The best choice is 4 and 9.

</details>

**4. All negative.** What does the program print for `-3 -1 -4`, and why?

<details class="answer">
<summary>Show answer</summary>

It prints 0. Skipping always beats taking a negative number, and the empty choice is allowed.

</details>

**5. Triangle by hand.** Rows `1`, `2 5`, `4 1 8`. What is the best walk, and which cell values does the bottom-up table hold?

<details class="answer">
<summary>Show answer</summary>

Bottom row stays `4 1 8`. Row 2 becomes `2 + max(4, 1) = 6` and `5 + max(1, 8) = 13`. The top becomes `1 + max(6, 13) = 14`. The best walk is `1, 5, 8`.

</details>

**6. Spot the bug.** A student writes `best[i] = max(best[i-1], a[i] + best[i-1])`. Why is it wrong?

<details class="answer">
<summary>Show answer</summary>

The take branch uses `best[i-1]`, which may have used number `i - 1`, so two neighbours can be picked. The take branch must look two cells back, where number `i - 1` is guaranteed unused.

</details>

### Variants and extensions

- **Pick with a gap larger than one.** If chosen numbers must be at least `k` positions apart, the take term becomes `a[i] + best[i - k]`.
- **Pick exactly** `m` **numbers.** Add a second coordinate to the state: `best[i][j]` is the best sum using the first `i` numbers with exactly `j` chosen ([[DP-01.09]] covers states with two coordinates).
- **Houses in a circle.** The first and last numbers are now neighbours. Solve twice, once without the first number and once without the last, and take the larger answer.
- **Counting instead of maximising.** Replace `max` with `+` and the question with "how many choices". The next sections do this ([[DP-01.03]]).
- **Triangle with paths up and down.** If the walk may also go sideways, the order of filling is no longer simple. That is the border where shortest-path methods take over ([[GR-04]]).

### What to practise next

- Go on to [[DP-01.02]] to see the same idea as recursion with a memory, and when each form is the better choice.
- Fill the table by hand for three random rows of five numbers, and check against all subsets.
- Change the rule to "no three picked numbers in a row" and decide what the state needs to hold.

### Quick recap

- A state is a short description of where you are; its value is the answer to one question about that situation.
- A transition builds the value of a state from the values of smaller states by looking at the last decision.
- The recipe: say the state in one sentence, list the choices, write the transition, set the base case, fill in a safe order, read the answer.
- The table version does each question once, so it takes `O(n)` where the try-everything recursion takes exponential time.
- A state must hold everything the future depends on, and nothing more.
- Use `long long` for table values and treat the empty choice as a valid answer when it is.
