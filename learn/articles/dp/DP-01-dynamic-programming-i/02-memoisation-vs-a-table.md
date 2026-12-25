---
id: DP-01.02
title: "Memoisation vs a table"
level: L3
hard: false
prereqs: [DP-01.01]
cues: ["memoisation", "memoization", "top-down dp", "bottom-up dp", "recursion with a memory", "cache the results", "overlapping subproblems", "tabulation", "recursion tree repeats work", "how many calls does the recursion make", "which order to fill the table", "recursion depth limit", "tiling a 2 by n strip", "tilings recurrence", "longest chain below a limit", "reuse earlier answers", "sauce cards", "memo array with minus one"]
---

> [!story] The sauce cards
> A restaurant kitchen has forty dishes, and many of them use the same few sauces. The hollandaise goes into three dishes, the stock into twelve. A careless cook makes each sauce from scratch whenever a dish asks for it, so the stock is boiled twelve times a night. A careful cook keeps a card box. Whenever a dish needs a sauce, the cook looks for its card. If the card is there, the sauce is taken from the fridge. If not, the cook makes the sauce, which may need other sauces (and their cards), and writes a new card before going on. That is **memoisation**. A different cook comes in early and makes every sauce in the order of difficulty, simple ones first, so that by the time a dish needs one, it is ready. That is a **table**. Both cooks make each sauce once. They differ in who decides the order: the dishes (memoisation) or the cook (the table).

The first section introduced the state and the transition. Once you have them, there are two ways to turn them into a program, and you should be able to write both and choose between them. This section builds both on a counting problem, shows how much work memoisation saves, and ends with a second problem where the table has an order that is not left to right.

### The picture: two cooks, one card box

> [!picture] Two ways to fill the same shelf
> Both methods store each answer once. They differ in the way the work is ordered.
>
> | In the kitchen | In the program |
> |---|---|
> | a sauce | a **state** (one subproblem) |
> | the recipe of a sauce, written with the other sauces it needs | the **transition** |
> | the card in the box | the stored value, `memo[state]` |
> | a card marked "not made yet" | the marker `-1` (or any value that no real answer can have) |
> | the dish asks for a sauce; the cook makes it only if needed | **top-down**: recursion plus a memory; only the states reached are computed |
> | the early cook makes everything in the order of difficulty | **bottom-up**: a loop fills the table from the smallest state upward |
> | boiling the stock twelve times | the plain recursion that recomputes the same state many times |

![The calls of a plain recursion for a corridor of length five drawn as a tree. The calls for lengths three, two, one and zero appear several times and are highlighted. A note says that a table answers each question once.](img/memo.svg)

The tree shows the calls of the recursion `who(n) = who(n-1) + 2 · who(n-2)` that counts the ways to tile a corridor of length `n` (the problem comes below). The red nodes repeat work done in another branch. The trace lists every call for `n = 5` twice. The first listing is the plain recursion with 15 calls. The second one adds a memory and runs the body only four times.

{{trace: DP-01/memo.trace.md}}

In the second listing, the lines marked "looked up" are the saved work. When `who(4)` has finished, `who(3)` and `who(2)` are already on a card, so the second branch of `who(5)` finds `who(3)` at once. For `n = 5` the saving is small. For `n = 40` the plain recursion makes hundreds of millions of calls and the memory version makes 39.

### The idea in plain words

**Top-down (memoisation).** Write the recursion exactly as the transition says. Before it does any work for a state, it looks in a memory table. If the answer is there, it returns it. If not, it computes the answer, stores it, and returns it. The memory table starts filled with a marker that means "unknown". You change a few lines of the plain recursion and you get the speed of dynamic programming. Only the states that are really needed are ever computed.

**Bottom-up (a table).** Work out an order in which every state comes after the states it depends on. Loop through the states in that order and fill each from the cells already there. No recursion, no marker for unknown, and usually less memory when the later cells need only a few of the earlier ones.

**They compute the same numbers.** Both are the same recurrence on the same states. The difference is in the order of evaluation and in the bookkeeping.

**When top-down is better.** The set of reachable states is much smaller than the set of all states, or the right order is hard to see. A problem in which only some of the states are ever asked about is a good case for memoisation.

**When bottom-up is better.** The order is easy, you want the memory-saving trick of keeping only the last few rows, or the recursion depth would be too large. A recursion that goes `10^6` levels deep can overflow the stack in a contest, and a loop never does.

**Counting the work.** In both methods the total work is the number of states times the work per state. So the first thing to check for any dynamic programming idea is: how many states are there, and how much does one transition cost?

### A tiny example by hand

The corridor problem: a corridor is two cells wide and `n` cells long. You cover it completely with tiles that do not overlap: dominoes of size 1×2 (laid either way) and squares of size 2×2. How many tilings are there?

