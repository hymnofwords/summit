---
id: SRC-07.02
title: "Ordering choices so bad branches fail early"
level: L3
hard: false
prereqs: [SRC-07.01]
cues: ["order of choices in backtracking", "most constrained first", "fail first", "fewest options first", "minimum remaining values", "sudoku solver", "exact cover", "choose the branching point", "variable ordering", "value ordering", "same search different order", "search with huge speed difference", "dead end found late", "constraint propagation", "forced move", "cell with one candidate", "try the most promising value first"]
---

> [!story] Packing the car boot
> Priya is loading the car for a holiday: five bags, a pair of shoes and one enormous cool box. She starts with the easy items, because they are quick. Bag, bag, bag, shoes. Then she lifts the cool box and sees that it does not fit. All four earlier choices were wasted, and now she must undo them one by one. Her brother loads the cool box first. If it does not fit, he knows in ten seconds, before anything else has been packed. If it fits, the small bags go into the gaps that remain. Both people try exactly the same set of arrangements. The difference is only *when* each one discovers a bad plan.

A backtracking search has two freedoms that do not change its answer: which decision to settle next, and in what order to try the options for it. The set of complete solutions stays the same. The number of partial solutions visited can differ by a factor of a thousand. This article gives one rule for the first freedom, "settle the most constrained decision first", and a second rule for the second, "for an optimisation, try the most promising option first".

### The picture: the hardest item goes in first

> [!picture] Fail early, not late
> A plan that cannot work is going to be found sooner or later. Every choice made before it is found is wasted. Order the decisions so that the impossible ones show up at the top of the tree.
>
> | In the car boot | In the search |
> |---|---|
> | an item (bag, shoes, cool box) | a decision (a cell, a column, a person to place) |
> | the places an item could go | the options for that decision |
> | an item with only one place that fits | a decision with one option: a forced move |
> | an item that fits nowhere | a decision with zero options: a dead end, found at once |
> | the cool box goes first | choose the decision with the fewest options |
> | undoing four bags | the wasted calls above the dead end |

![Two ways to load five items. Easy items first finds the problem at step five. The hardest item first finds it at step one.](img/boot.svg)

The trace below does this on a tiny problem. There are five columns to cover and seven sets, each set covering some columns. At each step the program counts, for every column that is still uncovered, how many sets could still cover it, and works on the column with the smallest count.

{{trace: SRC-07/mrv.trace.md}}

In step 1 columns 1 and 3 have two choices each and the others have three, so the search takes column 1. In step 2 column 3 has only one choice left, `B{3,4}`. The step after that is forced as well. A forced step costs nothing: there is nothing to try and undo. The order took us down the whole solution without a single wrong turn.

### The idea in plain words

**The rule for the next decision.** At each call, look at every decision that is still open and count how many options each has *right now*, given the choices made so far. Work on the decision with the fewest. This is called the *most constrained first*, *fewest options first*, or *fail first* rule. In constraint-solving books it is "minimum remaining values".

**Why the smallest count.** There are two effects, and both help.

1. **Zero options.** If some open decision has no options, the whole partial solution is dead. By checking every open decision, not only the one you were about to take, you find the dead end as early as possible. The exact-cover code does this: `if (count == 0) return 0;` fires before any set is chosen for another column.
2. **One option.** A decision with a single option has no branching at all. It is a forced move, and each forced move tightens the others, which often creates the next forced move. A chain of forced moves is the way a good sudoku solver goes through the "easy" part of a puzzle without ever guessing.

**The arithmetic of the branching.** A tree whose nodes have `b` children and depth `d` has about `b^d` leaves. If the choice of order cuts the branching factor at the top levels from 5 to 2, the tree is smaller by `(5/2)^k` at depth `k`. Ordering the decisions changes the *shape* of the tree, and the first few levels matter the most because everything below multiplies them.

**What it costs.** Choosing the most constrained decision means counting options for every open decision at every call. That is work. For a sudoku with 81 cells, one scan is 81 small operations. The scan is a good trade when the tree it shrinks is large, and a poor one when the tree is small anyway. A cheap middle path is a *static* order, decided once before the search, for example "settle the largest items first" or "take the lowest uncovered column". It misses the dynamic information, but costs nothing per call.

**The rule for the options.** The order in which the options of one decision are tried does not matter when the goal is to *count* every solution or to *prove* that none exists, because every option is visited anyway. It matters in two other cases.

- **Optimisation with a bound.** A good first answer tightens `best` early, so the bound from [[SRC-07.01]] cuts more. Try the option that looks best first: the cheapest edge, the heaviest item, the move that gets closer to the goal.
- **Search for any one solution, or for a capped count.** If the search stops at the first solution (or at the second, to test for uniqueness), the options most likely to succeed should come first.

