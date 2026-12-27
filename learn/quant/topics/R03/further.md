# Going further · More predictors than days

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### R03.02.b · What each predictor costs

Least squares with d predictors on n days has an average squared error (of the fitted values) of about **σ²d/n**. Every predictor costs 1/n, useful or not. With 150 predictors on 200 days three quarters of the noise is fitted along with everything else. With d > n there is no unique solution.

Now suppose that only k of the d matter, and you do not know which. Theory says that a good method pays about

$$\sigma^2\,\frac{k \ln d}{n}$$

times a constant. d now stands *inside a logarithm*. From 100 to 1,000 candidates the price rises by half, not tenfold.

```output
    d   least squares   d/n     lasso   chosen   2 k ln(d) / n
   10           0.057   0.050   0.135      5.2   0.115
   50           0.247   0.250   0.236      4.8   0.196
  150           0.754   0.750   0.274      4.1   0.251
 1000           not possible    0.317      4.0   0.345
```

![Error of least squares and lasso against the number of predictors.](figures/price.svg)

With 10 predictors least squares wins: 0.057 against 0.135. The lasso shrinks the useful weights too, and with few candidates that is not worthwhile. With 50 they are level. With 150 the lasso is almost three times better, and with 1,000 it is the only one that exists.

<details class="proof">
<summary>Where ln d comes from</summary>

The lasso must decide which predictors are only noise. For a useless predictor (scaled to mean square 1) the average of x_j·e is a normal variable with the spread σ/√n. Among d of these, the *largest* is about σ√(2 ln d/n), because P(|Z| > √(2 ln d)) is below about 1/d.

So a penalty of λ = σ√(2 ln d/n) silences nearly all useless ones. Each useful one is shrunk by about λ. That costs λ² each, so in total k·λ² = 2σ²k·ln d/n. This is the last column of the table. The rigorous proof (MIT 18.S997, chapter 2) gives the same form with larger constants, and for the lasso it needs a condition on how strongly the predictors are related.

</details>

> [!watch] Assumptions that returns violate
> The theory assumes independent noise of equal size and *few* strong effects. Daily returns have changing volatility, and in finance there are often many tiny effects instead of a few. Then "sparse" is the wrong picture, and ridge is often the better choice.

### R03.03.b · The price of having looked

You choose one predictor from d and want an interval that remains true, *no matter how you chose*. For this the limit must hold for the largest |t| among all candidates (F02 shows what happens otherwise).

```output
    d   unrelated   related 0.8   Bonferroni
    1        1.96          1.96         1.96
   10        2.80          2.52         2.81
  100        3.47          2.92         3.48
```

With 100 unrelated candidates you need 3.47 instead of 1.96. The Bonferroni rule (divide 5% by 100) gives nearly the same. If the candidates are strongly related (0.8), 2.92 is enough: they are fewer *different* attempts.

If you may also put together whole *models* from the predictors, there are many more possibilities: each coefficient within each of the 2^d selections. Berk and co-authors calculate the limit for this too. It lies between the one above and Scheffé's, which holds for every combination at all and grows like √d. With d = 100 Scheffé needs 11.2.

> [!picture] A ladder of honesty
> One predictor fixed: 1.96. One of 100 chosen: 3.5. Any linear combination of 100: 11.2. The freer your search, the higher the bar.

### Exercises

**1.** You have 250 days and 60 candidates and believe that about 4 matter. Estimate the price for least squares and for a good selection method, in units of σ².

<details class="answer">
<summary>Solution</summary>

Least squares: 60/250 = **0.24**. Selection: 2 × 4 × ln 60/250 = **0.13**. To be compared with the possible gain: if all signals together explain 2% of the variance, *both* prices are far above it.

</details>

**2.** Why does the lasso lose against least squares with d = 10?

<details class="answer">
<summary>Solution</summary>

