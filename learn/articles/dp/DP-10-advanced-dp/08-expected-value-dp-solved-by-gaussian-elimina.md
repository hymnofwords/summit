---
id: DP-10.08
title: "Expected-value DP solved by Gaussian elimination"
level: L7
hard: false
prereqs: [DP-10.07]
cues: ["expected value with cycles", "Gaussian elimination", "system of linear equations", "random walk hitting time", "cyclic DP"]
---

> [!story] The staircase with a trapdoor
> In a game you climb a staircase. On each step you toss a coin. With heads you go up by one. With tails a trapdoor opens and you fall down to the start. How many tosses does it take on average to reach the third step?
>
> A DP wants to calculate the values from top to bottom: "from here it takes 1 plus the mean of what follows". But "what follows" contains the start, and the start depends on all steps. The DP runs in a circle. This section shows how to break such circles, and when Gaussian elimination is really needed.

### The picture: unknowns that are carried along

> [!picture] Name the unknown and go on calculating
> If a value is not known yet, give it a name. Calculate with the name as if it were a number. At the end, an equation for it remains.
>
> | On the staircase | In the calculation |
> |---|---|
> | "on average from here" | `E_i` |
> | the start, not known yet | the unknown `x = E_0` |
> | every value so far | an expression `a·x + b` |
> | the end of the round trip | the equation `x = a·x + b` |
> | many circles inside each other | a system for Gaussian elimination |

![One equation per state.](img/gauss.svg)

### The idea in plain words

Three cases, from cheap to expensive:

1. **No circle:** an ordinary DP from the back.
2. **All circles pass through a few states:** carry these as unknowns.
3. **Circles everywhere:** one equation per state and elimination ([[ALG-06.07]]).

### A tiny example by hand

A walk on the path 0, 1, 2 with the target 2, in each step to a random neighbour:

{{trace: DP-10/gauss.trace.md}}

With an unknown: let `x = E_0`. From `E_0 = 1 + E_1` follows `E_1 = x − 1`. From `E_1 = 1 + x/2` follows `x − 1 = 1 + x/2`, so `x = 4`.

> [!pause] Predict first
> The staircase with a trapdoor and only **one** step: how many tosses?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 2. `x = 1 + x/2`.
>
> </details>

### The precise version

For states `v` with transition probabilities `p(v, w)` and costs `c(v)` per step:

`E_v = c(v) + Σ over w of p(v, w)·E_w`, and `E = 0` at the end.

{{code: DP-10/gauss.teach.cpp region=solve}}

This program solves for **all** starting vertices at once, since each unknown is read off at the end.

### Why it works

The equation splits the average by the first step. That is right, as long as the future depends only on the present state. If the end can be reached from everywhere, the system has exactly one solution; the proof is in [[ALG-06.07]].

**Why does carrying an unknown work?** All steps of the DP are linear: add and multiply by fixed numbers. An expression `a·x + b` stays of this form. So it is enough to calculate with pairs `(a, b)`.

**In one breath.** What you do not know yet gets a name, and linearity keeps it simple.

**Check on the tiny example.** `E_0 = 4`, `E_1 = 3` ✓.

### What it costs

Case 1 and 2: as an ordinary DP, with `k` unknowns `k` times as much plus `O(k³)`. Case 3: `O(n³)` for `n` states.

### Example problem E1: steps to the target

> **Problem.** For each vertex of a connected graph, the expected number of steps of a random walk to a target.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: at the target it is 0.

**From first reading to a plan.** Draw the states and the arrows. Is there a circle? If yes: through which states do all circles pass?

**Testing.** Repeated averaging until the values settle, compared to four decimals.

{{code: DP-10/gauss.contest.cpp region=snippet}}

### The staircase with a trapdoor

`E_3 = 0`, `E_i = 1 + E_(i+1)/2 + x/2` with `x = E_0`.

| step | expression `a·x + b` |
|:---:|---|
| 3 | 0 |
| 2 | `x/2 + 1` |
| 1 | `1 + (x/2 + 1)/2 + x/2 = 3x/4 + 3/2` |
| 0 | `1 + (3x/4 + 3/2)/2 + x/2 = 7x/8 + 7/4` |

So `x = 7x/8 + 7/4`, that is `x = 14`. In general for `n` steps, `2^(n+1) − 2`: 2, 6, 14, 30. With the success probability `p` it is `(1/p^n − 1)/(1 − p)`.