### A tiny example by hand

Five columns, seven sets: `A{1,2}`, `B{3,4}`, `C{5}`, `D{1,3}`, `E{2,4,5}`, `F{4,5}`, `G{2}`. Count the ways to choose sets so that every column is in exactly one chosen set.

- **Fixed order, columns 1 to 5.** Column 1 is covered by A or D. After A, column 2 is already covered, so the next open column is 3: it needs B (D overlaps column 1). Then column 5 needs C. That is one cover. After D, column 2 needs E or G, and each of those has its own branches.
- **Fewest options first.** The trace above picks column 3 at step 2 because it has one option, where a fixed order would not look at it until later.

Both orders end with the same three covers: `{A,B,C}`, `{D,E}` and `{D,G,F}`. The difference is in the wasted calls. With five columns it does not show. With twenty columns and sixty sets, it does.

### The precise version

The skeleton is a scan that returns the index of the decision with the fewest options.

{{code: SRC-07/snippets.cpp region=most-constrained}}

Rules to remember:

1. **Count options now.** The count depends on the choices already made, so recompute it at every call. A count from the start of the search is stale after the first choice.
2. **Stop on zero.** If any open decision has zero options, return at once. Do not finish the scan and do not branch.
3. **Take a one-option decision at once.** If the scan sees a count of one, there is nothing to compare it with: it is the minimum. The contest versions below break out of the scan there.
4. **Ties are free.** If two decisions have the same count, either is fine. A tie-break by "which one touches more other decisions" helps a little, but a plain first-found rule is enough for contests.
5. **Undo exactly what you did.** The order of decisions changes from call to call, so the code must undo the *same* cell and the *same* digit it set in this call. Use local variables for the chosen cell, not global ones.

### Why it works

**In one breath.** The set of complete solutions does not depend on the order of decisions or options, so reordering cannot change the answer, only how much of the tree is visited.

**The full argument.** A solution is an assignment of an option to every decision such that all rules hold. Each call of the search fixes one decision `x` and loops over *all* its options that are still allowed. A complete solution assigns *some* option to `x`, and that option is among those allowed, because an allowed option is one that breaks no rule with the choices already made. So every complete solution that extends the current partial one lies below exactly one child. This is true for any choice of `x`.

By induction on the number of open decisions: with none open, the call counts one solution. With `k` open, the solutions below this call are the sum, over the options of `x`, of the solutions below each child, and each child has `k - 1` open decisions. The sum is the same for every `x`, because every solution is counted once, under the child that matches its option for `x`.

*Dead ends are real.* If an open decision has zero options, no solution extends the partial one, so returning 0 is correct. This is exactly why checking *all* open decisions for zero, not only the chosen one, is safe.

**Check on the tiny example.** Take column 3 first at step 2 of the trace. The two options for column 3 were `B` and `D`. `D` overlaps column 1, which is already covered, so only `B` is allowed. The one child `B` leads to the cover `{A,B,C}`; the option `D` has no cover below it, because it was never allowed.

### What it costs

The scan costs `O(open decisions × cost of counting options)` per call. For sudoku with bit masks, counting the options of a cell is one `popcount`, so a call costs about 81 operations. Fewer calls usually repay that many times over. The program below counted the calls on real sudoku puzzles.

{{code: SRC-07/order.run.md}}

The easy puzzle has 51 empty cells. Reading order makes 4,209 calls; most-constrained-first makes 52, almost one call per cell, because every step is forced. The published very hard puzzle shows a smaller gain, 49,559 against 10,102: there real guessing is needed, but the guesses are made at the cells with the fewest digits. Over 200 random puzzles, the average falls from about 59,500 calls to 136, and the worst case from 2.3 million to about 2,000. The worst case is where the ordering matters most. A reading-order solver that is fast on most puzzles can take seconds on one unlucky grid.

### Example problem E1: does this sudoku have exactly one solution?

> **Problem.** A 9 by 9 grid has some digits filled in (a digit from 1 to 9) and some empty cells (a dot). Print the number of ways to fill the empty cells so that every row, every column and every 3 by 3 box holds each digit exactly once, but print `2` if there are two or more.
>
> The output is one of `0` (no solution, or the given digits already break a rule), `1` (unique) or `2` (more than one).
>
> Sample input: the nine lines `53..7....`, `6..195...`, `.98....6.`, `8...6...3`, `4..8.3..1`, `7...2...6`, `.6....28.`, `...419..5`, `....8..79`. Sample output: `1`.