It pays for its insurance: it shrinks the 5 useful weights as well, at a cost of about 2 × 5 × ln 10/200 = 0.115. Least squares pays only 10/200 = 0.05 for all ten. The insurance is worthwhile only when there are many useless candidates.

</details>

**3.** You find the best of 100 unrelated predictors with t = 3.1. Is that evidence?

<details class="answer">
<summary>Solution</summary>

Not at 5%: the largest of 100 pure noise values exceeds **3.47** in 5% of cases. 3.1 is quite ordinary for a winner: the chance is about 1 − (1 − 0.0019)^100 = **18%**.

</details>

**4.** Which is more honest for a monthly newsletter "signal of the month", chosen from 500 indicators: Bonferroni or the limit for related candidates?

<details class="answer">
<summary>Solution</summary>

The limit for *related* candidates, computed from the indicators' own correlations, for example with the coin experiment of T03. Bonferroni (z = 3.89 for 500) is always safe, but unnecessarily strict if the 500 indicators are variations of ten ideas. Using 1.96 would be wrong in any case.

</details>

### The whole program

Run it with `python learn/quant/topics/R03/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Many predictors, few that matter: least squares against the lasso, and the price of having looked."""
import numpy as np

rng = np.random.default_rng(2)
N, K = 200, 5


def lasso(x, y, lam, sweeps=60):
    """Coordinate descent for 1/(2n) |y - xb|^2 + lam |b|_1; columns of x have mean square 1."""
    n, d = x.shape
    b, r = np.zeros(d), y.copy()
    active = range(d)
    for s in range(sweeps):
        move = 0.0
        for j in active:
            z = b[j] + x[:, j] @ r / n
            new = np.sign(z) * max(abs(z) - lam, 0.0)
            if new != b[j]:
                r += x[:, j] * (b[j] - new)
                move = max(move, abs(new - b[j]))
                b[j] = new
        active = range(d) if s % 5 == 4 else np.flatnonzero(b)
        if move < 1e-5 and s % 5 == 0:
            break
    return b


print("200 days, 5 useful predictors with weight 0.3, noise 1, 20 repetitions: average squared error of the fitted values")
print("    d   least squares   d/n     lasso   chosen   2 k ln(d) / n")
for d in (10, 50, 150, 1000):
    e_ols, e_lasso, size = [], [], []
    for _ in range(20):
        x = rng.standard_normal((N, d))
        x /= np.sqrt((x**2).mean(0))
        beta = np.zeros(d)
        beta[:K] = 0.3
        y = x @ beta + rng.standard_normal(N)
        b = lasso(x, y, np.sqrt(2 * np.log(d) / N))
        e_lasso.append(((x @ (b - beta)) ** 2).mean())
        size.append((b != 0).sum())
        if d < N:
            e_ols.append(((x @ (np.linalg.lstsq(x, y, rcond=None)[0] - beta)) ** 2).mean())
    ols = f"{np.mean(e_ols):.3f}   {d / N:.3f}" if e_ols else "not possible "
    print(f"{d:5}   {ols:>21}   {np.mean(e_lasso):.3f}   {np.mean(size):6.1f}   {2 * K * np.log(d) / N:.3f}")

print("\nlimit for |t| that holds for whichever single predictor you pick (5% error), 400,000 draws")
print("    d   unrelated   related 0.8   Bonferroni")
z = rng.standard_normal((400_000, 1))
top0, top8 = np.zeros(400_000), np.zeros(400_000)
marks = {1: 1.960, 10: 2.807, 100: 3.481}                    # normal quantile at 1 - 0.025 / d
for j in range(1, 101):
    e = rng.standard_normal(400_000)
    top0 = np.maximum(top0, np.abs(e))
    top8 = np.maximum(top8, np.abs(np.sqrt(0.8) * z[:, 0] + np.sqrt(0.2) * e))
    if j in marks:
        print(f"{j:5}   {np.quantile(top0, .95):9.2f}   {np.quantile(top8, .95):11.2f}   {marks[j]:10.2f}")
```

</details>
