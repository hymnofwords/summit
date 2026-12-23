---
id: ALG-06.07
title: "Linear systems for expected values"
level: L7
hard: false
prereqs: [ALG-06.06]
cues: ["expected number of steps", "random walk", "linear system for expectation", "Markov chain", "absorbing state"]
---

> [!story] The tipsy hotel guest
> A guest comes back late and stands at a crossing. At each crossing, the guest chooses one of the streets by chance, even the one just used. How many streets will he or she walk on average until the hotel is reached?
>
> One can try it a thousand times and take the mean. But there is an exact way: write one honest sentence for each crossing. "From here it takes one street, plus the mean of what my neighbours need." These sentences are linear equations.

### The picture: a height for each crossing

> [!picture] Expected values as heights
> Give each crossing its unknown average. The hotel has the height 0. Every other crossing lies one step above the mean of its neighbours.
>
> | On the street map | In the system |
> |---|---|
> | a crossing | an unknown `E_v` |
> | the hotel | the equation `E = 0` |
> | "one street, then somewhere" | `E_v = 1 + mean of the neighbours` |
> | all sentences together | a system with `n` equations |
> | the guest's present place | the unknown we read off |

![The hotel has value 0.](img/expected.svg)

### The idea in plain words

In a graph without cycles, one could calculate the values one after another. Here each value depends on the others, in a circle. So do not calculate one after another. Write down all relations, and let elimination solve them together.

### A tiny example by hand

A path 0 – 1 – 2 with the hotel at 2.

{{trace: ALG-06/expected.trace.md}}

Put `E1 = 1 + E0/2` into `E0 = 1 + E1`: `E0 = 2 + E0/2`, so `E0 = 4` and `E1 = 3`.

> [!pause] Predict first
> A path with 4 vertices, the hotel at the end. Guess `E0`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> 9. In general `(n − 1)²`: 1, 4, 9.
>
> </details>

Where do the equations come from? From vertex 0 there is only one road, so you take one step and stand at 1. That makes `E0 = 1 + E1`. From vertex 1, half of the steps reach the hotel, where nothing is left to do, and half go back to 0. That makes `E1 = 1 + E0/2`.

Neither value can be computed first, because each one needs the other. So this is a system of equations, not a table that can be filled in order.

### The precise version

A **Markov chain** has states. From `v` one goes to `w` with the probability `p(v, w)`. The probabilities from each `v` add up to 1. Let some states be the goal. The expected number of steps satisfies:

- `E_v = 0` for a goal,
- `E_v = 1 + Σ over w of p(v, w)·E_w` otherwise.

Bring all unknowns to the left: `E_v − Σ p(v, w)·E_w = 1`. If a step costs `c_v` in place of 1, `c_v` is on the right.

{{code: ALG-06/expected.teach.cpp region=solve}}

### Why it works

**The equation.** Split the average by the first step. It costs 1. With the probability `p(v, w)` one is in `w` afterwards, and from there the process begins anew, without memory of the past.

**Is there exactly one solution?** If the goal can be reached from everywhere: suppose there were two solutions. Their difference `d` satisfies `d_v = Σ p(v, w)·d_w`, with `d = 0` at the goal. Take the vertex with the largest value of `d`. It is a mean of its neighbours, so they all have the same largest value. This goes on along the edges until the goal, where `d = 0`. So the largest value is 0, and in the same way the smallest one.

**And if the goal cannot be reached from somewhere?** Then the average is infinite there. The system has no solution or a meaningless one. Remove such states first by a search.

**In one breath.** Each sentence is true because of the first step, and all of them together leave only one solution.

**Check on the tiny example.** `4 = 1 + 3` and `3 = 1 + (4 + 0)/2` ✓.

### What it costs

`O(n³)` for `n` states. With 500 states that is `10^8` operations, about a tenth of a second.

### Example problem E1: the way to the hotel

> **Problem.** The expected number of steps of a random walk from vertex 0 to vertex `n − 1`.
>
> Limits in the local tests: `n ≤ 6`, connected.
>
> Example: start equals goal.

**From first reading to a plan.** "On average, until …" with states that can be visited again. Without a way back, a DP over the states in reverse order is enough ([[PRB-02.04]]).

