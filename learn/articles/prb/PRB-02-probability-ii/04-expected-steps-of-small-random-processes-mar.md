---
id: PRB-02.04
title: "Expected steps of small random processes (Markov chains)"
level: L5
hard: false
prereqs: [PRB-02.03]
cues: ["expected number of steps", "expected number of flips until", "random walk on a small graph", "Markov chain", "three heads in a row", "goes back to the start"]
---

> [!story] Three heads before you may leave
> A game says: keep flipping a fair coin until you see three heads in a row. How many flips does that take, on average?
>
> A common guess is 8, because the chance that three given flips are all heads is 1/8. The real answer is 14. The guess forgets that a tail can destroy two good flips, and that runs overlap.

The first attempt sums over the lengths: chance of stopping at flip 3, at flip 4, and so on, forever. The chances of the later lengths follow a tangled rule, and the sum never ends.

A better idea remembers only one thing: how many heads in a row you have **now**. From that number, the future does not depend on anything else.

### The picture: signposts with loops

> [!picture] Posts that can send you back
> [[PRB-01.07]] put a sign on each post of a one-way trail: the average number of jumps left. Now the paths may lead back. A post can send you to an earlier post, or to itself. The sign still says one plus the average of the signs you may reach next.
>
> | On the paths | In the process |
> |---|---|
> | a post | a **state**: all you need to know |
> | a path with a chance | a **transition** |
> | the sign | the expected steps left |
> | the finish | an absorbing state, sign 0 |
> | a path back | a loop that gives an equation, not an order |

**Where the picture breaks.** On a one-way trail you fill signs from the end. With loops, no order works: each sign may depend on a sign you have not filled. You then solve all the equations together.

### The idea in plain words

A **Markov chain** is a set of states where the chance of the next state depends only on the present one. Ask for the expected steps from each state. Write one equation per state: one step now, plus the average of the expected steps from where you land. Solve the equations.

![States 0 to 3 count heads in a row. Heads moves right, tails returns to state 0, state 3 stops.](img/04.svg)

### A tiny example by hand

Call $E_s$ the flips still needed after `s` heads in a row, with $E_3 = 0$. One flip is always spent, and a tail returns to state 0.

$$E_0 = 1 + \tfrac{1}{2} E_1 + \tfrac{1}{2} E_0, \quad E_1 = 1 + \tfrac{1}{2} E_2 + \tfrac{1}{2} E_0, \quad E_2 = 1 + \tfrac{1}{2} E_0.$$

Every equation mentions $E_0$. That suggests writing each one as $E_s = a_s + b_s E_0$, working from the end back to state 0.

> [!pause] Predict
> Which is larger, $E_1$ or $E_0$?
>
> <details class="answer">
> <summary>E0</summary>
>
> State 1 is closer to the goal, so it needs fewer flips. The values are 14, 12 and 8.
>
> </details>

{{trace: PRB-02/04b.trace.md}}

### The precise version

For a chain with states $s$, transition chances $p(s,t)$ and a set of final states:

$$E_s = 0 \text{ if } s \text{ is final}, \qquad E_s = 1 + \sum_t p(s,t)\, E_t \text{ otherwise}.$$

In words: each non-final state costs one step plus the average cost after it.

**A state that stays put.** If $p(s,s) > 0$, move that term left: $E_s = (1 + \sum_{t \ne s} p(s,t) E_t) / (1 - p(s,s))$. With one state and success chance $p$ per step this gives $1/p$, the mean wait for a first success.

**Three ways to solve.**

| Shape of the chain | Method | Cost |
|---|---|---|
| moves only forward (plus self-loops) | plain DP from the end | O(transitions) |
| forward, plus jumps back to one state | carry $a + b E_0$ | O(states) |
| any moves, few states | Gaussian elimination | O(n³) |

For the streak, the middle method is enough. Carrying `b` would force the subtraction $1 - b$, and `b` is very close to 1 for long streaks. So the code carries $c = 1 - b$, which is a product and never loses digits.

{{code: PRB-02/streak.hpp region=solve}}

### A walk through rooms: Gaussian elimination

Rooms 0 to `n−1` are joined by one-way doors. In each room you take one of its doors, all equally likely. Room `n−1` is the exit. How many doors do you walk through on average, starting in room 0?

