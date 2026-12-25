---
id: DP-01.09
title: "Writing what the state means before coding"
level: L3
hard: false
prereqs: [DP-01.01, DP-01.03, DP-01.04, DP-01.08]
cues: ["writing what the state means", "design the state first", "state sentence", "dp checklist", "how to find the state", "state too small", "state too big", "split into exactly k blocks", "cost of a block", "dp with two parameters", "number of blocks as part of the state", "painting a fence with no three the same", "same and different states", "check the state before coding", "dp design recipe", "which facts does the future depend on", "answer cell"]
---

> [!story] The labelled boxes
> When you move house, the experienced packer writes a short sentence on every box before taping it shut: "kitchen, glasses, fragile, top". The beginner skips the label and finds, at the new house, that nobody can say where the box goes or whether it can be stacked. A dynamic programming state is the label on a box of answers. "`best[i][j]` is the smallest cost of cutting the first `i` numbers into exactly `j` blocks." With a sentence like that on every cell, the rest of the work is almost mechanical: each cell is filled from cells whose labels say what they hold. Without the sentence, you find yourself changing the meaning of a table half way through the code, and the answers are wrong in ways that are hard to see.

The previous sections gave you the pieces: states of one coordinate, of two coordinates, of a number, of a cell, of a small set of situations. This last section is about the skill that ties them together: deciding, **before writing any code**, what the state is, what its value means, and what the transition is. You will use a short checklist on two problems. The first needs two numbers in the state (how many numbers are used, how many blocks are made). The second needs a state that is not a position at all, but a fact about the last two items.

### The picture: a label on every box

> [!picture] A box with a label
> Every cell of the table is a box, and the label says what is inside.
>
> | When packing | In dynamic programming |
> |---|---|
> | the room a box belongs to | the **coordinates** of the cell: which sub-problem it is |
> | the label sentence | the **state sentence**: what the value of the cell means, in words |
> | what is inside | the **value** |
> | "I need a glass from the kitchen box" | a **transition**: the cell reads other cells by their labels |
> | the box labelled "everything, final" | the **answer cell** |
> | an empty box labelled "nothing yet" | the **base case** |
> | a box nobody ever opens | a state that is never used; it can be dropped to save time |
> | a label that was changed while packing | a table whose meaning changed in the middle of the code; the usual cause of wrong answers |

![The numbers four, one, two, three cut into three blocks. The first block is the number four with sum four and cost sixteen. The second block holds one and two with sum three and cost nine. The third block is the number three with cost nine. A formula says that the last block runs from the cut position plus one to i, and the total is thirty-four.](img/splits.svg)

The picture shows the first problem of this section. The numbers `4 1 2 3` are cut into exactly three blocks, and a block costs the square of its sum. The cut `4 | 1 2 | 3` costs `16 + 9 + 9 = 34`. The trace builds the whole table for this small case.

{{trace: DP-01/split.trace.md}}

Read the table by its label: `cost[j][i]` is the smallest cost of cutting the first `i` numbers into exactly `j` blocks. A dash means "impossible": one cannot cut 1 number into 2 blocks. The line below the table works out one cell in full. For `cost[2][4]` the last block can be `3`, `2 3` or `1 2 3`, and for each the rest is a cell of the row above. The best of the three is 50.

### The idea in plain words

**A checklist before any code.** Write down the answers to these six questions. If you cannot answer one, you do not yet have a solution.

1. **State.** What are the parameters that name a sub-problem? (For the blocks: `i` and `j`.)
2. **Meaning.** In one sentence, what does the value of a state mean? (For the blocks: the smallest cost for the first `i` numbers in exactly `j` blocks.)
3. **Transition.** Which choice happens last (or first) and what smaller states does it leave? (The last block, from `cut + 1` to `i`.)
4. **Base cases.** Which states have a known value without any choice? (`cost[0][0] = 0`, and the other cells of row 0 are impossible.)
5. **Order.** In which order can the cells be filled so that each one's inputs are ready? (By `j`, then by `i`: row `j` needs only row `j - 1`.)
6. **Answer and cost.** Which cell holds the answer, and how many states times how many choices is the work? (`cost[k][n]`; `k · n` states, up to `n` choices each: `O(k n²)`.)

**What goes into the state.** The state must contain all the information about the past that the future depends on. If two histories lead to the same state but allow different futures, the state is too small, and the table is wrong. If two states always allow the same futures, they can be merged, and the table is bigger than needed. The two ways to be wrong are not symmetric: a too small state gives wrong answers, a too big one gives slow answers.

