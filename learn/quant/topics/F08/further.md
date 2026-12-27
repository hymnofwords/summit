# Going further · Many shares, many days

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

A **panel** follows the same units over time: 80 shares, 50 weeks. That is richer than one long series or one large cross-section. It also offers two new ways of deceiving yourself.

### F08.03.b · Between shares or within a share?

Does more trading narrow the spread? You put all 4,000 share-weeks into one regression.

```output
80 shares, 50 weeks. Does more trading narrow the spread? True effect -0.50
  all rows together          -1.20
  only averages of the shares -1.99
  within each share          -0.49
```

![Four shares: each falls gently, but the four together fall steeply.](figures/within.svg)

The true effect is −0.50. All rows together say −1.20. The averages of the shares say −1.99. (The picture shows four invented shares of the same kind, so that single points can be seen.)

The reason is a quantity that nobody recorded: the *quality* of the company. Good companies are traded more **and** have narrower spreads for other reasons. The regression attributes both to trading.

**The remedy.** Look only at the question: when *the same* share is traded more than *usual for itself*, is its spread narrower than usual? For this, subtract the share's own average from each value, on both sides. Everything that is constant for a share disappears, whether you know it or not:

y_it − ȳ_i = β(x_it − x̄_i) + (e_it − ē_i)

This is the **within estimator**: −0.49.

<details class="proof">
<summary>What exactly drops out, and what the big regression mixes</summary>

Let y_it = a_i + βx_it + e_it, where a_i is the unknown quality effect of share i. The average over time is ȳ_i = a_i + βx̄_i + ē_i. Subtract: a_i is gone.

In the regression with all rows the slope is β + Cov(x, a)/Var(x). In our example x = q + noise, so Var(x) = 2, and a = 8 − 1.5q, so Cov(x, a) = −1.5. That gives −0.5 − 0.75 = −1.25 in theory, against the −1.20 in the sample.

With averages over 50 weeks almost only q remains in x̄: slope ≈ −0.5 − 1.5/1.02 = −1.97.

</details>

### What fixed effects cannot do

- **Something that changes over time** remains. If a company becomes better *during* the year, it is traded more and gets narrower spreads, and you are back at the beginning.
- **Reverse causality** remains. Perhaps a narrow spread attracts trading, not the other way round.
- **What never changes cannot be estimated.** The effect of the industry disappears together with a_i.
- **Measurement errors weigh more**, because subtracting removes much of the true variation and none of the noise.

### F08.03.c · Few groups

On one day all shares share the same shocks. So days are the clusters (F04). The usual cluster formula needs *many* clusters. How many are "many"? Here there is no effect at all, so |t| should exceed the limit in 5% of cases:

```output
days   rows    each row separate   by day, limit 1.96   by day, limit of t   wild bootstrap by day
   5     500             50.9%               22.3%                 9.4%                 0.0%
  10    1000             53.4%               13.0%                 7.7%                 5.7%
  50    5000             55.8%                7.3%                 6.5%                 5.8%
```

- **Each row separately:** in half of the cases a "discovery", from nothing. More shares do not help.
- **By day, limit 1.96:** with 50 days acceptable, with 10 days 13%, with 5 days 22%.
- **Limit from the t distribution with (days − 1) degrees of freedom:** clearly better, still a little too high.
- **Wild bootstrap by day:** impose "no effect", flip the sign of the residuals of *whole days* by coin, and compare your t with the t values that arise. With 10 days it is almost exact.

With 5 days the bootstrap says **0%**. This is not a triumph. With 5 coins there are only 32 patterns, and in pairs they give the same |t|. The smallest possible p-value is therefore 2/32 = 6.25%, so it can never go below 5%. The data are simply not enough. Cameron and Miller recommend coins with more than two sides below about ten clusters.

> [!why] Back to pricing factors
> The two-pass test of lesson 3 (Fama–MacBeth) estimates one slope per *day* and then uses the spread of these daily slopes. That is the same idea: the day is the independent unit. It handles shocks shared by a day, but not persistence from one day to the next.

### Exercises

**1.** In a panel, one share has x = 10, 12, 14 and y = 5.0, 4.6, 4.2, another x = 20, 22, 24 and y = 9.0, 8.6, 8.2. Calculate the within slope and look at all six points together.