**First check that the answer is finite.** If you can walk into a place from which the exit is unreachable, then with positive chance you never leave. The average is then infinite. So find the rooms reachable from 0, and require each of them to reach the exit.

{{code: PRB-02/walk.hpp region=reach}}

**Then solve.** Build one row per room: $E_s - \frac{1}{d}\sum E_t = 1$, where `d` is the door count. Unvisited rooms and the exit get $E = 0$. Eliminate column by column, choosing the largest pivot for accuracy.

{{code: PRB-02/walk.hpp region=gauss}}

**Trace by hand.** Three rooms, the exit is 2. Room 0 has one door to room 1. Room 1 has two doors, back to 0 and on to 2. The equations are $E_0 = 1 + E_1$ and $E_1 = 1 + \tfrac{1}{2} E_0$. Substituting, $E_1 = 1 + \tfrac{1}{2} (1 + E_1)$, so $E_1 = 3$ and $E_0 = 4$.

### Where the states go after k steps

Sometimes the question is not how long, but **where**. Keep a list of chances, one per state, and push them forward one step at a time. A lift sits on floor 1 of 5. Each step it goes up or down with chance one half, except at the ends where it must turn back.

{{trace: PRB-02/04.trace.md}}

Each row is built from the row above into a **fresh** list. Every row adds to 1: chance is only moved, never created. Doing k steps over a chain with m transitions costs O(k·m). When k is around 10^18 and there are only a few dozen states, raise the transition matrix to the power k by repeated squaring. That costs O(n³ log k). The matrix power article (GR-07) covers that tool.

### Why it works

> [!why] One step, then start again
> After one step you are in a new state, and the future looks exactly as if you had started there. That is what "depends only on the present state" means.

**What is being proved.** $E_s = 1 + \sum_t p(s,t) E_t$.

**Steps.** Let $T_s$ be the steps from $s$. The first step always happens. After it, you are in $t$ with chance $p(s,t)$, and the remaining steps are distributed like $T_t$. Averaging over the first move (the law of total expectation, from [[PRB-01.04]]) gives the equation.

**Uniqueness.** Suppose every state can reach a final state. Then the equations have one solution. A second solution would differ by a vector $d$ with $d_s = \sum p(s,t) d_t$. The largest $|d|$ must then be copied by all its successors, down to a final state where $d = 0$. So $d = 0$.

### What it costs

Elimination takes O(n³). That is 10^6 operations for 100 states and 10^9 for 1,000 states, which is too slow. Before you code elimination, look for structure: forward-only moves, one return state, or symmetric states you can merge.

### Example problem E1 · The unlucky streak

> A gambler needs `k` wins in a row. Each game is won with probability `p` percent. After any loss they start again. Print the expected number of games, `1 ≤ k ≤ 30`, `1 ≤ p ≤ 100`.

**Plan.** The state is the current streak. Only one return target exists, so use $a + b E_0$. The answer can be huge: with k = 30 and p = 50 it is about 2·10^9. With p = 1 and k = 12 it is near 10^24, which `double` holds to about 16 digits. Output it as a floating number, never as an integer.

A closed form exists, $E_0 = \sum_{i=1}^{k} p^{-i}$, and the stress test compares the program with it. The recurrence is what you reuse when the rule changes: for example, a loss drops you by one instead of to zero.

### Patterns that are not just heads

Waiting for `HH` takes 6 flips on average, but waiting for `HT` takes only 4. After `H`, a wrong flip for `HT` is another `H`, which still counts as a start. A wrong flip for `HH` is `T`, which throws everything away. The states are "how much of the pattern I have matched", and a mismatch may keep part of the match, exactly as in string matching. [[book:MCS:905|MCS problem 19.12 (p. 897 printed)]] compares two such waits.

### Merging states that behave alike

State counts grow quickly, so ask what the future really needs.

**Collecting cards.** A shop hands out one of `n` cards, each equally likely. How many visits until you hold all of them? The set of cards held has $2^n$ possibilities. But the chance of a new card depends only on **how many** you hold. So the states are 0 to `n`, and they only move forward. From `j` held, a new one arrives with chance $(n-j)/n$, after $n/(n-j)$ visits on average. Adding gives

$$n \left(1 + \tfrac{1}{2} + \cdots + \tfrac{1}{n}\right).$$