**Test for a too small state.** Take the transition and ask: "to compute this cell, do I need to know something that is not in the label?" For the blocks, to cut the first `i` numbers into blocks we do not need to know where the earlier cuts were, only how many blocks have been made. So `j` must be in the state. Without `j`, a single number per prefix cannot tell the cost of "exactly `k` blocks" apart from "any number of blocks".

**Test for a too big state.** Ask: "do two states always lead to the same future?" For the fence problem (below), you might record the colour of the last two posts. But what matters is only whether they are equal, because the number of ways to choose a colour for the next post depends only on that. So the state "equal / different" replaces the state "pair of colours", and the table shrinks from `k²` states to 2.

**Sizes of the state decide the speed.** The time is the number of states times the cost of one transition. In the block problem, there are about `k · n` states and `n` choices each. If this is too slow, the next step is not to change the code but to look for structure in the choice, as later articles do ([[DP-09]]).

**Write the answer cell and the base cases on paper first.** Most off-by-one errors are in the base case or the answer cell. A sentence for each, written before the loops, prevents them.

### A tiny example by hand

**The blocks.** Numbers `4 1 2 3`, `k = 3`. Prefix sums: `0 4 5 7 10`.
- Row `j = 1` (one block, the whole prefix): `cost[1][i] = prefix[i]²`: `16, 25, 49, 100` for `i = 1..4`.
- Row `j = 2`: `i` must be at least 2. For `i = 2`: the last block is `1` and the rest `cost[1][1] = 16`: `16 + 1 = 17`. For `i = 3`: the last block `2` gives `cost[1][2] + 4 = 29`; the last block `1 2` gives `cost[1][1] + 9 = 25`. The best is 25. For `i = 4`: last block `3`: `49 + 9 = 58`; `2 3`: `25 + 25 = 50`; `1 2 3`: `16 + 36 = 52`. The best is 50.
- Row `j = 3`: `i` at least 3. For `i = 3`: the only way is one number per block: `cost[2][2] + 4 = 21`. For `i = 4`: last block `3`: `cost[2][3] + 9 = 34`; last block `2 3`: `cost[2][2] + 25 = 42`. The best is 34.

The answer is `cost[3][4] = 34`, from `4 | 1 2 | 3`.

**The fence.** A fence has `n` posts and `k` colours; no three neighbouring posts have the same colour. Label: `same[i]` is the number of colourings of the first `i` posts in which post `i` has the same colour as post `i - 1`, and `diff[i]` the number in which the colours differ. For `n = 3`, `k = 2`:
- `i = 2`: `same = 2` (`AA`, `BB`), `diff = 2` (`AB`, `BA`).
- `i = 3`: `same[3] = diff[2] = 2` (the third post copies the second, which is allowed only if the second differed from the first: `ABB`, `BAA`). `diff[3] = (same[2] + diff[2]) · (k - 1) = 4 · 1 = 4` (`AAB`, `BBA`, `ABA`, `BAB`).

The total is `2 + 4 = 6`: all eight colourings except `AAA` and `BBB`.

### The precise version

The blocks. Two parameters, `j` and `i`, with the last block as the choice.

{{code: DP-01/snippets.cpp region=split-blocks}}

The fence. Two states per post, and one transition each.

{{code: DP-01/snippets.cpp region=fence}}

Rules to remember:

1. **Write the state sentence in a comment above the table.** If it does not fit in one sentence, the state is probably wrong.
2. **Check that the answer is a cell** or a simple combination of cells.
3. **Check the transition against the sentence,** cell by cell, on a tiny input, before you trust it.
4. **Mark impossible states** with a safe value (`INF` for a minimum, `0` for a count) and skip them in the loops.
5. **Count the states and the choices** to know the running time.
6. **Test on a brute-force program** for small inputs. Dynamic programming bugs hide in the corners, and random small tests find them.

### Why it works

**In one breath.** If the state sentence is true for every cell and the transition covers every possible last choice exactly once, then each cell holds exactly what its sentence says, by induction on the order of filling.

**The full argument.**