Look at the left end of the corridor. Whatever covers the top-left cell must be one of three things: a vertical domino (covers the two cells in the first column), two horizontal dominoes laid one above the other (together they cover the first two columns), or a square (also covers the first two columns). The horizontal pair and the square cover the same area in different ways, so they count as two different tilings of the first two columns. So:

- a vertical domino leaves a corridor of length `n - 1`: `who(n-1)` ways;
- a pair of horizontal dominoes leaves a corridor of length `n - 2`: `who(n-2)` ways;
- a square leaves a corridor of length `n - 2`: `who(n-2)` ways.

A horizontal domino cannot sit alone at the left end, because the cell below it would then be covered by a horizontal domino too (or else it would be a gap), so horizontal dominoes always come in stacked pairs at the left end. This gives `who(n) = who(n-1) + 2 · who(n-2)`, with `who(0) = who(1) = 1`.

The values: `1, 1, 3, 5, 11, 21, 43`. For `n = 2` there are three tilings: two verticals, two stacked horizontals, one square. For `n = 3` there are five: vertical then any of the three tilings of length 2 (3 ways), or a pair or a square at the left, then a vertical (2 ways); total 5.

### The precise version

The memory version. `memo[n]` is `-1` until the answer is known, and the counter `calls` shows how often the body really runs.

{{code: DP-01/snippets.cpp region=memo-tilings}}

The table version. It fills the answers from the smallest corridor upward.

{{code: DP-01/snippets.cpp region=table-tilings}}

Rules to remember:

1. **Choose a marker that no real answer can equal.** For counts mod `p` the value `-1` is safe. For a best sum that may be negative, use a separate `bool` array or a very small number.
2. **Store before you return.** In the recursion, the line `return memo[n] = ...` does both in one step. Forgetting to store gives a plain recursion that is exponentially slow.
3. **Base cases come first.** Check them before looking in the memory, or the recursion may never end.
4. **Fill in dependency order.** In the table, every cell must be written before it is read. Write down which cells each cell uses and check the loop direction against it.
5. **State count times transition cost is the total work.** Compute it before coding.
6. **Prefer a loop for deep recursions.** If `n` can reach `10^5` or more, the recursion depth is a risk. Make the table version your default.

### Why it works

**In one breath.** A memory changes how often a question is computed and not what its answer is, so the recursion with a memory returns the same values as the plain one and does at most one real evaluation per state.

**The full argument.** We show two things: the values are right, and the work is bounded.

*Values.* Define `plain(s)` as the value the plain recursion returns for state `s`. We prove by induction on the depth of the recursion that the memory version returns `plain(s)` for every `s` it is called with. For a base case this is immediate. For another state, the memory version either finds a stored value or computes one. A stored value was put there by an earlier computation for the same state, and by the induction hypothesis that earlier computation returned `plain(s)`. A freshly computed value is built from the values of the smaller states with the same formula as the plain recursion, and by the hypothesis those are correct. So the value is `plain(s)`. The memory never changes a result because the result of a state depends only on the state, not on when it is asked.

*Work.* The body of the function (everything after the lookup fails) runs only when the memory cell is empty, and it fills the cell before it returns. Thereafter the cell is never empty again, so the body runs at most once per state. Each run costs the transition (a few additions plus the lookups of the smaller states, which are constant time). So the total is at most the number of states times the transition cost.

*The table.* The loop visits the states in an order where each state comes after all the states it depends on. By the same induction the cell for each state holds `plain(s)` when it is written, because the cells it reads were written earlier and are correct. The work is the same count.

**Check on the tiny example.** The memory trace above makes four real computations (for `n = 2, 3, 4, 5`) and returns 21, equal to the plain recursion that makes 15 calls. The table gives `1, 1, 3, 5, 11, 21` and agrees.

### What it costs

For the corridor, the table has `n + 1` cells and each costs two lookups, so `O(n)` time and `O(n)` memory (or `O(1)` memory with two rolling variables). The plain recursion is much worse. Its call count `C(n)` satisfies `C(n) = 1 + C(n-1) + C(n-2)`, which grows like `1.6^n`, so for `n = 40` it makes over 300 million calls. The memory version makes `n - 1` real evaluations.

A second example of the saving is the problem of the longest chain below a limit (E2 below). The run compares the steps walked by the naive method, which follows every chain until it reaches 1, with the table method, which stops as soon as the chain drops below its starting number and reads the rest from the table.

{{code: DP-01/memo.run.md}}

For a limit of one million, the naive method walks 131 million steps and the table method 5.2 million, 25 times fewer, and the ratio grows with the limit. The reason is that most chains merge into an earlier one after a few steps.

### Example problem E1: the corridor

