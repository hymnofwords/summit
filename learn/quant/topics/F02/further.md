# Going further · Large samples, and choosing before measuring

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### F02.03.b · Why so many estimates become normal

The central limit theorem (E06) speaks about averages. But a Sharpe ratio is not an average, nor is a volatility. Two steps lead there.

**Step 1: the delta method.** If an estimate m̂ is close to m, then a smooth function of it is nearly a straight line there:

g(m̂) ≈ g(m) + g′(m)(m̂ − m)

So the error of g(m̂) is the error of m̂, stretched by the slope. If m̂ has the variance v/n, then g(m̂) has about **g′(m)² × v/n**.

*Example.* Volatility is the root of the variance. For normal returns the estimated variance has the standard error σ²√(2/n). The slope of √x at σ² is 1/(2σ). So the volatility has the standard error σ²√(2/n)/(2σ) = **σ/√(2n)**. With 250 days: 4.5% of its value.

**Step 2: estimates that solve an equation.** A maximum likelihood estimate makes the average score zero (F02.03). Close to the truth, the average score is nearly a straight line, with the slope −I (the information per observation). So the error is (average score)/I. The average score *is* an average, with the variance I/n. Therefore the variance of the estimate is (I/n)/I² = **1/(nI)**.

### A Sharpe ratio has a standard error too

S = mean/spread depends on *two* averages, that of r and that of r². The delta method in two dimensions gives

$$\mathrm{Var}(\hat S) \approx \frac{1}{n}\Big(1 - g\,S + \frac{k-1}{4}\,S^2\Big)$$

with the skewness g and the kurtosis k. This is the bottom of the formula in H06.04. Check it by simulation, 500 days, daily S = 0.1:

```output
normal                                 skew  -0.0, kurtosis   3.0: 0.0452 and 0.0448; plain 1/sqrt(n) 0.0447
many small gains, rare large losses    skew  -4.1, kurtosis  18.1: 0.0564 and 0.0540; plain 1/sqrt(n) 0.0447
```

In the second case the returns consist of many small gains and rare large losses. The simple 1/√n understates the uncertainty by a fifth. Strategies of this kind are exactly those that show the finest Sharpe ratios.

<details class="proof">
<summary>Deriving the variance of the Sharpe ratio</summary>

Shift and scale so that the true mean is S and the true variance 1. Let a be the error of the estimated mean, and b the error of the estimated variance. To first order:

Ŝ = (S + a)/√(1 + b) ≈ S + a − ½S·b

- Var(a) = 1/n.
- Var(b) = (k − 1)/n, since b is the average of z² − 1, and E[z⁴] − 1 = k − 1.
- Cov(a, b) = E[z · z²]/n = g/n.

So Var(Ŝ) = Var(a) − S·Cov(a, b) + ¼S²·Var(b) = (1 − gS + ¼(k − 1)S²)/n. ∎

</details>

### F02.04.b · An interval for a predictor chosen in advance

Regress y on one predictor x through zero. b̂ = Σxy/Σx² = β + Σxe/Σx². Given the x values, the error is a weighted sum of the noise, with the variance σ²/Σx². So **b̂ ± 1.97 × s/√Σx²** covers β in 95% of samples (1.97 is the t limit for 249 degrees of freedom).

This proof contains a silent assumption: *which* predictor you use was settled before you saw y.

### What happens when you choose first

Every predictor has the same true slope, 0.05. You test 1, 5, 20 or 100, keep the one with the largest |t| and report its usual interval.

```output
predictors   fixed   best, same data   best, fresh data   mean size of its slope
         1   95.5%            95.5%             94.8%   0.064
         5   94.9%            84.2%             94.9%   0.125
        20   95.2%            57.7%             94.7%   0.168
       100   94.9%             8.7%             94.8%   0.207
```

![Coverage falls from 95% to 9% with the number of predictors if chosen on the same data; with new data it stays at 95%.](figures/coverage.svg)

- **Fixed:** 95%, as promised.
- **Best of 20, same data:** the "95% interval" contains the truth in only **58%** of cases. With 100: 9%.
- **Best of 20, new data:** 95% again. The choice was made on the first data, the measurement on the second.

The last column shows why. The slope you report grows with the number of candidates, from 0.06 to 0.21, although the true one is always 0.05. (With a single predictor it is 0.064 and not 0.05, because the sizes are averaged without their sign.) You picked the one with the *luckiest noise*.

> [!why] Which truth is meant?
> Before one can count coverage, one must say *which* number the interval should cover. Berk and co-authors take the coefficient **within the chosen model**. The same predictor has a different coefficient if other predictors stand beside it. In our experiment each regression contains only one predictor and all are unrelated, so the target is simply 0.05 for each. With related predictors you would have to calculate it for each choice.

### Three honest ways