*The blocks.* Let `C(j, i)` be the smallest cost of cutting the first `i` numbers into exactly `j` non-empty blocks of neighbouring numbers (and infinity if `i < j`). Take any such cut with minimum cost. Its last block holds the numbers `cut + 1` to `i`, for some `cut` with `j - 1 <= cut < i`, and what is left of the cut is a division of the first `cut` numbers into exactly `j - 1` blocks. The cost splits as the cost of the last block, `(prefix[i] - prefix[cut])²`, plus the cost of the other blocks. The other blocks must cost `C(j - 1, cut)`: if they cost more, replacing them by a best division of the first `cut` numbers into `j - 1` blocks would lower the total. And for each `cut`, putting a best division of the first `cut` numbers together with the last block gives a valid cut of cost `C(j - 1, cut) + (prefix[i] - prefix[cut])²`, so no `cut` can give less than `C(j, i)`. So `C(j, i)` is the minimum over `cut` of that expression. Base: `C(0, 0) = 0`, because the empty prefix is cut into zero blocks at no cost, and `C(0, i)` is infinite for `i > 0`.

*The fence.* Let `A_i` be the number of valid colourings of the first `i` posts in which post `i` has the same colour as post `i - 1`, and `B_i` the number in which the colours differ (for `i >= 2`). A valid colouring of `i` posts ending in "same" is a valid colouring of `i - 1` posts in which the last two posts differ, followed by a copy of the last post. The condition "differ" is needed because otherwise the last three posts would match. So `A_i = B_{i-1}`, and conversely every such colouring is valid. A valid colouring of `i` posts ending in "differ" is any valid colouring of `i - 1` posts (ending in "same" or "differ"), followed by one of the `k - 1` colours different from the last post. So `B_i = (A_{i-1} + B_{i-1}) · (k - 1)`. No other cases exist, and the cases do not overlap, so the numbers are right. The base is `A_2 = k` and `B_2 = k (k - 1)`, and for `n = 1` there are `k` colourings.

*Why the small state is enough.* The next colour has `k - 1` choices that differ from the last post, whatever its colour is. It has the one choice "same" only if the last two posts differ. So the number of choices for the next post depends only on "same or different", and the colours themselves do not matter. This is the reason that two numbers per post are enough.

**Check on the tiny example.** The blocks table gave 34, which is the cost of the cut `4 | 1 2 | 3` shown in the picture, and the other two cuts into three blocks of `4 1 2 3` cost more: `4 1 | 2 | 3` costs `25 + 4 + 9 = 38`, and `4 | 1 | 2 3` costs `16 + 1 + 25 = 42`. The fence gave 6 for `n = 3` and `k = 2`, equal to `2^3 - 2`.

### What it costs

For the blocks: `k` rows, each with `n` cells, each cell trying up to `n` cuts, so `O(k n²)` time and `O(k n)` memory (row `j` needs only row `j - 1`, so `O(n)` memory is enough if you do not need to rebuild the cut). For the fence: `O(n)` time and `O(1)` memory.

How does the table compare with the number of ways to cut? The run lists, for some sizes, the number of different cuts (`C(n-1, k-1)`), the number of inner steps of the table, and the time at a billion steps per second.

{{code: DP-01/blocks.run.md}}

For 300 numbers in 100 blocks there are about `10^81` different cuts, more than the number of atoms in the universe, but the table does 3.2 million steps and finishes in 3 milliseconds. A good state turns an impossible search into a small table.

### Example problem E1: cutting a row into exactly k blocks

> **Problem.** You are given `n` non-negative integers and a number `k` with `1 <= k <= n`. Cut the row into exactly `k` non-empty blocks of neighbouring numbers. The cost of a block is the square of the sum of its numbers. Print the smallest possible total cost.
>
> Limits: `1 <= k <= n <= 300`, `0 <= a_i <= 1000`.
>
> Sample input: `4 2` and `10 1 1 10`. Sample output: `242`.

In the sample, the cut `10 1 | 1 10` costs `11² + 11² = 242`. The cut `10 1 1 | 10` costs `144 + 100 = 244`, and so does `10 | 1 1 10`.

**Plan.**
1. **State sentence.** `cost[j][i]` is the smallest cost of cutting the first `i` numbers into exactly `j` blocks.
2. **Transition.** The last block is `cut + 1 .. i`. The cost is `cost[j - 1][cut] + (prefix[i] - prefix[cut])²`, minimised over `cut` from `j - 1` to `i - 1`.
3. **Base.** `cost[0][0] = 0`, everything else in row 0 is infinite. **Answer.** `cost[k][n]`.

{{code: DP-01/blocks.teach.cpp region=solve}}