**Testing.** Start with `E = 0` and apply the equations again and again until nothing changes. That converges slowly but surely.

{{code: ALG-06/expected.contest.cpp region=snippet}}

### A graph with a triangle

The crossings 0, 1, 2 form a triangle, and from 1 a street leads to the hotel 3.

`E0 = 1 + (E1 + E2)/2`, `E1 = 1 + (E0 + E2)/3`, `E2 = 1 + (E0 + E1)/2`.

By symmetry `E0 = E2`. The first equation gives `E0 = 1 + E1/2 + E0/2`, so `E0 = 2 + E1`. The second one: `E1 = 1 + 2(2 + E1)/3`, so `E1 = 7` and `E0 = 9`. Look for such symmetries before you program: they halve the number of unknowns.

### Not only steps

**The probability of an end.** Two goals A and B: what is the chance of reaching A first? `P_A = 1`, `P_B = 0`, otherwise `P_v = Σ p(v, w)·P_w`, without the 1 ([[PRB-04.02]]).

**The number of visits.** How often is `v` visited on average before the end? Let `V_v` be this number. Then `V_v = [v is the start] + Σ over w of V_w·p(w, v)`. Now the sum runs over the **incoming** steps. With all `V` one can answer many questions at once: the expected number of steps is their sum, and the expected use of a street is `V_u·p(u, w)`.

**The long-term share.** Without a goal, a chain goes on for ever. The share of time in `v` satisfies `π_v = Σ π_w·p(w, v)` and `Σ π = 1`. One of the equations is superfluous; replace it by the last one. For a random walk on an undirected graph, no system is needed: `π_v = degree(v)/(2m)`. Web search engines have rated pages in a similar way: with the probability `d` follow a random link, otherwise jump to any page.

**Patterns with a coin.** How many tosses until HHH? The states are the numbers of heads in a row: `E0 = 1 + (E0 + E1)/2`, `E1 = 1 + (E0 + E2)/2`, `E2 = 1 + E0/2`. The solution is 14. For HTH it is only 10.

> [!pause] Quick check
> How many tosses until the first head, with an equation?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `E = 1 + E/2`, so `E = 2`.
>
> </details>

### When there are too many states

- **Order with short ways back.** On a line with steps to the neighbours only, the matrix is a band, and elimination is linear ([[ALG-06.01]]).
- **Levels.** If one can only go down between levels and moves freely within a level, solve one small system per level, from the bottom up. A grid with `n` rows and moves to the left, right and down: `O(n·m)` in total.
- **A tree.** Write `E_v = a_v·E_parent + b_v` and compute `a`, `b` from the leaves upwards. At the root the parent is missing: finished in `O(n)`.
- **One unknown.** Sometimes all values can be expressed by `x = E_0`. At the end, one equation for `x` remains.

**An example for the tree.** A leaf: `E = 1 + E_parent`, so `a = 1`, `b = 1`. A vertex with `k` children and a parent: `E_v = 1 + (E_parent + Σ(a_c·E_v + b_c))/(k + 1)`. Solve for `E_v`: `a_v = 1/(k + 1 − Σa_c)`, `b_v = (k + 1 + Σb_c)/(k + 1 − Σa_c)`.

On the path 0 – 1 – 2 – 3 with the hotel 3 as the root: `a_0 = 1`, `b_0 = 1`. For vertex 1: `a = 1/(2 − 1) = 1`, `b = (2 + 1)/1 = 3`. For vertex 2: `a = 1`, `b = (2 + 3)/1 = 5`. Now from the top down: `E_2 = 5`, `E_1 = 5 + 3 = 8`, `E_0 = 8 + 1 = 9` ✓. The odd numbers 1, 3, 5 are the costs of a single street, and their sum explains why the total is a square.

### Precision

With `double`, choose the largest pivot. A famous example shows why: `10^(−20)·x + y = 1` and `x + y = 2`. The solution is nearly `x = y = 1`. With the small pivot, the second row becomes `−10^20·y = −10^20` after rounding, so `y = 1`, and the first one gives `x = 0`. With the rows swapped, `x = 1` comes out.

For matrices of random walks, the diagonal is at least as large as the sum of the others, and elimination is harmless. If the output is wanted modulo a prime, use inverses, and the method is exact.