**Falling by only one step:** with tails you go down one (at the start you stay). Now the circles are small and everywhere. But each step is connected only with its neighbours. Look for the cost `d_i` of getting **from `i` to `i + 1`**: `d_0 = 2`, `d_i = 1 + (d_(i−1) + d_i)/2`, so `d_i = 2 + d_(i−1)`. That gives 2, 4, 6, together 12. No system is needed. This trick, "cost from one step to the next", solves many staircase problems.

> [!pause] Quick check
> How large is `d_i` if heads has the probability `p`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `d_i = 1 + (1 − p)(d_(i−1) + d_i)`, so `d_i = (1 + (1 − p)·d_(i−1))/p`.
>
> </details>

**With another coin.** For the trapdoor with `p = 3/5` and 3 steps: `(1/p³ − 1)/(1 − p) = (125/27 − 1)/(2/5) = 245/27 ≈ 9.07`. A coin that is only a little better saves a third of the tosses. For many steps the difference is enormous, since `1/p^n` grows exponentially.

### Layers with circles inside

A robot moves on a grid with `n` rows and `m` columns: it stays, or goes left, right or **down**, each with the same probability. Never up. So the circles are only within a row. Work from the lowest row upwards. For each row, there is a system with `m` unknowns, in which each one is connected only with its neighbours. Such a band is solved in `O(m)`. Together `O(n·m)` in place of `O((n·m)³)`.

**A small row.** Three cells, the row below is the goal with 0. The outer cells go to the middle or down with 1/2 each, the middle one left, right or down with 1/3 each. `E_1 = 1 + E_2/2`, `E_2 = 1 + (E_1 + E_3)/3`. With `E_1 = E_3`: `E_2 = 1 + 2(1 + E_2/2)/3`, so `E_2 = 5/2` and `E_1 = 9/4` ✓.

**In general:** find the strongly connected components of the state graph ([[GR-07.03]]). Solve them in reverse topological order. Elimination is needed only within a component.

### Staying in place

The simplest circle is a state that leads to itself: `E = 1 + s·E + (rest)`, with the probability `s` of staying. Bring it to the left: `E = (1 + rest)/(1 − s)`. That is division in place of a loop.

**Example.** On a board with the fields 0 to 4 one throws a die with 1, 2, 3. If the throw goes beyond 4, one stays. `E_4 = 0`. `E_3 = 1 + (2/3)·E_3`, so 3. `E_2 = 1 + (E_3 + 0 + E_2)/3`: `E_2·2/3 = 2`, so 3. `E_1 = 1 + (E_2 + E_3 + E_4)/3 = 3`. `E_0 = 1 + (3 + 3 + 3)/3 = 4`.

**Coupons.** Collecting `n` different pictures: with `k` still missing, a purchase brings nothing new with the probability `(n − k)/n`. So `E_k = n/k + E_(k−1)`.

### Counting and probabilities with the same circle

Not only averages run in circles. The staircase again, but now each toss of tails at step 2 ends the game as lost. What is the probability of reaching step 3? With `x = P_0`: `P_3 = 1`, `P_2 = 1/2`, `P_1 = P_2/2 + x/2 = 1/4 + x/2`, `P_0 = P_1/2 + x/2 = 1/8 + 3x/4`. So `x/4 = 1/8`, `x = 1/2`.

The plan is the same three lines each time: write the equation of the first step, carry the unknown, and solve at the end. Only the constants change: 1 per step for the average, 0 for a probability, 1 at the winning state.

**A test without theory:** simulate the game a million times with a random generator and compare the mean. An error of three digits after the point is normal. If the values differ by more, the equation is wrong, not the elimination.

### With decisions

If at some states the **player** may choose, `E_v = 1 + min over the choices`. That is no longer linear.

- Without circles: an ordinary DP with `min`.
- With circles through **one** state: do binary search on `x = E_0`. For a guessed `x`, the DP gives a value `h(x)`. If `h(x) < x`, the guess was too high. Example: "at any time you may give up and start again."
- In general: iterate over strategies. Fix a choice for each state, solve the linear system, improve the choices, and repeat until nothing changes.

### Where the picture breaks