The largest block sum is `300 · 1000 = 3 · 10^5`, its square `9 · 10^10`, and the total is at most about `9 · 10^10` for any cut (the sum of all numbers squared is the cost of one block; more blocks can only lower it). All of this needs `long long`. The infinity is `2^62`, and the program skips a cell whose input is still infinite, so it never adds to it.

The program was compared with a slow one that tries every set of `k - 1` cut positions with a bit mask and adds the squares of the block sums. The random inputs have `n` from 1 to 11, `k` from 1 to `n`, and values between 0 and a top value chosen between 1 and 12. The hand-made inputs include one number, three numbers in one block, three numbers in three blocks, four ones in two blocks, the sample, five zeros in three blocks, `4 1 2 6 3 5` in three blocks, `1 2 3 4 5 6` in two blocks, five nines in four blocks, `1 8 2 7 3 6 4 5` in three blocks and `0 7` in two blocks.

**Cost.** `O(k n²)` time, about 27 million steps in the worst case, and `O(k n)` memory.

**Contest version.** The same table, with the prefix sums read directly.

{{code: DP-01/blocks.contest.cpp region=snippet}}

### Example problem E2: painting a fence

> **Problem.** A fence has `n` posts in a row, and `k` colours are available. Count the ways to paint every post so that no three neighbouring posts have the same colour. Print the count modulo `10^9 + 7`.
>
> Limits: `1 <= n <= 10^6`, `1 <= k <= 10^9`.
>
> Sample input: `3 2`. Sample output: `6`.

In the sample, the colourings of three posts with two colours are `2³ = 8`, and `AAA` and `BBB` are the two that are not allowed: `8 - 2 = 6`.

**Plan.**
1. **State sentences.** `same` is the number of valid colourings of the posts so far in which the last two posts have the same colour; `diff` is the number in which they differ.
2. **Transition.** `same' = diff`, and `diff' = (same + diff) · (k - 1)`.
3. **Base.** For two posts, `same = k` and `diff = k (k - 1)`; for one post the answer is `k`. **Answer.** `same + diff`.

{{code: DP-01/fence.teach.cpp region=solve}}

The colour count `k` can be as large as `10^9`, so `k (k - 1)` reaches `10^18`, which still fits in a signed 64-bit integer, and every product is reduced right away.

The program was compared with a slow one that lists all `k^n` colourings and checks every three neighbouring posts. The random inputs have `n` from 1 to 8 and `k` from 1 to 4. The hand-made inputs are `1 1`, `1 5`, `2 1`, `3 1`, `2 3`, `3 2`, `4 2`, `5 3`, `6 2`, `7 4`, `8 3`, `3 3` and `4 1`.

**Cost.** `O(n)` time and `O(1)` memory.

**Contest version.** The same loop.