**Plan.**
1. **State.** Three arrays of bit masks, `rowUsed`, `colUsed`, `boxUsed`: bit `d` is set when digit `d` is already in that row, column or box. A digit is free in a cell when its bit is clear in all three.
2. **Given digits.** Place them first. If one clashes with another, print `0`.
3. **Order.** At each call, scan all empty cells and take the one with the fewest free digits. If some cell has none, the branch dies when the loop is empty.
4. **Cap.** Stop as soon as two solutions are found. The question asks only for 0, 1 or 2.

{{code: SRC-07/sudoku.teach.cpp region=solve}}

The program was compared with a plain reading-order search with the same cap. The 300 random puzzles are made from a full valid grid with shuffled digits, shuffled rows inside each band and shuffled columns inside each stack, with 5 to 45 cells blanked (sometimes fewer than 8), and in one test out of ten a digit is copied into a row neighbour to break a rule. The hand-made inputs include an empty grid, the easy puzzle above, a finished grid, the very hard puzzle, a grid where one cell has no digit left, and a grid with a repeated digit in a row.

**Cost.** Each call scans 81 cells. The table above shows how few calls are needed.

**Contest version.** The scan can break out as soon as a cell with 0 or 1 options is met, since nothing can beat that.

{{code: SRC-07/sudoku.contest.cpp region=snippet}}

### Example problem E2: counting exact covers

> **Problem.** There are `n` columns (numbers 1 to `n`) and `m` sets, each holding some columns. Count the ways to choose some of the sets so that every column is in exactly one chosen set.
>
> Limits: `1 <= n <= 20`, `1 <= m <= 60`.
>
> Sample input: `5 7` and the sets `2 1 2`, `2 3 4`, `1 5`, `2 1 3`, `3 2 4 5`, `2 4 5`, `1 2`. Sample output: `3`.

The three covers are `{A,B,C}`, `{D,E}` and `{D,G,F}` from the example above.

**Plan.**
1. **Masks.** Store each set as an `n`-bit mask. `covered` is the mask of columns already taken.
2. **Count.** For each uncovered column, count the sets that contain it and do not touch `covered`. Return 0 as soon as one count is zero.
3. **Branch.** Pick the column with the smallest count and add each of its fitting sets.

Each cover is found once: every exact cover has exactly one set that holds the chosen column, so it is reached through exactly one child.

