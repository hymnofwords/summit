---
id: PRB-04.02
title: "Random walks on graphs and gambler's ruin"
level: L7
hard: false
prereqs: [PRB-04.01]
cues: ["random walk", "gambler's ruin", "first step analysis", "absorbing barriers", "linear recurrence"]
---

> [!story] The night at the fair
> A visitor has three tickets and keeps playing a booth game: each round wins one ticket or loses one. They go home when they hold ten tickets or none. They do not care how long the night lasts, only how likely they are to leave with ten.

A **random walk** with two **absorbing** ends is solved by looking only at **the first step**. The result, **gambler's ruin**, is a short closed formula.

### The picture: the booth

> [!picture] A walk between two walls
> Each state leads to its two neighbours until an end is hit.
>
> | At the fair | In the mathematics |
> |---|---|
> | tickets held | position `a` |
> | one round | step up or down |
> | leaving with ten | absorbed at `N` |
> | leaving with none | absorbed at 0 |
> | chance of success from here | `h_a` |

![The past does not matter, only the current count.](img/ruin.svg)

### The idea in plain words

A gambler with `a` coins plays until they are broke or own `N`. How likely is it that they reach `N`? After one round, it is the same question again, with one coin more or one coin less. So each chance is the weighted average of its two neighbours. The two ends are known: 0 when broke, 1 at the goal. In a fair game the chances lie on a straight line: with 3 coins and the goal 10, the chance is 3/10. An unfair game bends the line.

As formulas:

`h_i = p h_{i+1} + q h_{i-1}` with `h_0 = 0` and `h_N = 1`. Solving gives `h_a = (1 - r^a) / (1 - r^N)` with `r = q/p`, and `a/N` when the game is fair.

### A tiny example by hand

Fair game, target 4, start 1.

> [!pause] Before the table: predict
> Chance of reaching 4?

> [!pause] Predict first
> If `p` is slightly below one half and `N` is large, is `h_a` near `a/N`?

<details class="answer">
<summary>Then check</summary>

No. It is near `r^{-(N-a)}`, which is tiny: a small edge against you compounds.

</details>

{{trace: PRB-04/ruin.trace.md}}

`1/4`; the chances from 0 to 4 are evenly spaced.

### The precise version

With `d_i = h_{i+1} - h_i`, the recurrence says `p d_i = q d_{i-1}`, so `d_i = r^i d_0`. Summing from 0 to `N-1` must give 1.

{{code: PRB-04/ruin.teach.cpp region=solve}}

Rules to remember:

1. **Write one equation per state** from its first step.
2. **Put the boundary values in.**
3. **Treat the fair case separately.**
4. **Differences turn it into a geometric series.**

### Why it works

**In one breath.** The chance of winning from here is the average of the chances after one step.

**In more detail.** Condition on the first round. With chance `p` the walk is at `i+1` and the future behaves like a fresh game from there; with chance `q` it is at `i-1`. So `h_i = p h_{i+1} + q h_{i-1}`. Rearranged, `p (h_{i+1} - h_i) = q (h_i - h_{i-1})`, so successive differences form a geometric sequence with ratio `r`. Then `h_a = d_0 (1 + r + ... + r^{a-1})` and `h_N = 1` fixes `d_0`.

**Check on the tiny example.** Fair, `N = 4`, `a = 1`: `1/4`, as in the trace. ✓

### What it costs

Two modular powers and a few inverses: `O(log N)`.

Even `N = 10^18` needs only about 60 squarings per power. A table of all chances would need `N` entries. The fair game must be treated separately, because `1 - r` is 0 there.

### Example problem E1: booth

> **Problem.** Chance of reaching `N` before 0 from `a` when each round is won with probability `x/y`, modulo `10^9+7`.
>
> Limits: Tests use `N ≤ 12`.
>
> Example: `a = 0` gives 0 and `a = N` gives 1.

**Plan.** Closed formula with the fair case split off.

**Testing.** Compared with solving the recurrence step by step with an unknown first value.

**Contest version.**

{{code: PRB-04/ruin.contest.cpp region=snippet}}

### Expected duration

`T_i = 1 + p T_{i+1} + q T_{i-1}` with `T_0 = T_N = 0`. In the fair case `T_i = i (N - i)`.

### One wall

As `N` grows, a fair walker reaches 0 with probability 1, while an upward-biased walker escapes with probability `1 - q/p`.

### Steps of other sizes

With several step sizes the recurrence has higher order; solve it as a linear system or by the banded structure.

### Martingale view

In a fair game the expected position never changes, so `N · h_a = a`.

### Worked example: a small disadvantage

At roulette you win an even bet with chance about 0.49. You have 50 coins and want 100. If you always bet one coin, `q/p = 0.51/0.49 = 1.041`. The formula simplifies when the goal is twice the start: the chance is `1 / (1 + (q/p)^50)`. That gives **0.119**.