> **Problem.** A corridor is 2 cells wide and `n` cells long. Cover it completely, with no gaps and no overlaps, using dominoes of size 1×2 (laid either way round) and squares of size 2×2. Print the number of different tilings modulo `10^9 + 7`.
>
> Limits: `1 <= n <= 10^6`.
>
> Sample input: `4`. Sample output: `11`.

In the sample, the tilings of length 4 are: a vertical first, then one of the 5 tilings of length 3 (5 ways); a horizontal pair or a square first, then one of the 3 tilings of length 2 (3 + 3 = 6 ways). Together `5 + 6 = 11`.

**Plan.**
1. **State.** `ways[i]` is the number of tilings of a corridor of length `i`.
2. **Transition.** `ways[i] = ways[i-1] + 2 · ways[i-2]`, reduced modulo `10^9 + 7`.
3. **Base.** `ways[0] = ways[1] = 1`. **Answer.** `ways[n]`.

{{code: DP-01/corridor.teach.cpp region=solve}}

Taking the remainder after every addition keeps the numbers below `3 · 10^9`, so `long long` is enough. Without the remainder the counts have hundreds of thousands of digits.

The program was compared with a slow one that fills the corridor cell by cell. It finds the first empty cell (scanning column by column) and tries each tile that can cover it: a vertical domino, a horizontal domino, or a square with that cell as its top-left corner. It counts all the ways to finish. The random inputs are lengths 1 to 12. The hand-made inputs are the lengths 1, 2, 3, 4, 5, 6, 7, 8, 10 and 12.

**Cost.** `O(n)` time. The teaching version has one array of `n + 2` values.

**Contest version.** Two rolling variables.

{{code: DP-01/corridor.contest.cpp region=snippet}}

### Example problem E2: the longest chain below a limit

> **Problem.** Start from a positive integer `x`. If `x` is even, the next number is `x / 2`. If `x` is odd, the next number is `3x + 1`. Continue until you reach 1. The number of moves is the *length* of the chain of `x`. Given `N`, find the starting number `s` between 1 and `N` whose chain is longest. If several starting numbers tie, take the smallest. Print `s` and its length.
>
> Limits: `1 <= N <= 10^6`.
>
> Sample input: `10`. Sample output: `9 19`.

In the sample, 9 goes `9, 28, 14, 7, 22, 11, 34, 17, 52, 26, 13, 40, 20, 10, 5, 16, 8, 4, 2, 1`, which is 19 moves. No start up to 10 has a longer chain (for example 7 has 16 moves and 6 has 8).

**Plan.**
1. **State.** `steps[s]` is the length of the chain of `s`.
2. **Transition.** The chain of `s` is its first move followed by the chain of the next number. The next number can be larger than `N`, so the table cannot cover it. But the chain of `s` must eventually fall below `s`: the very first time it does, we arrive at a smaller number, whose answer is already in the table.
3. **So** follow the chain from `s` while the number is at least `s`, counting moves, and then add `steps` of the number where it landed. Fill `s = 2, 3, ..., N` in increasing order, so that every smaller number is ready.

{{code: DP-01/collatz.teach.cpp region=solve}}

This is bottom-up with a twist: the dependency is not "the previous cell" but "some smaller cell", found by a short walk. The values in the chain can pass `2^31` for starts below a million (the largest is about `5.7 · 10^10`), so the walk uses `long long`. The final lengths are small (the longest below a million is 524), so `steps` can be `int`.

The program was compared with a slow one that follows the whole chain for every start. The random inputs are limits from 1 to 300 (three times in four) or from 1 to 3000. The hand-made inputs are the limits 1, 2, 3, 4, 6, 7, 9, 10, 27, 28, 97, 100, 871, 1000 and 3000, which include 27, 97 and 871, three starts whose chains are much longer than those of all smaller starts.

**Cost.** Each start walks until it falls below itself, which is a few steps on average (5.2 million steps in all for a limit of one million, about 5 per start). Memory is `O(N)`.

**Contest version.** The same loop with the best start tracked.

