# Going further · Averages given what you know

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

The lessons use "the average, given today's information" and "a sum that becomes an integral". This sheet says exactly what these are, and why they exist.

### M02.01.b · Conditional expectation is a random variable

E[X | A] for an event A is a number. In pricing we need more: the average of X *given everything known at time t*. This is different in each state of the world. So it is itself a **random variable**.

**On a tree** it is simple. Collect all paths that look the same so far, and give each group its average. X is the price after three days, start 100, up 10 with chance 0.4 or down 8 with chance 0.6:

```output
  known U : chance 0.40, average of X there  108.40
  known D : chance 0.60, average of X there   90.40
  known UU: chance 0.16, average of X there  119.20
  known UD: chance 0.24, average of X there  101.20
  known DU: chance 0.24, average of X there  101.20
  known DD: chance 0.36, average of X there   83.20
  known nothing: 97.60
```

![A tree with the average of the final price at each node.](figures/conditional-tree.svg)

Read it upwards. The averages after two days, averaged again with their chances: 0.4 × 119.20 + 0.6 × 101.20 = 108.40. That is the average after one day. The **tower rule**: averaging first with much information and then with little gives the same as averaging with little straight away.

### The definition without a tree

With continuous prices, each single path has probability 0, and "the average of the group" is 0/0. The way out is to define it by what it must *achieve*. Let F be the collection of events that can be decided at time t (E06). Then Y = E[X | F] is the variable with two properties:

1. Y is measurable with respect to F: its value is known at time t.
2. For each event A in F, Y and X have the same average on A: E[Y · 1_A] = E[X · 1_A].

Check with the tree, A = "first day up": 0.4 × 108.40 = 43.36. And X on A: 0.16 × 119.20 + 0.24 × 101.20 = 43.36 ✓.

<details class="proof">
<summary>Why there is only one, and why it is the best forecast</summary>

**Only one.** Suppose Y and Y′ both satisfy 1 and 2. The event A = {Y − Y′ > d}, for some d > 0, can be decided at time t, since both are known. By property 2, E[(Y − Y′)1_A] = 0. But on A the difference is larger than d, so 0 ≥ d × P(A), and P(A) = 0. This holds for each d, and with the roles exchanged. So Y = Y′ except on an event of chance 0.

**Best forecast.** Let Z be any other forecast that uses only information F. Then

E[(X − Z)²] = E[(X − Y)²] + E[(Y − Z)²].

The mixed term 2E[(X − Y)(Y − Z)] is 0: Y − Z is known at time t, and by property 2 X − Y has the average 0 on every known event, hence also when multiplied by known values. So nobody can beat Y in squared error. In the language of D06: Y is the *projection* of X onto everything known at time t.

**Existence.** For variables with a finite variance the projection gives it. In general it follows from the Radon–Nikodym theorem, the same theorem that lets us change from real to pricing probabilities (M03).

</details>

### M02.01.c · Fair games and when you may stop

A **martingale** is a process with E[M_later | today] = M_today: a fair game. Can you make money by choosing cleverly *when to stop*? Try it: a fair walk, stop as soon as you are 1 ahead.

```output
  n =    1: stopped at +1 with chance 0.5000; otherwise on average at   -1.00; mean 0.0000
  n =   11: stopped at +1 with chance 0.7744; otherwise on average at   -3.43; mean 0.0000
  n =  101: stopped at +1 with chance 0.9212; otherwise on average at  -11.69; mean 0.0000
  n = 1001: stopped at +1 with chance 0.9748; otherwise on average at  -38.68; mean 0.0000
```

You are almost certain to reach +1. But look at the third number. In the rare cases in which it does not work, you stand far below, and the mean is **0** at every n. Only without any time limit would it be +1, and for that you need infinite credit and, on average, infinite time.

**Optional stopping.** For a martingale, E[M at the stopping time] = E[M₀] holds if, for example, the stopping time is bounded, or if M stays within fixed limits until then. Without such a condition it can fail. This is again the exchange of limit and average from E06.

### M02.02.b · What the Itô integral is a limit of

Lesson 2 defined ∫H dW for step functions, and then said "take finer steps". Why is there a limit?

For step functions the isometry holds: E[(∫H dW)²] = E[∫H² dt]. Its proof is one use of conditional expectation. In the mixed terms H_s ΔW_s · H_t ΔW_t with s < t, everything except ΔW_t is known at time t. Given that, ΔW_t averages 0. So all mixed terms vanish, and only the squares remain.

The isometry is linear, so it also applies to *differences*:

$$E\Big[\Big(\int H\,dW - \int G\,dW\Big)^2\Big] = E\Big[\int (H - G)^2\,dt\Big]$$

If two step functions H and G are close to each other, so are their integrals. So a sequence of ever finer steps produces integrals that get closer and closer to *each other*. In the space of variables with a finite variance, such a sequence always has a limit (the space is **complete**, just as the real numbers have no gaps). This limit *is* the Itô integral. It does not depend on which steps you chose.