If you bet all 50 at once, it is 0.49.

| start and goal | chance with single coins |
|:---|:---:|
| 10 of 20 | 0.401 |
| 50 of 100 | 0.119 |
| 500 of 1,000 | 0.000000002 |

Every single round is almost fair. But the disadvantage grows exponentially with the number of coins. In a long game the drift grows with the number of rounds, and the luck only with its square root. So in an unfavourable game play few large rounds, and in a favourable one many small ones.

For a program this has a consequence. With `N = 10^18` do not compute powers of `q/p` as `double` without care: they become infinite or 0. For real-valued output divide the numerator and denominator by the larger power first.

### Worked example: a walk on a ring

Six towns lie on a ring. A walker starts in town 0 and goes left or right with equal chance. Which town will be visited **last**?

One expects the opposite town 3. But each of the other five towns is last with the same chance, `1/5`.

The reason: town `t` is last exactly if both neighbours of `t` are visited before `t` itself. Look at the moment when the walker first reaches **one** of the two neighbours. From there, he must reach the other neighbour before `t`. That is a gambler's ruin with one step to `t` on one side and `n - 2` steps to the other neighbour. This situation is the same for every `t`, so the chance is the same. By the fair formula it is `1 / (n - 1)`.

The argument did not solve a single equation. It found the moment after which all cases look alike.

### Where the picture breaks

> [!picture] Where the fair differs
> Rounds are identical and independent.
>
> | The picture says | What to remember |
> |---|---|
> | the booth changes its odds | solve a system instead |
> | you bet more than one ticket | other step sizes |
> | you can leave early | a stopping decision |
> | draws are possible | ignore them or rescale p |

### Mistakes and misconceptions

> [!watch] Using the general formula in a fair game
> For `p = q` the ratio `r` is 1, and `(1 - r^a) / (1 - r^N)` becomes 0/0. In decimals you get `nan`, and modulo a prime 0. In a fair game the answer is `a / N`. Test for `r = 1` first.

> [!watch] Turning `r` upside down
> For `p = 2/3`, start 1 and goal 2, the right value is 2/3. With `r = p/q = 2` instead of `q/p = 1/2` you get `(1 - 2)/(1 - 4) = 1/3`: the chance of the opponent. Check: a better player must have a chance above `a/N`.

> [!watch] Swapping the values at the ends
> `h_0 = 0`, because a broke player cannot win any more, and `h_N = 1`. With the ends swapped you compute the chance of going broke. The two add up to 1, so the mistake looks reasonable for a start in the middle.

> [!watch] Comparing remainders as if they were chances
> Modulo 7, one half is the number 4 and one third is 5. So "5 is greater than 4" would mean 1/3 > 1/2. Remainders have no order. Decide `p = q` or `p > q` with the original fractions.

> [!watch] A denominator that is 0 modulo the prime
> `1 - r^N` can be a multiple of the prime although `r` is not 1. Modulo 7 with `r = 2`, `2³ = 8 = 1`, so `N = 3` gives a division by 0. For large primes it is rare. Then the fraction has to be cancelled first, or the statement excludes it.

> [!watch] Counting draws as losses
> With win 0.3, loss 0.2 and draw 0.5 the player is better than the opponent. If draws become losses, the ratio is `0.7/0.3` and the player nearly always goes broke. A draw changes nothing except the time. Use `r = 0.2/0.3`.

> [!watch] Simulating the game
> A fair game from the middle of `N = 10^6` lasts `a(N - a)`, about 2.5·10^11 rounds on average. And 10,000 repetitions still give only two digits. The formula needs two powers.

### Check yourself

**1. Predict.** Fair, start 5, target 10.

<details class="answer">
<summary>Even spacing</summary>

1/2, since the chance in a fair game is `a / N`.

</details>

**2. True or false.** The duration from the middle of a fair game of width N is about N squared over 4.

<details class="answer">
<summary>i(N-i)</summary>

True. The mean duration is `a(N - a)`, and `a = N/2` gives `N²/4`.

</details>

**3. Find the bug.** h_i = p h_{i-1} + q h_{i+1}.

<details class="answer">
<summary>Direction</summary>

A win leads up to `i + 1`, so `p` belongs to `h_{i+1}` and `q` to `h_{i-1}`.

</details>

**4. What changes if....** success means hitting 0?

<details class="answer">
<summary>Mirror</summary>

One of the two ends is reached with certainty, so the answer is `1 - h_a`.

</details>

**5. Compute by hand.** p=2/3, a=1, N=2.

<details class="answer">
<summary>r = 1/2</summary>

2/3. The first round ends the game, because 1 is only one step from 0 and from 2. It is won with 2/3.