In words: the last card is the slow one. For a die this is 14.7 rolls.

**When merging is allowed.** Two states may be merged if, from both, the chances of reaching each merged group are the same. Card sets of equal size pass that test only because all cards are equally likely. With unequal cards the test fails, and the set itself must be the state.

**Symmetric positions.** On a ring of rooms with the exit at position 0, rooms `i` and `n − i` have the same expected time. Solving half the ring is enough. Write down the mirrored equations once, check them, and then drop the copy.

### Where the picture breaks

The signposts assume each sign depends only on the post. If the chances depend on how many steps have passed, or on the whole history, that information must join the state. A walk that avoids visited rooms needs the set of visited rooms as part of the state. Then the state count explodes.

### Mistakes and misconceptions

> [!watch] Guessing 1/p^k
> For three heads it gives 8 instead of 14. Eight is the average number of separate blocks of three until one is all heads. That is 24 flips, and runs may start anywhere.

> [!watch] Updating one list in place
> Using the same array for old and new chances lets one unit of chance move twice. After 2 lift steps the in-place loop gives 0.375 on floor 1 instead of 0.5.

> [!watch] Solving without asking whether the goal can be reached
> A room has only a door back to itself. The equation `E = 1 + E` has no solution, and the elimination divides by 0. Search first from which rooms the goal is reachable. The others get "infinite".

> [!watch] Forgetting the self-loop
> Ignoring the chance of staying gives 1 for a fair coin's first head, instead of 2.

> [!watch] Forgetting the step itself
> "Until the first head": `E = 1 + E/2`, so 2. Without the 1 the equation reads `E = E/2`, and the only solution is 0. If all results are 0, look at the right side first.

> [!watch] Dividing by a very small number
> In elimination you may meet `10^-17`, which should be 0. If you divide by it, all other digits are lost, and the result is something like `10^15`. In each column take the row with the **largest** absolute value.

> [!watch] Starting the count in the wrong state
> You want the flips until three heads in a row from the beginning, which is `E_0 = 14`. If you print `E_1`, you get 12, the value after one head has already been seen. Name the state in words beside each variable, and print the one that describes the start.

### Check yourself

**1. Compute.** A fair die is rolled until a 6 appears. Expected rolls?

<details class="answer">
<summary>Self-loop</summary>

$E = 1 + \frac{5}{6} E$, so $E = 6$.

</details>

**2. Compute.** Collect all six faces of a die. Expected rolls?

<details class="answer">
<summary>States are counts</summary>

State = faces seen. From `j` seen, a new face has chance $(6-j)/6$. Add $6/6 + 6/5 + \cdots + 6/1 = 14.7$.

</details>

**3. Find the bug.** A solution memoises a recursion on a chain that returns to state 0.

<details class="answer">
<summary>Cycle</summary>

The recursion on state 0 calls itself before it has a value. Loops need algebra or elimination.

</details>

**4. Predict.** In the lift trace, can floor 2 be occupied after 4 steps?

<details class="answer">
<summary>Parity</summary>

Yes: each step changes the floor by one. After an even number of steps the floor has the parity of the start, floor 1, so floors 1, 3 and 5. Floor 2 has chance 0.

</details>

**5. True or false.** "Two chains with the same average wait have the same distribution."

<details class="answer">
<summary>Spread</summary>

False. The average says nothing about spread; see [[PRB-02.06]].

</details>

**6. Explain it back.** Why does carrying $a + b E_0$ avoid a full solve?

<details class="answer">
<summary>One unknown</summary>

Every equation refers only to the next state and to state 0. Back-substitution leaves a single unknown, $E_0$.

</details>

**Change one thing.** Replace "a loss resets to 0" by "a loss drops the streak by one". Predict whether the chain still fits the $a + bE_0$ form. It does not: each equation then mentions the previous state, so a pair of unknowns travels along the line. With 30 states, plain elimination is the safe choice.

### Book shelf for this lesson

[[book:CPH:240|CPH, Markov chains (p. 230 printed)]] shows the lift and its transition matrix. [[book:GCP:194|GCP §11.4.3 (p. 183 printed)]] has the same example and the O(n³ log m) power. Harder hitting-time problems, such as random walks on large graphs, belong to the later probability article (PRB-04).