### Where the picture breaks

> [!picture] Where the guest differs
> A real guest learns the way. A Markov chain has no memory.
>
> | The picture suggests | What is true |
> |---|---|
> | one does not take the same street back | the model does; if not, the previous street must be part of the state |
> | the average is typical | often much shorter or much longer: the values scatter widely |
> | every guest arrives | only if the hotel can be reached from every crossing |
> | heights fall steadily towards the hotel | a dead end next to the hotel can have a high value |

### Mistakes and misconceptions

> [!watch] An ordinary equation for the goal
> If the goal also gets "1 plus the mean of its neighbours", then nobody ever arrives. The equations contradict each other, and the elimination meets a zero pivot. The goal has its own row: `E = 0`.

> [!watch] Neighbours counted only once for double streets
> Two streets to the same crossing double the probability. Add up with `-=`, as in the code, not with `=`.

> [!watch] Dividing by the wrong degree
> In `E_v` it is the degree of `v`. For the number of visits, it is the degree of the **predecessor**.

> [!watch] Including states that cannot be reached
> States A and B lead only to each other, and the start never gets there. Their equations are `a = 1 + b` and `b = 1 + a`, a contradiction. The elimination reports "singular", although the mean from the start exists. Search from the start first, and write equations only for the states you find.

> [!watch] Turning averages upside down
> Let `X` be 1 or 3 with equal chances. `E[X]` is 2, so `1/E[X] = 1/2`. But `E[1/X]` is `(1 + 1/3)/2 = 2/3`. An average passes through sums, not through division. Set up equations for the quantity that is really asked.

> [!watch] Iterating in place of eliminating
> On a path with 100 vertices, one needs about 10^4 steps on average, and iteration needs many times that until it is exact to 6 digits.

> [!watch] Rounding fractions too early
> Print with enough digits, at least 9 after the point, if the statement allows an error of 10^(−6).

### Check yourself

**1. Compute by hand.** A square 0 – 1 – 2 – 3 – 0, the goal is 2. `E0`?

<details class="answer">
<summary>Answer</summary>

By symmetry `E1 = E3`: `E0 = 1 + E1`, `E1 = 1 + E0/2`. So `E0 = 4`.

</details>

**2. Compute by hand.** A die is thrown until a six appears. The expected number?

<details class="answer">
<summary>Answer</summary>

6, from `E = 1 + 5E/6`: one throw is always needed, and with 5/6 you start again.

</details>

**3. Predict.** Does the expected value grow if a dead end is added to a crossing?

<details class="answer">
<summary>Answer</summary>

Yes, in general: the guest loses time there. For a random walk on a tree, each additional edge behind you counts.

</details>

**4. True or false.** The systems for `E` and for the number of visits have the same matrix.

<details class="answer">
<summary>Answer</summary>

Nearly: one is the other with rows and columns exchanged.

</details>

**5. Find the bug.** A learner sets up `E_v = 1 + min of the neighbours`.

<details class="answer">
<summary>Answer</summary>

That is the shortest path. For an average, the mean belongs there. With a free choice at some crossings, a mixture of both arises, and it is no longer linear.

</details>

**6. What changes if.** the guest never goes straight back?

<details class="answer">
<summary>Answer</summary>

The state is the pair (crossing, last street): `2m` states. Dead ends need a rule of their own.

</details>

**7. Explain it back.** Why are there equations at all, and not just a formula in some order?

<details class="answer">
<summary>Answer</summary>

The states depend on each other in circles. None can be calculated first.

</details>

### Change one thing

You want the expected **square** of the number of steps. Predict the equations.

`T = 1 + T'`, so `T² = 1 + 2T' + T'²`. With `F_v = E[T²]`: `F_v = 1 + 2·Σ p·E_w + Σ p·F_w`. The matrix is the same, only the right-hand side changes. First solve for `E`, then for `F`.

### Quick recap

- One equation per state: "one step, then the mean of the neighbours".
- Goal: 0. All states must be able to reach it.
- `O(n³)`; band, levels and trees are much faster.
- Probabilities, visits and long-term shares lead to similar systems.
- With `double`, take the largest pivot.
