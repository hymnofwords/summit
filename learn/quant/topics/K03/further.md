# Going further · One factor, honestly

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### K03.05.b · From data to verdict

The claim: currencies that have risen over the last twelve months continue to rise. We rebuild the test completely, with three things that published charts like to leave out: **when** a number was known, **how much** is traded, and **what** it costs.

**The recipe.** Nine currencies against the euro, ECB reference rates, 334 months. At the end of each month: returns over the last 12 months, rank, long the best three, short the worst three, hold for one month. Cost 0.05% per unit traded: an assumption, not a measurement.

```output
version                                       % a year   t   turnover    after costs  t
  signal at month end, traded at that rate      -0.77   -1.0       0.45    -1.03   -1.3
  same signal, traded one day later             -0.74   -0.9       0.45    -1.01   -1.3
  signal one month old                          -0.12   -0.2       0.45    -0.39   -0.6
  WRONG: signal contains the month earned        6.42    8.7       0.44     6.15    8.4
```

**Line 1.** −0.77% a year before costs, −1.03% after. No sign of momentum.

**Line 2.** The ECB publishes its rates in the afternoon, after they have been determined. Nobody can trade at *exactly* the rate that forms the signal. So trade one day later: −1.01%, nearly the same. The result does not hang on the first day.

**Line 3.** A signal that is a whole month old: close to zero.

**Line 4.** The signal contains the month that is being earned. One line shifted by one place in the program, and it reads **+6.4% a year with t = 8.7**. A result this smooth should make you suspicious, not happy.

![The wrong version rises almost in a straight line, the honest one falls slowly.](figures/lookahead.svg)

> [!why] Turnover
> 0.45 units are traded per month, for a position of 1 (½ long, ½ short). That costs 0.45 × 0.05% × 12 = 0.27% a year. Small here. With a signal that changes daily, the same calculation would eat up everything (G07).

### How sure are we of the "no"?

```output
  first half, after costs: -1.41% a year, t = -1.1
  second half, after costs: -0.66% a year, t = -0.7
  95% interval of the fair version after costs: -2.6% to 0.5% a year
  share of 5,000 shuffled signals with at least this gross return: 0.92
```

The interval reaches from −2.6% to +0.5% a year. So a *large* advantage is excluded in this sample, a small one is not. Both halves point in the same direction. And 92% of the randomly shuffled signals did better before costs.

### What is missing

- **Interest.** Whoever holds a currency receives its interest and pays that of the other. This is not in the ECB rates. High-interest currencies would do better, and momentum portfolios often contain them. The test shows *price* momentum only.
- **Nine currencies are few.** One share of ⅙ in the franc in January 2015 shows up in the result.
- **Survival.** All nine still exist today. For currencies this matters less than for shares (K03.01), but whoever *chooses* nine today knows that they became important.
- **The variants.** We tested one version with fixed settings. Whoever tries 40 needs the bar from T03.

The verdict in one sentence: *"In ECB reference rates from 2000 to 2026, twelve-month price momentum among nine currencies earned nothing after costs (−1.0% a year, 95% interval −2.6 to 0.5); interest was not included."*

### Exercises

**1.** Turnover is 0.45 per month, the gross return +1.5% a year. At what cost per unit traded is nothing left?

<details class="answer">
<summary>Solution</summary>

1.5/(0.45 × 12) = **0.28%**.

</details>

**2.** In code the signal is `S[t]` and the return `r[t]`. What must hold for `S[t]`?

<details class="answer">
<summary>Solution</summary>

Everything in S[t] must have been known *before* the period to which r[t] refers begins. If r[t] is the return of month t, S[t] may contain returns up to and including month t − 1.

</details>

**3.** Your result is negative with t = −1.3. A colleague suggests selling momentum: "then it is +1.0%". Two objections?

<details class="answer">
<summary>Solution</summary>

The costs do not change their sign: before costs it would be +0.77%, after costs about +0.5%. And t is about 1 before costs: with *both* directions open, that is no evidence.

