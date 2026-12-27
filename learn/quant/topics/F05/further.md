# Going further · A whole curve at once

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### F05.02.b · One point is easy, a curve is not

You estimate the distribution of daily returns from 500 days: for each value t, the share of days below t. This is the **empirical distribution function** F_n(t). At *one* t it is an average of zeros and ones, and the central limit theorem gives a band of ±1.96√(p(1 − p)/n).

But you look at the *whole* curve: the tail, the middle, wherever it catches your eye. Then the question is how large the **largest** gap becomes:

$$D_n = \sup_t |F_n(t) - F(t)|$$

(**sup** is the largest value, or the limit it approaches.) This is a *uniform* statement: valid for all t at once.

### Two theorems

**Uniform law of large numbers** (Glivenko–Cantelli): D_n → 0. The entire curve settles, not just each point.

**Uniform central limit theorem** (Donsker): √n(F_n − F), as a whole random curve, approaches a **Brownian bridge**: a Brownian motion that is forced back to 0 at the end. Hence √n·D_n has a fixed limiting distribution. 95% of it lies below **1.358**, whatever the distribution of your returns, as long as it is continuous.

For 500 days: D_n < 1.358/√500 = 6.1 percentage points in 95% of cases.

<details class="proof">
<summary>Why the uniform law is true</summary>

Cut the line at points t₀ < t₁ < … < t_m, so that F rises by at most 1/m between neighbours. At each of these finitely many points the ordinary law of large numbers applies. So for large n all these gaps together are below 1/m.

Between two points both curves only *rise*. For t between t_j and t_{j+1}: F_n(t) ≤ F_n(t_{j+1}) ≤ F(t_{j+1}) + 1/m ≤ F(t) + 2/m, and likewise from below. So D_n ≤ 2/m, and m was arbitrary. ∎

The trick returns everywhere: an infinite family is controlled by *finitely many* representatives, if the family is not too rich. Learning theory measures this richness (R07).

</details>

### Where the promise breaks: dependence

All this assumes independent days. Let neighbouring days be related with φ:

```output
dependence   one point   every point, same band   every point, Kolmogorov band   95% of sqrt(n) x largest gap
phi = 0.0       94.4%                    49.9%                          96.8%         1.30
phi = 0.5       79.1%                    25.9%                          80.4%         1.79
phi = 0.9       40.6%                     1.9%                          28.0%         3.94
```

![One sample of 500 days leaves the band for one point but stays inside the band for the whole curve.](figures/band.svg)

Read the first row. The band for one point covers this one point in 94% of cases. But the whole curve lies inside only in **50%**. The picture shows one such sample. The Kolmogorov band does it properly (97%, a little cautious because we look at 97 points only).

Now the rows below. With φ = 0.5, "95%" becomes 80%. With 0.9 it becomes 28%. The number 1.358 is simply no longer the right one: it would have to be 1.79 or 3.94.

### Repair with blocks

The block bootstrap (F05.02) can be used for the *largest gap* as well: resample blocks, calculate the curve again, note its largest distance from the original curve, and take the 95% point.

```output
  blocks of  1 days: band contains the whole curve in 79% of samples
  blocks of 10 days: band contains the whole curve in 96% of samples
  blocks of 25 days: band contains the whole curve in 95% of samples
```

With blocks of one day you destroy the dependence and get the wrong 79%. With 10 or 25 days it is right again, within the accuracy of 150 samples (about ±4 points).

> [!why] What this has to do with strategies
> Replace "all points t" by "all variants of my rule". The best backtest is a **sup** over a family. Everything in this sheet returns: one variant is easy, the best of all needs a uniform statement, and dependence in time makes both worse (T03).

### Exercises

**1.** The 1% point (empirical) of 500 daily returns is −2.8%. Use the Kolmogorov band to say between which true probabilities P(return < −2.8%) lies.

<details class="answer">
<summary>Solution</summary>

