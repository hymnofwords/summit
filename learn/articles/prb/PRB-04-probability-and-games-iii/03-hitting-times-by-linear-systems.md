---
id: PRB-04.03
title: "Hitting times by linear systems"
level: L7
hard: false
prereqs: [PRB-04.02]
cues: ["hitting time", "linear system", "Gaussian elimination", "Markov chain", "random walk on a graph"]
---

> [!story] The lost tourist
> A tourist in an old town takes a random street at every corner. The hotel is at one corner. The concierge wants to know how many streets the tourist walks, on average, before arriving. No corner can be handled alone: each depends on its neighbours, and they depend back on it.

When states depend on each other in **cycles**, no order of recursion works. Write **one linear equation per state** and solve them together by **Gaussian elimination**.

### The picture: the old town

> [!picture] Equations on a path
> Each corner adds one step to the average of its neighbours.
>
> | In the town | In the mathematics |
> |---|---|
> | a corner | a state |
> | expected streets to the hotel | `h_v` |
> | pick a street at random | average over neighbours |
> | arriving | `h_t = 0` |
> | corners depending on each other | a linear system |

![Walking a street costs one step.](img/hitting.svg)

### The idea in plain words

How many steps does it take on average to reach the target? Take one step. Now you stand at a random neighbour, and the same question starts again. So the average from here is 1, plus the average of the neighbours' averages.

You cannot compute one place first, because each depends on its neighbours, and often in a circle. So write down one equation per place and solve them together.

`h_t = 0` and, for every other `v`, `h_v = 1 + (1/deg v) Σ h_u` over neighbours `u`. Solve the `n` equations.

### A tiny example by hand

Path 0 - 1 - 2, hotel at 2.

> [!pause] Before the table: predict
> Expected steps from 0?

> [!pause] Predict first
> Start in the middle of the path: why is the answer more than 1?

<details class="answer">
<summary>Then check</summary>

Half the time the tourist walks to the dead end and has to come back: `h_1 = 3`.

</details>

{{trace: PRB-04/hitting.trace.md}}

`h_0 = 4`, `h_1 = 3`.

### The precise version

In matrix form `(I - P') h = 1`, where `P'` is the transition matrix with the target row and column removed. The system has a unique solution when the target is reachable from every state.

{{code: PRB-04/hitting.teach.cpp region=solve}}

Rules to remember:

1. **One unknown per state.**
2. **Target equation is h equals 0.**
3. **Every other row adds the step cost 1.**
4. **Solve with elimination, modulo a prime or in floating point.**

### Why it works

**In one breath.** Each equation says: one step, then wherever you land, continue from there.

**In more detail.** Condition on the first move from `v`. It costs one step and lands on neighbour `u` with probability `1/deg v`, after which the expected remaining number is `h_u`. Linearity gives the equation. Uniqueness: if two solutions differ by `d`, then `d_t = 0` and every `d_v` is the average of its neighbours. A vertex where `|d|` is largest forces all its neighbours to the same value, and following a path to `t` shows the maximum is 0.

**Check on the tiny example.** `h_0 = 1 + h_1 = 4`, `h_1 = 1 + (4 + 0)/2 = 3`. ✓

### What it costs

`O(n³)` for a dense system: `n = 300` is about `2.7·10^7` operations. Trees solve in `O(n)`, and grids with narrow width in `O(n · w²)`.

### Example problem E1: tourist

> **Problem.** Expected steps from vertex 0 to vertex `n-1` on a connected graph, modulo `10^9+7`.
>
> Limits: Tests use `n ≤ 6`.
>
> Example: `n = 2` with one edge gives 1.

**Plan.** Gauss-Jordan on the system.

**Testing.** Compared with exact determinants of the integer form of the same equations.

**Contest version.**

{{code: PRB-04/hitting.contest.cpp region=snippet}}

### Absorption probability

The same system with right side 0 and boundary values 1 and 0 gives the chance of reaching one target before another.

### Trees

Each `h_v` can be written as `a_v h_parent + b_v`, computed bottom up.

### Banded systems

If states form a grid of width `w`, elimination in row order stays within a band.

### Self-loops

`h = 1 + p h + (1-p) g` solves to `h = g + 1/(1-p)`: remove the self-loop algebraically.

### Worked example: the network of resistors

On an undirected graph there is a surprising connection to electricity. Replace every edge by a resistor of 1 ohm. Let `R(u, v)` be the resistance between two vertices and `m` the number of edges. Then

`(steps from u to v) + (steps back from v to u) = 2 · m · R(u, v)`.

