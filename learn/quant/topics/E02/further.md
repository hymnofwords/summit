# Going further · Two alarms

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### E02.04.b · By hand first

Crises are rare: on 2% of all days. An alarm recognises 90% of them. On quiet days it goes off by mistake in 10% of cases. The alarm sounds. How probable is a crisis?

Imagine 10,000 days.

| | Alarm | No alarm | Total |
|---|---|---|---|
| Crisis | 180 | 20 | 200 |
| Quiet | 980 | 8,820 | 9,800 |
| Total | **1,160** | 8,840 | 10,000 |

![Among 1,160 alarm days only 180 are crisis days.](figures/alarms.svg)

180 of 1,160: **15.5%**. Five out of six alarms are false, although the alarm is "90% right". There are just so many more quiet days.

### Then by simulation

The simulation does not know Bayes. It invents days, sounds the alarm and counts:

```output
       1,000 days:       137 alarms, crisis in 0.1314 of them, plus or minus 0.0566
     100,000 days:    11,508 alarms, crisis in 0.1562 of them, plus or minus 0.0066
  10,000,000 days: 1,160,279 alarms, crisis in 0.1550 of them, plus or minus 0.0007
```

With 1,000 days there are only 137 alarms, and the result is uncertain by ±5.7 percentage points. For half the uncertainty you need *four times* as many days. Note what counts: not the number of days but the number of **alarms**. For a rare condition you simulate many days and keep few.

### A second alarm

A second, similar alarm goes off as well. If both are *independent* (given the state):

0.02 × 0.9² against 0.98 × 0.1²: 0.0162 against 0.0098, so **62%**. From 15 to 62, through one confirmation.

And now the reality. Both alarms use the same price feed, and in half of all cases the second one merely repeats the first:

```output
two alarms that share a data source half of the time: 0.2418
```

Only **24%**. Most double alarms are now the *same* error twice.

> [!why] The question before every multiplication
> "Given the state, does the second piece of evidence tell me something new?" Two analysts with the same source, two indicators from the same prices, two backtests on the same period: each of these is less than two pieces of evidence.

### Exercises

**1.** Derive the 24% by hand.

<details class="answer">
<summary>Solution</summary>

Crisis: half of the time the second repeats (0.9), half of the time it is independent (0.81): 0.02 × 0.855 = 0.0171. Quiet: 0.98 × (0.5 × 0.1 + 0.5 × 0.01) = 0.98 × 0.055 = 0.0539. 0.0171/0.0710 = **24.1%**.

</details>

**2.** How low must the false alarm rate be so that one alarm means a crisis with 50%?

<details class="answer">
<summary>Solution</summary>

0.018 = 0.98f, so f = **1.84%** instead of 10%.

</details>

**3.** The simulation with 100,000 days says 0.1562, the formula 0.1552. A mistake?

<details class="answer">
<summary>Solution</summary>

No. The uncertainty is ±0.0066. The difference of 0.0010 is well within it. Without the interval you could not judge that.

</details>

**4.** You want the simulated value accurate to ±0.001. How many days?

<details class="answer">
<summary>Solution</summary>

1.96√(0.155 × 0.845/k) = 0.001 gives k ≈ 503,000 alarms, divided by 0.116: about **4.3 million** days.

</details>

### The whole program

Run it with `python learn/quant/topics/E02/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""A conditional probability by hand and by simulation: an alarm that is usually right."""
import numpy as np

rng = np.random.default_rng(3)
crisis, hit, false = 0.02, 0.90, 0.10
alarm = crisis * hit + (1 - crisis) * false
print(f"P(alarm) = {alarm:.4f}, P(crisis | alarm) = {crisis * hit / alarm:.4f}")
again = crisis * hit**2 / (crisis * hit**2 + (1 - crisis) * false**2)
print(f"two independent alarms: {again:.4f}")

for n in (1_000, 100_000, 10_000_000):
    c = rng.random(n) < crisis
    a = np.where(c, rng.random(n) < hit, rng.random(n) < false)
    k = a.sum()
    p = (a & c).sum() / k
    print(f"  {n:>10,} days: {k:>9,} alarms, crisis in {p:.4f} of them, plus or minus {1.96 * np.sqrt(p * (1 - p) / k):.4f}")

c = rng.random(10_000_000) < crisis
u = rng.random((2, 10_000_000))
bad = rng.random(10_000_000) < 0.5                          # half of all false alarms come from a shared data fault
one = np.where(c, u[0] < hit, u[0] < false)
two = np.where(bad, np.where(c, one, one), np.where(c, u[1] < hit, u[1] < false))
both = one & two
print(f"two alarms that share a data source half of the time: {(both & c).sum() / both.sum():.4f}")
```

</details>