0.01 ± 0.061, so between 0 and **7.1%**. Hopelessly wide in the tail: the uniform band is equally wide everywhere, and in the tail that is no help. For tails one needs methods of their own (J06).

</details>

**2.** How many independent days would make the uniform band as narrow as ±1 percentage point?

<details class="answer">
<summary>Solution</summary>

1.358/√n = 0.01, so n = **18,442**: more than 70 years.

</details>

**3.** With φ = 0.5 the needed constant is 1.79 instead of 1.358. How many independent days are 500 such days worth, for this purpose?

<details class="answer">
<summary>Solution</summary>

The width behaves like c/√n. 1.79/√500 = 1.358/√m gives m = 500 × (1.358/1.79)² = **288**.

</details>

**4.** In the proof of the uniform law, monotonicity was used. Name a family of functions for which this argument does not work, and in which the largest gap does *not* go to 0.

<details class="answer">
<summary>Solution</summary>

For example *all* functions with values 0 and 1. For each sample there is one that is 1 exactly on the observed points: its sample average is 1, its true mean 0. The gap is always 1. This family is too rich: it can explain everything and so predicts nothing. That is overfitting in its purest form.

</details>

### The whole program

Run it with `python learn/quant/topics/F05/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""A band around a whole curve: the empirical distribution of n returns."""
import numpy as np

rng = np.random.default_rng(11)
N, REPS = 500, 4000
GRID = np.linspace(0.02, 0.98, 97)


def norm_cdf(x):                                            # good to seven digits
    t = 1 / (1 + 0.2316419 * np.abs(x))
    tail = np.exp(-x * x / 2) / np.sqrt(2 * np.pi) * t * (0.319381530 + t * (-0.356563782 + t * (1.781477937 + t * (-1.821255978 + t * 1.330274429))))
    return np.where(x > 0, 1 - tail, tail)


def sample(phi, reps, n=N):
    e = rng.standard_normal((reps, n))
    x = np.empty_like(e)
    x[:, 0] = e[:, 0]
    for t in range(1, n):
        x[:, t] = phi * x[:, t - 1] + np.sqrt(1 - phi**2) * e[:, t]
    return norm_cdf(x)                                      # uniform on [0, 1], still dependent


def curve(u):
    """Share of values below each grid point."""
    return np.stack([(u <= g).mean(-1) for g in GRID], -1)


print("500 days, 4,000 repetitions. How often does the band contain the truth?")
print("dependence   one point   every point, same band   every point, Kolmogorov band   95% of sqrt(n) x largest gap")
half = 1.96 * np.sqrt(GRID * (1 - GRID) / N)
limits = {}
for phi in (0.0, 0.5, 0.9):
    gap = np.abs(curve(sample(phi, REPS)) - GRID)
    top = gap.max(1)
    limits[phi] = np.quantile(top, 0.95) * np.sqrt(N)
    print(f"phi = {phi:3}    {np.mean(gap[:, 48] < half[48]):8.1%}   {np.mean((gap < half).all(1)):22.1%}   {np.mean(top < 1.358 / np.sqrt(N)):28.1%}   {limits[phi]:10.2f}")

print("\nblock bootstrap of the largest gap, dependence 0.5, 150 samples x 300 resamples")
data = sample(0.5, 150)
for block in (1, 10, 25):
    inside = 0
    for u in data:
        base = curve(u)
        k = N // block
        start = rng.integers(0, N - block + 1, (300, k))
        pick = (start[:, :, None] + np.arange(block)).reshape(300, -1)
        cells = np.searchsorted(GRID, u)                    # first grid point at or above each value
        count = np.zeros((300, len(GRID) + 1))
        np.add.at(count, (np.arange(300)[:, None], cells[pick]), 1)
        boot = np.cumsum(count, 1)[:, :-1] / (k * block)
        width = np.quantile(np.abs(boot - base).max(1), 0.95)
        inside += np.abs(base - GRID).max() < width
    print(f"  blocks of {block:2} days: band contains the whole curve in {inside / len(data):.0%} of samples")
```

</details>