> [!picture] Where the staircase differs
> The mean is a number, not a prediction.
>
> | The picture suggests | What is true |
> |---|---|
> | after 14 tosses one is usually at the top | the values scatter widely; the median is smaller than the mean |
> | one can start calculating anywhere | only from the end, or with a name for what is unknown |
> | every game ends | if the end cannot be reached from some state, the mean is infinite |
> | more states mean elimination | first look for layers, bands and single unknowns |

### Mistakes and misconceptions

> [!watch] Running through the DP once although there is a circle
> Then `E_0` is read before it is known. The program calculates with 0 and gives results that are too small.

> [!watch] Iterating "until it changes little"
> A walk starts in the middle of a line from 0 to 100. The mean time is `50 · 50 = 2500`. After 100 rounds, no value is above 100, because each round adds at most 1. If you stop at small changes, you are far from the goal. Small changes do not mean small errors. Eliminate exactly.

> [!watch] Dividing by `1 − s` for `s = 1`
> A state always returns to itself. Then `1 − s = 0`, and the program prints `inf`, `nan`, or a wrong number modulo a prime. The game never ends from there, so there is no finite mean. Find such states first, and exclude them or give the answer that the statement asks for.

> [!watch] Equations for states that never reach the end
> Two states that lead only to each other give `E₁ = 1 + E₂` and `E₂ = 1 + E₁`, that is `0 = 2`. The elimination finds a zero pivot or divides by almost 0. Search backwards from the end first, and leave out all states that cannot reach it.

> [!watch] Loss of digits with the unknown
> For 50 steps with the trapdoor, `x = a·x + b` has an `a` that differs from 1 by about 10^(−15). With `double`, few digits remain. Use the closed formula or the costs from step to step.

> [!watch] Modulo a prime: `1 − s` can be 0
> With `s = 2/9`, the divisor is `7/9`, a normal number. Modulo 7 it is 0, and it has no inverse. For the prime 998244353 this is very rare, and statements often promise that it does not happen. If a pivot is 0, look for another row before you give up.

> [!watch] Forgetting that costs arise in the state, not in the arrow
> From a state, two arrows lead on, each with 1/2. One costs 1 minute, the other 3. If the right-hand side is always 1, the means are too small. Here it is `(1 + 3)/2 = 2`. Weight the cost of each arrow with its chance, and add it to the state.

### Check yourself

**1. Compute by hand.** The staircase with 2 steps and the trapdoor?

<details class="answer">
<summary>Answer</summary>

`E_1 = 1 + x/2`, `x = 1 + E_1/2 + x/2 = 3/2 + 3x/4`: `x = 6`.

</details>

**2. Compute by hand.** A game: win with 1/3, lose with 1/6, otherwise repeat. How many rounds?

<details class="answer">
<summary>Answer</summary>

2. With the chance 1/2 the round is repeated: `E = 1 + E/2`.

</details>

**3. Predict.** And the probability of winning it?

<details class="answer">
<summary>Answer</summary>

2/3, from `P = 1/3 + P/2`. Winning is twice as likely as losing.

</details>

**4. True or false.** If the state graph has no circle but states can stay in place, elimination is necessary.

<details class="answer">
<summary>Answer</summary>

False. Bring the part that stays in place to the left side and divide by `1 − s`. Without circles, all other values are already known.

</details>

**5. Find the bug.** In the staircase with small falls, a learner writes `d_i = 1 + d_(i−1)/2`.

<details class="answer">
<summary>Answer</summary>

After falling, one has to climb `i − 1` to `i` **and** `i` to `i + 1` again: `(d_(i−1) + d_i)/2`.

</details>

**6. What changes if.** `n = 10^5` states form a tree?

<details class="answer">
<summary>Answer</summary>

Write each value as `a·E_parent + b` and go from the leaves to the root: `O(n)`.

</details>

**7. Explain it back.** When is one unknown enough?

<details class="answer">
<summary>Answer</summary>

If all circles pass through one state. Without it, the graph has no circle, and an ordinary DP is possible.

</details>

### Change one thing

The trapdoor leads to the start only from every **second** step; from the others you just stay. Predict the change.

Nothing in the method. For these steps, `E_i = 1 + E_(i+1)/2 + E_i/2`, so `E_i = 2 + E_(i+1)`. In the calculation with pairs that is one more line.

### Quick recap

- Look first whether and where the states form circles.
- One name per bottleneck state, and calculate with `a·x + b`.
- Layers and components: small systems one after another.
- Staying: divide by `1 − s`.
- With decisions, it is no longer linear: binary search or improving strategies.
