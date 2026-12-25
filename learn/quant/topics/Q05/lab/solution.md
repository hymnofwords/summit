# Lab solution

Each trade buys on A at once and sells on B `lag` steps later. To make the age limit do real work, the feed of venue B sometimes **freezes** for 5 to 30 steps: your screen keeps showing the old bid while the true price moves on.

```python
import random

def run(lag, seed=0, n=20_000, halt=(10_000, 10_100), max_age=2, unmatched_cap=2):
    """Buy on venue A, sell on venue B `lag` steps later. B is halted for 100 steps, and its feed sometimes freezes."""
    rng = random.Random(seed)
    v, A, B = 100.0, [], []
    for _ in range(n):
        v += rng.gauss(0, 0.01)
        A.append(v + rng.gauss(0, 0.01))
        B.append(v + rng.gauss(0, 0.01))

    half = 0.005                                        # half the spread on each venue
    waiting, results = [], []                           # waiting: (step when the sale is due, price paid)
    blocked = most_open = 0
    worst_open = 0.0
    shown, age, frozen_until = B[0], 0, 0
    for t in range(n - 200):
        halted = halt[0] <= t < halt[1]
        # what your screen shows for B, and how old it is
        if t >= frozen_until and rng.random() < 0.01:
            frozen_until = t + rng.randint(5, 30)
        if halted or t < frozen_until:
            age += 1
        else:
            shown, age = B[t], 0
        worst_open = min(worst_open, sum(B[t] - half - paid for _, paid in waiting))
        # second legs that are due
        if not halted:
            results += [B[t] - half - paid for due, paid in waiting if due <= t]
            waiting = [(due, paid) for due, paid in waiting if due > t]
        # a new trade?
        if t < n - 400 and shown - half > A[t] + half and age <= max_age:
            if len(waiting) >= unmatched_cap:
                blocked += 1
            elif lag == 0 and not halted:
                results.append(B[t] - half - (A[t] + half))
            else:
                waiting.append((t + lag, A[t] + half))
                most_open = max(most_open, len(waiting))
    return len(results), sum(results) / len(results), worst_open, blocked, most_open

print("lag  age limit   cap   trades  average  worst open loss  blocked  most open")
for lag, max_age, cap in ((0, 2, 2), (1, 2, 2), (5, 2, 2), (5, 10**6, 2), (5, 2, 10**6), (5, 10**6, 10**6)):
    trades, average, worst, blocked, most = run(lag, max_age=max_age, unmatched_cap=cap)
    name = lambda x: "none" if x > 1000 else x
    print(f"{lag:3d}  {name(max_age):>9}  {name(cap):>4}   {trades:6d}  {average:+.4f}  {worst:15.2f}  {blocked:7d}  {most:9d}")
```

```text
lag  age limit   cap   trades  average  worst open loss  blocked  most open
  0          2     2     4012  +0.0082             0.00        0          0
  1          2     2     4012  -0.0010            -0.05        0          1
  5          2     2     3348  -0.0008            -0.18      664          2
  5       none     2     3805  -0.0012            -0.44     1179          2
  5          2  none     4012  -0.0007            -0.20        0          5
  5       none  none     4984  -0.0033           -11.12        0         88
```

2. With no delay the average trade earns 0.0082. **One step** of delay turns that into a small loss. The bid you saw was high partly by accident, and by the time you get there the accident is over. A test that fills both legs at the same instant shows you a profit that nobody can collect.
3. and 4. Read the last four rows as one experiment, with a delay of 5 steps.

| Controls | What happens |
|---|---|
| both on | at most 2 open, worst open loss 0.13 |
| no age limit | you buy against a frozen bid; the loss grows to 0.44 |
| no cap | up to 5 open, 0.19 |
| **neither** | the halt arrives, the screen still shows a good bid, and you keep buying: **88** open units and a loss of 11.12 |

Each control alone already prevents the disaster. You keep both, because the day on which one of them fails is likely to be a bad day.

Notice what they do **not** do. The average is still slightly negative in every row with a delay. Controls limit the damage. They do not create an edge.