**Path 0 - 1 - 2:** two edges, resistance 2. There and back: `2 · 2 · 2 = 8`. By symmetry 4 in each direction. ✓ That is the result of the tiny example.

**Triangle:** between two corners lies one direct resistor of 1, and beside it a way over two resistors, together 2. In parallel: `1·2 / (1 + 2) = 2/3`. There and back `2 · 3 · 2/3 = 4`, so 2 each way. ✓

**A bridge edge** has resistance 1. So there and back over a bridge takes exactly `2m` steps on average, no matter what the graph looks like on both sides.

Two uses. First, you have a check for your elimination on small graphs, because series and parallel circuits can be worked out in your head. Second, you get bounds: between any two vertices the resistance is at most their distance. So a walk needs at most `2 · m · dist` steps for there and back. On a graph with `n` vertices and `m` edges a random walk finds its goal within an expected `2 · m · n` steps.

### Worked example: many starts, one goal

The system gives the times from **all** starts to one goal at once, because the unknowns are the starts. If instead you need the times from one start to **all** goals, that seems to require one elimination per goal.

With the inverse of a single matrix it can be done together. Remove the goal's row and column, and each goal leads to a different matrix, but they differ only a little. For `n` up to 300 it is simpler to run the elimination for each goal with a shared part, or to compute the resistances of all pairs from one inverse and use the formula above.

So ask first in which direction the many questions point: many starts are free, many goals cost extra.

### Where the picture breaks

> [!picture] Where the town differs
> The tourist has no memory.
>
> | The picture says | What to remember |
> |---|---|
> | they avoid the street just used | state includes the last edge |
> | streets have different lengths | cost per edge instead of 1 |
> | some corners unreachable | no finite answer |
> | thousands of corners | need structure or iteration |

### Mistakes and misconceptions

> [!watch] Computing the times by recursion
> On the path 0 - 1 - 2, the time from 0 needs the time from 1, and that one needs the time from 0 again. The recursion never ends, and remembering results does not help, because none is ever finished. Write equations and solve them together.

> [!watch] Leaving out the 1 for the step
> Without it, each place equals the average of its neighbours, and the target is 0. The only solution is 0 everywhere. If your program prints zeros, look at the right-hand side first.

> [!watch] Giving the target an ordinary row
> If the hotel also gets "1 plus the average of its neighbours", nobody ever arrives, and the times have no finite solution. The elimination finds a zero pivot or huge numbers. The row for the target is `h_t = 0`.

> [!watch] Dividing by a pivot that is 0
> The system can be solvable and still show a 0 in the current corner. Dividing gives `inf`, and `nan` spreads from there. Swap with a lower row that has a non-zero entry; in decimals take the one with the largest absolute value.

> [!watch] Integer division for the share of a neighbour
> In C++ `1 / 3` is 0. All neighbours disappear from the equations, and each time becomes 1. In decimals write `1.0 / degree`, modulo a prime use the inverse of the degree.

> [!watch] An absolute tolerance for large answers
> On a path of 1,000 places the time is 10^6 and on harder graphs far more. A `double` has 15 to 16 digits, so an answer near 10^12 cannot be right to 10^-6. Compare the relative error, or work modulo a prime if the statement does.

> [!watch] A state that forgets something
> "The tourist never goes straight back" depends on where they came from. With one unknown per place that cannot be expressed, and the result belongs to another walk. Use a pair (place, previous place), and count the new unknowns before you choose the method.

### Check yourself

**1. Predict.** Single edge, start next to target.

<details class="answer">
<summary>One move</summary>

1. The only road leads to the target, so the first step always arrives.

</details>

**2. True or false.** Iterating the equations many times converges when the target is reachable.

<details class="answer">
<summary>Contraction</summary>

True. Each round adds the chance that the walk is still on its way, and these chances shrink to 0. It may take many rounds.

</details>

**3. Find the bug.** m[v][to] = share instead of minus share.

<details class="answer">
<summary>Signs</summary>

The equation is `h_v - share · h_to - … = 1`. The unknowns move to the left side and change their sign.

</details>

**4. What changes if....** there are two targets?

<details class="answer">
<summary>Boundary</summary>

Both rows are fixed at 0. The walk ends as soon as it meets either of them.

</details>

**5. Compute by hand.** Triangle, start to one other corner.

<details class="answer">
<summary>h = 1 + h/2</summary>

2. In each step the chance to hit the target is 1/2, so you wait two steps on average.

</details>

**6. Explain it back.** Why is the solution unique?

<details class="answer">
<summary>Maximum</summary>

The difference of two solutions is an average of its neighbours and 0 at the target. Its largest value then spreads to all neighbours, down to the target, so it is 0.