{{code: DP-01/fence.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the labels stop helping
> A label on a box is only as good as the sentence on it.
>
> | The labels say | What the programmer must also do |
> |---|---|
> | a label always says what is inside | a state sentence can be vague ("the best so far"), and a vague sentence hides a missing parameter; write it with every parameter named |
> | any box can be opened any time | a cell can be read only after it is filled, so the order of the loops must match the transition |
> | boxes of the same room are alike | the cells of one row may have different base cases (impossible cells), and these need a marker |
> | more labels are harmless | extra parameters make the table bigger and slower; drop any that the future does not depend on |
> | the final box has a fixed place | the answer cell must be chosen on purpose; sometimes it is the best over a row, not one cell |

### Mistakes and misconceptions

> [!watch] Coding before the sentence
> For the fence you write `ways[i]` and start with the loops. Is it "colourings of `i` posts"? Then you cannot know whether the last two posts are equal, and with 3 posts and 2 colours you may get 8 instead of 6. The sentence shows the gap at once: you need `same[i]` and `diff[i]`. Write it first.

> [!watch] Leaving a parameter out of the state
> A table `cost[i]` cannot tell "exactly `k` blocks" from "any number of blocks". Whenever the problem counts something (blocks, trades, steps), ask whether it belongs in the state.

> [!watch] Keeping a parameter that does not matter
> For the fence, the colour of the last post is not needed. Dropping it turns `k` states into 2 and makes the table independent of `k`'s size.

> [!watch] Mistaking impossible cells for zeros
> In the blocks table, `cost[2][1]` (one number in two blocks) is impossible and must be infinite, not 0. A zero would make the program think that the cut is free.

> [!watch] The answer in the wrong cell
> The cell `cost[k][n]` is not the same as `cost[n][k]`. Check the order of the indices against the sentence.

> [!watch] Reaching for a formula when the state is unclear
> A formula for the fence exists, but you can only be sure of it after the table has told you the numbers. Use the table to find the pattern, not to avoid thinking about the state.

> [!watch] Leaving "exactly" or "at most" open
> "The cost with `k` blocks" can mean both. Under "exactly", one number in two blocks is impossible. Under "at most", it is allowed and costs the same as one block. If the start values follow one meaning and the answer the other, single tests fail. Write the word into the sentence.

### Check yourself

**1. The sentence.** Write the state sentence for the fence problem, and say how many states each post has.

<details class="answer">
<summary>Show answer</summary>

"`same` (resp. `diff`) is the number of valid colourings of the posts so far in which the last two posts have the same colour (resp. different colours)." Two states per post.

</details>

**2. Too small.** A student's table for the blocks is `best[i]`, the smallest cost of cutting the first `i` numbers into any number of blocks. What is the best value for `4 1 2 3`, and what is wrong?

<details class="answer">
<summary>Show answer</summary>

Every block costs the square of its sum, so one block is the worst (100) and the cheapest is one number per block, which costs `16 + 1 + 4 + 9 = 30`. The table cannot enforce "exactly `k` blocks", so for `k = 3` it answers 30 and the true answer is 34. The number of blocks must be part of the state.

</details>

**3. Hand run.** For the fence with `k = 3`, what are `same` and `diff` for two posts, and the total for three posts?

<details class="answer">
<summary>Show answer</summary>

`same = 3`, `diff = 6`. For three posts: `same = 6`, `diff = (3 + 6) · 2 = 18`, total 24, which is `27 - 3` (all colourings except the three with one colour).

</details>

**4. Counting the cost.** How many inner steps does the blocks table need for `n = 300`, `k = 100`?

<details class="answer">
<summary>Show answer</summary>

About 3.2 million, as the run shows. Each of the `k` rows has about `n` cells and each tries up to `n - j + 1` cuts.

</details>

**5. Impossible cells.** In the blocks table, which cells of row `j` are impossible?

<details class="answer">
<summary>Show answer</summary>

The cells with `i < j`: there are fewer numbers than blocks, and every block needs at least one number. They stay at infinity. The loop starts at `i = j` and the cut position at `j - 1` so that these cells are never read as real values.

</details>

**6. Spot the bug.** A student sets `cost[0][0] = 0` but leaves the rest of row 0 at 0 as well, instead of infinity. What does the program print for the numbers `5 1` with `k = 1`?

<details class="answer">
<summary>Show answer</summary>

It prints 1, but the true answer is 36 (one block with sum 6). With a fake zero in `cost[0][1]`, the cell `cost[1][2]` can use `cut = 1`: `cost[0][1] + 1² = 1`, as if the first number were cut off into zero blocks for free. Impossible cells must be infinite, so that only `cost[0][0]` can start a division.

</details>

### Variants and extensions

- **Other block costs.** Replace the square by any function of the block sum or of its endpoints. The table is the same; only the cost of a block changes. If the cost has a special shape (convex), the table can be made faster ([[DP-09]]).
- **At most** `k` **blocks.** Take the best over `j <= k` of `cost[j][n]`, or add a free transition.
- **Rebuilding the cut.** Store the best `cut` for each cell and walk back from `(k, n)`.
- **More colours or longer runs.** "No four equal in a row" needs three states `same1`, `same2`, `diff`, the same method with a longer label.
- **Memory.** Row `j` needs only row `j - 1`, which saves memory but loses the cut unless you store it.

### What to practise next

- Go on to the Practice assignment of this article: four problems that each need a state sentence before you write the code.
- Then continue to [[DP-02]], where the classic problems (knapsack, longest increasing subsequence, edit distance) each have a well-known state.
- For each earlier section of this article, write down in one line the six items of the checklist.

### Quick recap

- Write the state sentence, the transition, the base cases, the order, the answer cell and the cost before any code.
- A state must hold everything the future depends on; if it holds less, the answers are wrong, if it holds more, the table is slow.
- A count of the things you build (blocks, trades) usually belongs in the state when the problem fixes it.
- Impossible cells get a safe marker, and loops skip them.
- Time is the number of states times the work per transition; compute it first.
- Test the table against a brute-force program on small random inputs.