**Watch it happen** for ∫W dW on [0, 1]:

```output
  n =   4: 0.06322   formula 1/(4n) = 0.06250   average square of the sum itself: 0.436
  n =  16: 0.01567   formula 1/(4n) = 0.01562   average square of the sum itself: 0.484
  n =  64: 0.00391   formula 1/(4n) = 0.00391   average square of the sum itself: 0.496
  n = 128: 0.00195   formula 1/(4n) = 0.00195   average square of the sum itself: 0.498
```

The limit is (W₁² − 1)/2. Its average square is ½, and the last column is heading there. Twice as many steps halve the squared distance. The formula 1/(4n) comes from the isometry: within one step of length 1/n, W has moved away from its starting value by the time you reach the middle, with the variance 1/(2n), and this applies to half of the time.

> [!why] Why always the left end of the step?
> Because the position must be measurable *before* the move. With the right end you get ∫W dW larger by 1 on average: exactly the sum of (ΔW)². Mathematically possible, but it is a trader who knows the next price.

### Exercises

**1.** In the tree, calculate E[X | second day is up] and check that this is a number and not a "price process".

<details class="answer">
<summary>Solution</summary>

The average over UU and DU: (0.16 × 119.20 + 0.24 × 101.20)/0.40 = **108.40**. It is an average given *one event*. The process E[X | F_t] on the other hand assigns to each time and each state a value, using everything known by then.

</details>

**2.** M is a martingale, and you hold H_t units, with H_t known before each step. Show that your profit averages 0.

<details class="answer">
<summary>Solution</summary>

The profit is the sum of H_t(M_{t+1} − M_t). Given the information at t, H_t is a known number, and the average of M_{t+1} − M_t is 0. So each term has the conditional average 0, and by the tower rule the average 0. This requires H to be bounded (or something similar): otherwise doubling the stake would be a counterexample.

</details>

**3.** In the experiment with n = 101, check the mean from the other two numbers.

<details class="answer">
<summary>Solution</summary>

0.9212 × 1 + 0.0788 × (−11.69) = 0.9212 − 0.9212 = **0**.

</details>

**4.** The squared distance between n and 2n steps is 1/(4n). What is the squared distance between n steps and the true integral?

<details class="answer">
<summary>Solution</summary>

The differences on the way n → 2n → 4n → … have mean 0 and are unrelated, so their squares add up: 1/(4n) × (1 + ½ + ¼ + …) = **1/(2n)**.

</details>

### The whole program

Run it with `python learn/quant/topics/M02/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Conditional expectation on a small tree, stopping times, and the limit that defines the Ito integral."""
from itertools import product

import numpy as np

print("three days, up 10 or down 8, up has chance 0.4; X = price at the end, start 100")
paths = {p: (100 + sum(10 if s == "U" else -8 for s in p), 0.4 ** p.count("U") * 0.6 ** p.count("D")) for p in product("UD", repeat=3)}
for known in (1, 2):
    for start in product("UD", repeat=known):
        group = [v for p, v in paths.items() if p[:known] == start]
        prob = sum(w for _, w in group)
        print(f"  known {''.join(start):2}: chance {prob:.2f}, average of X there {sum(x * w for x, w in group) / prob:7.2f}")
print(f"  known nothing: {sum(x * w for x, w in paths.values()):.2f}")

print("\nfair walk, stop at +1 or after n steps")
for n in (1, 11, 101, 1001):
    alive = np.zeros(2 * n + 3)
    alive[n + 1] = 1.0
    won = 0.0
    for _ in range(n):
        new = np.zeros_like(alive)
        new[1:] += alive[:-1] / 2
        new[:-1] += alive[1:] / 2
        won += new[n + 2]
        new[n + 2] = 0.0
        alive = new
    left = alive.sum()
    mean_left = (alive * (np.arange(len(alive)) - n - 1)).sum() / left
    print(f"  n = {n:4}: stopped at +1 with chance {won:.4f}; otherwise on average at {mean_left:7.2f}; mean {won + left * mean_left:.4f}")

print("\nsum of W times the next step of W on [0, 1]: mean squared distance between n steps and 2n steps")
rng = np.random.default_rng(5)
fine = rng.standard_normal((40_000, 256)) / 16
for n in (4, 16, 64, 128):
    def total(steps):
        d = fine.reshape(len(fine), steps, -1).sum(2)
        w = np.cumsum(d, axis=1) - d                        # value before the step
        return (w * d).sum(1)
    a, b = total(n), total(2 * n)
    print(f"  n = {n:3}: {np.mean((a - b) ** 2):.5f}   formula 1/(4n) = {1 / (4 * n):.5f}   average square of the sum itself: {np.mean(b**2):.3f}")
```

</details>