{{code: SRC-07/xcover.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every subset of the sets (up to 14 of them). The random inputs have 1 to 8 columns and 1 to 14 sets. Half of them plant a real cover first, so that non-zero answers are common. The hand-made inputs include one column and one set, a column that no set holds, three single-column sets, two overlapping sets, duplicate sets and eight single-column sets.

**Cost.** One call scans `n` columns and up to `m` sets for each: `O(n·m)`. The number of calls is the size of the pruned tree.

**Contest version.** The simplest static order, "the lowest uncovered column", needs no scan and no counts. Group the sets by column once, then each call touches only the sets of one column.

{{code: SRC-07/xcover.contest.cpp region=snippet}}

This version is still correct, since the choice of column never changes the answer. It does less cutting than the counting version, but each call is cheaper. If the sets are well spread out, the two behave alike. If a few columns are covered by very few sets, the counting version can win by a lot. When unsure, measure the call counts as in the table above.

### Where the picture breaks

> [!picture] In the boot the worst item stays the worst
> In the boot the awkward item is easy to see and it stays awkward. In a search the "awkward" decision changes from call to call.
>
> | The boot says | The search must also handle |
> |---|---|
> | the cool box is the hardest item, always | the most constrained decision changes after every choice, so it is recomputed |
> | try the big items first and you are done | options only shrink as choices are added, so a decision that is loose now may become tight later |
> | the order never changes the contents of the boot | true for the answer: the same set of solutions is found in any order |
> | a good packer sees all items at once | the scan itself costs time; a cheap static order is sometimes the better deal |

The second row is worth a second look. As more choices are made, a decision can only lose options, never gain them. A decision that is the tightest now stays tight, and a loose one may become tight. That is why recomputing at every call pays.

### Mistakes and misconceptions

> [!watch] A stale count
> If the options of each decision are counted once before the search, the numbers are out of date after the first choice. The tightest decision then is not the one you pick. Count again at every call.

> [!watch] Undoing the wrong cell
> With a dynamic order, the cell chosen in one call differs from the cell in the next. If the undo step uses a variable that a deeper call has overwritten, the grid is left half-set. Keep the chosen cell in a local variable of that call.

> [!watch] Checking only the chosen decision for zero
> A different open decision may already be dead. If you notice it only when you reach it, many calls are wasted. Scan all open decisions and return as soon as one has no option.

> [!watch] Believing the order changes the answer
> It does not. When a program gives different answers for different orders, the pruning rule is unsafe (see [[SRC-07.01]]), or the undo step is wrong. Use the order change as a free test: both orders must agree.

> [!watch] Spending more on the scan than it saves
> On a small tree a scan at every call is overhead. Measure calls and time on a hard input before and after.

> [!watch] Forgetting that the cap makes the order matter
> If the search stops at the second solution, the first options tried decide how soon it stops. With no cap, every order visits the same solutions, but the cost still differs, because the dead ends are met at different depths.

> [!watch] Forgetting the original places after sorting
> You sort the weights `2 9 5` to `9 5 2`, because large ones should be tried first. The search takes the first one, and you print "item 1". In the input, the 9 is item 2. The total is right, only the list is wrong. Sort pairs of weight and original index.

### Check yourself

**1. Which column?** Uncovered columns 2, 4 and 5 have 3, 1 and 2 fitting sets. Which does the search branch on?

<details class="answer">
<summary>Show answer</summary>

Column 4, which has one fitting set. It is a forced move: taking it creates one child, and no other option has to be tried.

</details>

**2. Zero.** The counts are 2, 0 and 3. What does the search do?

<details class="answer">
<summary>Show answer</summary>

It returns 0 at once. The column with a zero count can never be covered, so no solution extends this partial choice. The other counts do not matter.

</details>

**3. Same answer?** Two programs solve the same sudoku, one in reading order and one most-constrained-first. Program A prints 1 and program B prints 0. What does that tell you?

<details class="answer">
<summary>Show answer</summary>

At least one of them has a bug. The order of cells cannot change the number of solutions. A likely cause is an undo that restores the wrong cell, or a mask that is not cleared after a failed branch.

</details>

**4. Count the calls.** For the sudoku with every cell forced (a puzzle solved by single options only), about how many calls does most-constrained-first make?

<details class="answer">
<summary>Show answer</summary>

One call for each empty cell plus one for the finished grid. Each call has exactly one option, so there is no branching. The easy puzzle in the table has 51 empty cells and 52 calls.

</details>

**5. When does option order matter?** You are finding the cheapest tour with a bound against `best`. Why try the cheapest outgoing edge first?

<details class="answer">
<summary>Show answer</summary>

A cheap first branch is more likely to lead to a good complete tour early. A small `best` makes the bound `cost + estimate >= best` cut more of the later branches. The set of tours visited is not different in kind, only the moment when `best` becomes small.

</details>

**6. Static or dynamic?** On one input the lowest-column order for exact cover makes 1.4 million calls and the counting order makes 9,000. Yet the counting order takes twice as long in total. Which would you use?

<details class="answer">
<summary>Show answer</summary>

Look at the time and the limit, not the call count. The counting order makes 150 times fewer calls yet takes twice as long, so each of its calls costs about 300 times more: the scan dominates. If the limit allows both, take the simpler static order. If a harder input could blow up the static order, keep the counting order. Test on the worst input you can build.

</details>

### Variants and extensions

- **Propagate forced moves.** After each choice, keep applying "a decision with one option takes it" until nothing is forced, before branching. This is how strong sudoku solvers work.
- **Hidden singles.** In sudoku, a digit that fits only one cell of a row is forced even if that cell has other candidates. The same idea in the exact-cover view is "a column with one fitting set".
- **Tie-breaking by degree.** Among decisions with the same count, take the one that touches the most other open decisions.
- **Value ordering by least damage.** Try first the option that removes the fewest options from the other decisions. It keeps the rest of the tree wide open for a solution.
- **Restarts.** If a search is stuck in a bad region, restart with a different random tie-break. Used in some solvers.

### What to practise next

- Take a search you wrote for [[SRC-04.02]] (N-queens) and try three orders of the rows. Count the calls.
- Continue with [[SRC-07.03]]: a search on a grid, where the bounds come from distance and parity.
- Put a call counter in any search with a pruning rule and try it with the choices in random order. The spread tells you how much the order matters for that problem.

### Quick recap

- With complete branching and valid cuts, reordering leaves the solution set unchanged. The first solution you print can change. If the task needs the smallest one, prove the order gives it or compare the solutions.
- Take the decision with the fewest options now; return at once if any decision has none.
- A forced move has one child. You still spend time finding it, applying it and undoing it when you return.
- The scan costs time per call, so a cheap static order is sometimes the better deal.
- For optimisation or capped searches, try the most promising option first.