1. **Fix it beforehand.** The cheapest, if you have a reason.
2. **Split.** Choose on one part, measure on the other. You lose data, and with time series you need a gap between the parts (H03).
3. **Widen.** Use a limit that holds for *all* candidates at once. R03 calculates it.

### Exercises

**1.** Derive the standard error of ln(σ̂), the logarithm of an estimated volatility (normal returns). What is practical about it?

<details class="answer">
<summary>Solution</summary>

The slope of ln x is 1/x. So the standard error is (σ/√(2n))/σ = **1/√(2n)**, *without* σ. The interval is equally wide on the log scale for quiet and for wild assets. With 250 days: 0.045.

</details>

**2.** Daily Sharpe ratio 0.1 (1.6 a year), 500 days, skewness −4.1, kurtosis 18. Give the standard error and a 95% interval for the daily and the yearly value.

<details class="answer">
<summary>Solution</summary>

1 + 0.41 + (17/4) × 0.01 = 1.4525. Root of 1.4525/500: **0.0539**. Daily: 0.1 ± 0.106, so from −0.006 to 0.206. Yearly (× √252): from **−0.1 to 3.3**. A Sharpe ratio of 1.6 after two years is compatible with zero.

</details>

**3.** Why does the interval with new data have 95% again, although the *choice* was still the "best of 20"?

<details class="answer">
<summary>Solution</summary>

Given the choice (that is, given the first data), the second data are simply a fresh sample for *one fixed* predictor. The proof above applies word for word. That the choice was lucky does not matter to the new noise.

</details>

**4.** Someone selects on 2015–2019 and measures on 2020–2024, does not like the result, changes the list of candidates and measures on 2020–2024 again. Which column of the table are they in?

<details class="answer">
<summary>Solution</summary>

On the way from the third to the **second**. As soon as the second period influences the choice, it is no longer fresh. After enough rounds it is ordinary "same data".

</details>

### The whole program

Run it with `python learn/quant/topics/F02/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Coverage of a 95% interval: predictor fixed in advance, best of many, and best of many judged on fresh data."""
import numpy as np

rng = np.random.default_rng(3)
N, REPS = 250, 4000


def fit(x, y):
    """Slope through zero, its standard error; x: reps x days x predictors, y: reps x days."""
    sxx = (x**2).sum(1)
    b = (x * y[:, :, None]).sum(1) / sxx
    s2 = ((y[:, :, None] - b[:, None, :] * x) ** 2).sum(1) / (N - 1)
    return b, np.sqrt(s2 / sxx)


print("true slope 0.05 for every predictor, noise 1, 250 days, 4,000 repetitions")
print("predictors   fixed   best, same data   best, fresh data   mean size of its slope")
for k in (1, 5, 20, 100):
    cover = np.zeros(3)
    slope = 0.0
    done = 0
    for _ in range(REPS // 200):
        x = rng.standard_normal((200, N, k))
        beta = np.full(k, 0.05)
        noise = np.sqrt(max(0.0, 1 - 0.05**2 * (k - 1)))    # the whole noise around one predictor stays 1
        y = x @ beta + noise * rng.standard_normal((200, N))
        b, se = fit(x, y)
        i = np.abs(b / se).argmax(1)
        row = np.arange(200)
        x2 = rng.standard_normal((200, N, k))
        y2 = x2 @ beta + noise * rng.standard_normal((200, N))
        b2, se2 = fit(x2, y2)
        cover[0] += np.sum(np.abs(b[:, 0] - 0.05) < 1.97 * se[:, 0])
        cover[1] += np.sum(np.abs(b[row, i] - 0.05) < 1.97 * se[row, i])
        cover[2] += np.sum(np.abs(b2[row, i] - 0.05) < 1.97 * se2[row, i])
        slope += np.abs(b[row, i]).sum()
        done += 200
    c = cover / done
    print(f"{k:10}   {c[0]:.1%}   {c[1]:14.1%}   {c[2]:15.1%}   {slope / done:.3f}")

# Delta method: how uncertain is a Sharpe ratio?
print("\nSharpe ratio of 500 days, 20,000 repetitions: spread found by simulation, and by formula")
rare_loss = lambda n: np.where(rng.random(n) < 0.05, -np.sqrt(19), 1 / np.sqrt(19))   # mean 0, variance 1
for name, draw in (("normal", rng.standard_normal), ("many small gains, rare large losses", rare_loss)):
    r = 0.1 + draw((20_000, 500))
    s = r.mean(1) / r.std(1)
    z = draw(4_000_000)
    z = (z - z.mean()) / z.std()
    g, kurt = (z**3).mean(), (z**4).mean()
    formula = np.sqrt((1 - g * 0.1 + (kurt - 1) / 4 * 0.01) / 500)
    print(f"{name:38} skew {g:5.1f}, kurtosis {kurt:5.1f}: {s.std():.4f} and {formula:.4f}; plain 1/sqrt(n) {500**-.5:.4f}")
```

</details>