<details class="answer">
<summary>Solution</summary>

Within: −0.4 per 2 units, so **−0.2** in both shares. All together, y *rises* with x (means 12 → 4.6 and 22 → 8.6): slope positive, about +0.34. The sign is reversed, because the shares differ in level.

</details>

**2.** How large is the slope with all six points, exactly?

<details class="answer">
<summary>Solution</summary>

Around the total means 17 and 6.6: between the shares 6 × 5 × 2 = 60, within −3.2, so 56.8. Denominator: 6 × 25 + 16 = 166. Slope **0.342**.

</details>

**3.** You have 3,000 shares and 6 months with a monthly signal. A colleague clusters by share and reports t = 9. What do you say?

<details class="answer">
<summary>Solution</summary>

All 3,000 shares share the shocks of the same **6 months**. Clustering by share treats them as independent of each other. The months are the bottleneck: 6 clusters. Report one slope per month and their spread, limit 2.57 (t with 5 degrees of freedom).

</details>

**4.** With 6 clusters, what is the smallest two-sided p-value of the wild bootstrap with ordinary coins?

<details class="answer">
<summary>Solution</summary>

2⁶ = 64 patterns, in mirrored pairs: 2/64 = **3.1%**.

</details>

**5.** Fixed effects for shares *and* days are included. Name a remaining rival explanation for "trading narrows spreads".

<details class="answer">
<summary>Solution</summary>

Something that affects *one* share on *particular* days: news about the company. It increases trading and moves the spread at the same time. Neither the share's average nor the day's average contains it.

</details>

### The whole program

Run it with `python learn/quant/topics/F08/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Panels: the same shares over many days. Fixed effects, and too few groups."""
import numpy as np

rng = np.random.default_rng(6)

print("80 shares, 50 weeks. Does more trading narrow the spread? True effect -0.50")
quality = rng.normal(0, 1, 80)[:, None]                      # never observed
activity = 1.0 * quality + rng.normal(0, 1, (80, 50))
spread = 8 - 0.5 * activity - 1.5 * quality + rng.normal(0, 1, (80, 50))
slope = lambda x, y: ((x - x.mean()) * (y - y.mean())).sum() / ((x - x.mean()) ** 2).sum()
within = lambda a: a - a.mean(1, keepdims=True)
print(f"  all rows together          {slope(activity, spread):.2f}")
print(f"  only averages of the shares {slope(activity.mean(1), spread.mean(1)):.2f}")
print(f"  within each share          {slope(within(activity), within(spread)):.2f}")

print("\nno effect at all, but shocks shared by a whole day: how often is |t| above the limit (should be 5%)?")
print("days   rows    each row separate   by day, limit 1.96   by day, limit of t   wild bootstrap by day")
T95 = {5: 2.776, 10: 2.262, 50: 2.010}
for days in (5, 10, 50):
    n, hits, reps = 100, np.zeros(4), 1000
    signs = rng.choice([-1.0, 1.0], (399, days))
    for _ in range(reps):
        x = rng.normal(0, 1, (days, 1)) + rng.normal(0, 1, (days, n))
        y = rng.normal(0, 0.5, (days, 1)) + rng.normal(0, 1, (days, n))
        x -= x.mean()
        y -= y.mean()
        sxx = (x**2).sum()
        b = (x * y).sum() / sxx
        e = y - b * x
        plain = b / np.sqrt(e.var() / sxx)
        fix = days / (days - 1)
        t = b / np.sqrt(fix * ((x * e).sum(1) ** 2).sum()) * sxx
        # wild bootstrap: impose "no effect", flip the sign of whole days
        xy, xx = (x * y).sum(1), (x * x).sum(1)
        bb = signs @ xy / sxx
        score = signs * xy - bb[:, None] * xx
        tb = bb * sxx / np.sqrt(fix * (score**2).sum(1))
        hits += [abs(plain) > 1.96, abs(t) > 1.96, abs(t) > T95[days], np.mean(np.abs(tb) >= abs(t) - 1e-12) < 0.05]
    print(f"{days:4}   {days * n:5}   {hits[0] / reps:15.1%}   {hits[1] / reps:17.1%}   {hits[2] / reps:18.1%}   {hits[3] / reps:18.1%}")
```

</details>