{{code: DP-01/collatz.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the sauce cards stop helping
> The kitchen is a fair picture of storing answers. It misses three things.
>
> | The kitchen says | What the program must also handle |
> |---|---|
> | a card box can grow as large as needed | memory is limited; a state space of `10^9` states cannot be stored, however clever the order |
> | a sauce needs the same ingredients every time | a state must contain everything its value depends on; if the answer also depends on something not in the state (the history), the cards are wrong |
> | the cook checks a card by name | the program checks by an index, and the indices must fit in the array; negative or too large indices are bugs |
> | dishes arrive in any order | recursion depth is limited; a long chain of first-time requests can overflow the stack even though every card is made only once |

### Mistakes and misconceptions

> [!watch] Forgetting to store the result
> A recursion that computes the answer but does not write it into the memory is still the slow plain recursion. After you add the memory, test it on `n = 40` and see that it finishes at once.

> [!watch] Using 0 as the "unknown" marker
> You count the ways to pay 7 with coins of 2 and 4. There are none, so the stored answer is 0. The next call sees 0, thinks "not computed yet", and does all the work again. The result is right, but the speed is gone. Use `-1`, or a separate array of flags.

> [!watch] A bottom-up loop in the wrong direction
> If a cell is read before it is written, you get a zero or garbage. Write down the dependency of each cell and loop in a direction that respects it.

> [!watch] Deep recursion
> A memoised recursion on `n = 10^6` has depth one million and may crash with a stack overflow, even though it is fast. Use the table version, or an explicit loop.

> [!watch] Forgetting the modulus on one of the terms
> In `ways[i-1] + 2 * ways[i-2]` the product can be as large as `2 · 10^9`. Reduce after the whole sum, and keep the type `long long`.

> [!watch] Believing top-down is always slower
> Memoisation has some overhead for the calls, but it computes only the states that are needed. For problems with a large state space and a small reachable part, it can be much faster than a table that fills everything.

> [!watch] Passing the memory as a copy
> `long long solve(int n, vector<long long> memo)` gives each call its own copy. What one call stores, the others never see, and the program is as slow as before, or slower because of the copying. Pass it by reference, `vector<long long>& memo`.

### Check yourself

**1. Two cooks.** Name one thing that top-down does better than bottom-up, and one thing bottom-up does better than top-down.

<details class="answer">
<summary>Show answer</summary>

Top-down computes only the states that are reachable, and needs no dependency order. Bottom-up has no recursion depth problem, is usually a little faster, and makes it easy to keep only the last few rows to save memory.

</details>

**2. Counting real work.** The corridor table for `n = 1000` has how many cells, and how many additions does it do?

<details class="answer">
<summary>Show answer</summary>

About 1001 cells and about 1000 steps, each with one addition and one doubling. The count is linear in `n`.

</details>

**3. Hand run.** What are the numbers of tilings for `n = 5` and `n = 6`?

<details class="answer">
<summary>Show answer</summary>

`ways[5] = ways[4] + 2 · ways[3] = 11 + 10 = 21`, and `ways[6] = 21 + 2 · 11 = 43`.

</details>

**4. The marker.** A recursion counts paths and sometimes finds that there are zero paths. What goes wrong if `0` is the "not computed" marker?

<details class="answer">
<summary>Show answer</summary>

A state whose true answer is 0 looks unknown every time and is recomputed again and again, so the saving disappears (and for a deep chain of such states the program becomes exponentially slow). Use `-1` or a flag array.

</details>

**5. The chain table.** Why does the walk for start `s` stop when the number drops below `s`, and not when it reaches 1?

<details class="answer">
<summary>Show answer</summary>

When the number falls below `s`, its chain length is already in the table, because all smaller starts were filled first. Walking on to 1 would repeat that work. The stopping rule is what makes most walks short.

</details>

**6. Spot the bug.** A student fills the corridor table with `for (int i = n; i >= 2; --i) ways[i] = ways[i-1] + 2 * ways[i-2];`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The loop runs downward, so `ways[i-1]` and `ways[i-2]` are still empty when they are read. Every cell stays 0 (apart from the base cases). The loop must run upward from 2.

</details>

### Variants and extensions

- **Longer tiles.** If tiles of width 3 are also allowed, the recurrence gains a term, `ways[i-3]`, with the right multiplier. The state stays the same ([[DP-01.09]] discusses changing the state).
- **Rolling memory.** When a cell depends on the last `k` cells only, keep a window of `k` values. That turns `O(n)` memory into `O(k)`.
- **Matrix power.** A linear recurrence of fixed length can be computed in `O(log n)` by raising a small matrix to the power `n`. This is for when `n` reaches `10^18` ([[NT-03]] has the modular tools).
- **Reachable states only.** If a problem has a huge state space but few reachable states, use a hash map as the memory. This is the case where top-down wins.
- **Explicit stack.** A recursion can be turned into a loop with an explicit stack when the recursion depth is the only problem.

### What to practise next

- Go on to [[DP-01.03]], where the state remembers part of the past.
- Write the memoised recursion for the "no two neighbours" problem of [[DP-01.01]] and count its real calls.
- Count the tilings of the corridor for `n = 7` by hand and check with the table.

### Quick recap

- Memoisation is the plain recursion plus a memory of answers; a table is a loop that fills the same answers in dependency order.
- Both do at most one real computation per state, so the work is the number of states times the cost of a transition.
- The memory needs a marker that no real answer can equal, and the result must be stored before it is returned.
- Top-down computes only the states that are asked for. Bottom-up avoids deep recursion and makes memory-saving tricks easy.
- A table's order may be "some smaller cell" and not "the previous cell", as in the chain problem.
- Always compute the number of states and the cost per state before writing code.