</details>

**7. Cost.** n=500 dense?

<details class="answer">
<summary>Cube</summary>

About 4·10^7 multiplications for the elimination, `n³ / 3`, and at most `1.25·10^8` in the plain version.

</details>

### Worked example: a triangle with a tail

Take corners 0, 1, 2 joined as a triangle, and a hotel 3 attached to corner 2. The equations are `h_0 = 1 + (h_1 + h_2)/2`, `h_1 = 1 + (h_0 + h_2)/2`, and `h_2 = 1 + (h_0 + h_1 + 0)/3`. Corners 0 and 1 are mirror images, so `h_0 = h_1 = x`. The first equation becomes `x = 1 + x/2 + h_2/2`, giving `x = 2 + h_2`. Then `h_2 = 1 + 2x/3 = 1 + (4 + 2 h_2)/3`, so `h_2 = 7` and `x = 9`. Symmetry turned three unknowns into two. Always look for it before eliminating.

### Elimination step by step

For the path of three the rows, with unknowns `h_0, h_1, h_2`, are `1 -1 0 | 1`, then `-1/2 1 -1/2 | 1`, then `0 0 1 | 0`. Add half of the first row to the second: it becomes `0 1/2 -1/2 | 3/2`, and doubling gives `0 1 -1 | 3`. Add it to the first row to get `1 0 -1 | 4`. Finally add the third row to both: `h_0 = 4`, `h_1 = 3`, `h_2 = 0`.

In code the same steps run modulo a prime, where one half is the number `500000004`. There is no rounding, so a pivot is usable exactly when it is non-zero. In floating point pick the row with the largest absolute value in the column, which keeps errors small.

### Why not just iterate

One may start with all zeros and apply the equations again and again. The values rise towards the answer. This is easy to write and needs no matrix, but the speed of convergence depends on how long the walk takes: if the expected time is a million steps, you need millions of sweeps. Elimination costs the same whatever the graph. Iteration is still useful when the matrix is huge and sparse and the walk is short, or when each state takes a maximum over choices, which makes the system non-linear.

### Structure that saves time

On a tree rooted at the target, the expected time to go from `v` to its parent equals the sum of degrees in the subtree of `v`. Each child subtree is visited some number of times on average, and the arithmetic cancels to that neat total. So on a path from 0 to 2 the step from 0 to 1 costs 1 and the step from 1 to 2 costs `1 + 2 = 3`, total 4, as computed above.

On a ring of `n` corners the expected time between corners at distance `d` is `d(n - d)`, the fair gambler's duration again. On a complete graph every other corner is reached next with chance `1/(n-1)`, so the answer is `n - 1`. These three shapes are worth memorising as tests for your elimination code.

When the states form a layered graph where you can only stay or go forward, no elimination is needed: process layers backwards and remove each self-loop by `h = (1 + Σ others)/(1 - p_stay)`. Cycles that run through several states are what force a real linear solve, and then only inside each strongly connected component, solved in reverse topological order.

### In a contest

The hard part of a hitting-time problem is choosing the states, not solving them. List everything that influences the next move. Then count: up to a few hundred states, plain elimination works; up to a hundred thousand, you need a tree, a layered order, a narrow band or small cycles. If the statement gives a grid with one side at most ten, elimination by rows within the band is almost certainly intended.

Check that an answer exists. If some state reachable from the start cannot reach the target, the expected time is infinite and the system is singular. Search backwards from the target first, and treat the unreachable states as the statement requires.

Debug with shapes whose answers you know: a single edge gives 1, a path of length `d` started at one end gives `d^2`, a complete graph on `n` corners gives `n - 1`, and a ring gives `d(n - d)`. These four catch sign errors, a missing step cost and a wrong degree. When the answer is printed modulo a prime you cannot eyeball it, so keep a floating point version of the same code for checking.

### Change one thing

Probability of reaching the hotel before the police station. Predict. Set the two boundary rows to 1 and 0 and drop the `+1`.

### Variants and extensions

- **Where does it end?** Set the wanted end to 1 and the others to 0. The equations have the same form, without the "+1".
- **Costs on edges.** Replace the "+1" by the average cost of the next step.
- **Trees.** Write each vertex as `a·(parent) + b` and go from the leaves to the root. That takes linear time.
- **Walks along a line.** Each row has only few numbers next to the diagonal. Elimination then costs `n·w²` for width `w` ([[ALG-06.07]]).

### What to practise next

- Solve the triangle by hand.
- Code elimination.
- Then turn to games on graphs.

### Quick recap

- State per unknown.
- Target is zero.
- Add the step.
- Eliminate.