</details>

**6. Explain it back.** Why differences?

<details class="answer">
<summary>Geometric</summary>

Each difference between neighbours is `r` times the one before. So they form a geometric series, which has a closed sum.

</details>

**7. Cost.** N=10^18?

<details class="answer">
<summary>Powers</summary>

Two fast powers and one inverse. Each needs about 60 squarings and some extra products, together about 200 multiplications.

</details>

### Worked example: an unfair booth

Let the chance of winning a round be one third, the start 2 and the target 4. Then `q/p = 2`. The formula gives `(1 - 2^2) / (1 - 2^4) = (-3)/(-15) = 1/5`. In the fair game the same start would give one half. A modest edge against the visitor has cut the chance to a fifth, and it gets worse fast: with start 10 and target 20 the value is `1/(1 + 2^10)`, under one in a thousand, although the visitor is still halfway.

### Worked example: how long does it last

In the fair game the expected number of rounds from `i` is `i(N - i)`. Check the equation `T_i = 1 + (T_{i-1} + T_{i+1})/2` with `N = 4`: the values are 0, 3, 4, 3, 0, and indeed `3 = 1 + (0 + 4)/2` and `4 = 1 + (3 + 3)/2`. From the middle of a game of width `N` the night lasts about `N^2/4` rounds. That square is the signature of a random walk: to travel a distance `d` it needs about `d^2` steps.

To derive it, write `u_i = T_{i+1} - T_i`. The equation says `u_i = u_{i-1} - 2`, so the differences fall steadily by 2, and `T` is a downward parabola. The two zeros at 0 and `N` fix it completely.

### Worked example: one barrier

A walker starts at position 1 and moves up with chance `p`, down with chance `q`. Will they ever hit 0? Put the second wall at `N` and let `N` grow. The chance of reaching 0 first is `1 - (1 - r)/(1 - r^N)`. If `r > 1`, meaning downward bias, `r^N` explodes and the chance tends to 1. If `r < 1`, it tends to `r = q/p`. In the fair case it is `1 - 1/N`, which also tends to 1: a fair walker always comes home, but the expected time to do so is infinite.

### A check by conservation

In a fair game your expected fortune does not change from one round to the next, and this stays true at the moment you stop. You stop with `N` with probability `h` and with 0 otherwise, so `N h = a`. One line replaces the whole recurrence. For a biased game the quantity `r^{position}` has the same property: after one step its expectation is `p r^{i+1} + q r^{i-1} = r^i (p r + q/r) = r^i (q + p)`. Stopping at either wall gives `r^a = h r^N + (1 - h)`, and solving for `h` returns the formula.

### Recognising the shape

The walk is often disguised. Counting votes where one candidate must stay ahead, a queue that grows and shrinks, a token moving on a line of cells, or the score difference in a match that ends when someone leads by two are all walks between walls. For the match that needs a lead of two, the states are the difference -2 to 2, and from level the chance of winning is `p^2 / (p^2 + q^2)`: the formula with `a = 2` and `N = 4`.

### In a contest

In a contest the walk rarely announces itself. Look for one quantity that moves up or down by one and a process that stops when it reaches either of two values. Name that quantity, write down the two walls, and check that the probabilities of the step do not depend on where you are or on the history. If they depend on the position, the closed formula is gone, but the recurrence on differences still works: `d_i = (q_i / p_i) d_{i-1}`, and a running product replaces the power.

Watch the size of `N`. Up to a million, the running product or even the recurrence with an unknown first difference is fine. Up to `10^18`, only the closed formula survives. And watch the fair case: when `p` equals `q` modulo the prime the general formula divides by zero, so test for it first. Print the chances for a small target and confirm that they rise from 0 to 1 as the start moves up; a swapped ratio shows immediately as a curve that bends the wrong way.

Durations follow the same method with an extra 1 in every equation. Problems that ask for the expected number of rounds are often solved by adding that constant and nothing else, so write the probability solution first and reuse its structure.

### Change one thing

Each round also has a chance of a draw, which leaves the tickets unchanged. Predict. The answer is the same with `p` and `q` rescaled by their sum.

### Variants and extensions

- **How long does it last?** With fair steps between 0 and `N`, the expected time from `k` is `k·(N − k)`.
- **Only one barrier.** A fair walk reaches 0 with certainty in the end, but the expected time is infinite.
- **On a circle.** Cut it at the target. The walk becomes a line with two barriers.
- **Different odds per place.** The differences `h(k + 1) − h(k)` form a product of quotients `qₖ/pₖ`. Prefix sums give all answers.

### What to practise next

- Fill in the fair table for target 5.
- Code the formula.
- Then walk on a general graph.

### Quick recap

- First step.
- Boundary values.
- Geometric differences.
- Fair case is a over N.