</details>

**4.** Write the test for the look-ahead mistake that would have caught line 4.

<details class="answer">
<summary>Solution</summary>

Replace the returns of month t and all later ones by nonsense and calculate the weights for month t again. They must not change. In line 4 they change immediately.

</details>

### The whole program

Run it with `python learn/quant/topics/K03/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""One factor test from data to costs: 12-month currency momentum, ECB reference rates against the euro."""
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "shared" / "real"))
from load import fx

COLS = ["USD", "JPY", "GBP", "CHF", "SEK", "NOK", "CAD", "AUD", "NZD"]
p = fx()[COLS].dropna()
month = p.groupby([p.index.year, p.index.month]).tail(1)     # last rate of each month
month = month.iloc[:-1] if month.index[-1].day < 25 else month
value = -np.log(month.to_numpy())                            # value of one unit of the currency in euro
r = np.diff(value, axis=0)                                   # spot return only; interest is not in the data
COST = 0.0005                                                # 0.05% per unit traded, an assumption


def weights(signal):
    """Long the best three, short the worst three, each side adds up to 1/2."""
    rank = signal.argsort(1).argsort(1)
    return np.where(rank >= 6, 1 / 6, np.where(rank <= 2, -1 / 6, 0.0))


def report(name, w, ret):
    gross = (w * ret).sum(1)
    turn = np.abs(np.diff(w, axis=0, prepend=np.zeros((1, 9)))).sum(1)
    net = gross - COST * turn
    f = lambda x: (x.mean() * 1200, x.mean() / x.std(ddof=1) * np.sqrt(len(x)))
    (a, ta), (b, tb) = f(gross), f(net)
    print(f"  {name:44} {a:6.2f}  {ta:5.1f}   {turn.mean():8.2f}   {b:6.2f}  {tb:5.1f}")
    return net


T = len(r)
cum = np.vstack([np.zeros((1, 9)), np.cumsum(r, 0)])
sig = {t: cum[t] - cum[t - 12] for t in range(12, T)}        # known at the end of month t - 1, 12 months of returns
S = np.array([sig[t] for t in range(12, T)])
print(f"{T} months, {month.index[1].date()} to {month.index[-1].date()}; first position after 12 months")
print("version                                       % a year   t   turnover    after costs  t")
fair = report("signal at month end, traded at that rate", weights(S), r[12:])
last = np.array([p.index.get_loc(d) for d in month.index])      # row of each month end
late = np.minimum(last + 1, len(p) - 1)                      # one ECB day later
r_late = np.diff(-np.log(p.to_numpy()[late]), axis=0)
report("same signal, traded one day later", weights(S), r_late[12:])
report("signal one month old", weights(S[:-1]), r[13:])
report("WRONG: signal contains the month earned", weights(S[1:]), r[12:-1])
half = len(fair) // 2
for name, x in (("first half", fair[:half]), ("second half", fair[half:])):
    print(f"  {name}, after costs: {x.mean() * 1200:.2f}% a year, t = {x.mean() / x.std(ddof=1) * np.sqrt(len(x)):.1f}")
one = 1.96 * fair.std(ddof=1) / np.sqrt(len(fair)) * 1200
print(f"  95% interval of the fair version after costs: {fair.mean() * 1200 - one:.1f}% to {fair.mean() * 1200 + one:.1f}% a year")

rng = np.random.default_rng(1)
sim = []
for _ in range(5000):                                        # the names are drawn anew each time, months stay together
    q = rng.permutation(9)
    k = rng.integers(0, len(r) - 12)
    w = np.roll(weights(S)[:, q], k, axis=0)
    sim.append((w * r[12:]).sum(1).mean())
print(f"  share of 5,000 shuffled signals with at least this gross return: {np.mean(np.array(sim) >= (weights(S) * r[12:]).sum(1).mean()):.2f}")
```

</details>
