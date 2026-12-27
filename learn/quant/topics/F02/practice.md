# Practice · 14 problems

### Warm-up

**1.** 64 daily returns, mean 0.10%, standard deviation 0.8%. Standard error? 95% interval?

<details class="answer">
<summary>Solution</summary>

**0.10%**; −0.10% to 0.30%.

</details>

**2.** An estimator is 3 too high on average with a standard deviation of 4. MSE?

<details class="answer">
<summary>Solution</summary>

9 + 16 = **25**.

</details>

**3.** The interval covers with 95%. Does the true value lie in *this* one with 95%?

<details class="answer">
<summary>Solution</summary>

Not exactly: the *procedure* hits in 95% of cases. This interval contains it or not.

</details>

### Core

**4.** Why does one divide by n − 1 in the variance? Test with n = 2 and X = 0 or 1, half each.

<details class="answer">
<summary>Solution</summary>

Samples (0,0), (0,1), (1,0), (1,1): sum of squares around the mean 0, ½, ½, 0: average ¼. True variance ¼. So divide by **1 = n − 1**, not by 2.

</details>

**5.** Which estimate has the smaller MSE for a mean μ = 0.2 with σ²/n = 1: x̄ or 0? And x̄/2?

<details class="answer">
<summary>Solution</summary>

x̄: 1. Zero: 0.04. x̄/2: bias 0.1² + 0.25 = 0.26. So **0**. Whoever knows that μ is small should shrink.

</details>

**6.** Waits 2, 3, 7, 8 (exponential). Most likely rate? Standard error by the curvature?

<details class="answer">
<summary>Solution</summary>

λ = 4/20 = **0.2**; Fisher: λ/√n = **0.1**.

</details>

**7.** A forecast for *one* new day: mean 0.1 (standard error 0.1), daily standard deviation 0.8. 95% range?

<details class="answer">
<summary>Solution</summary>

±1.96 × √(0.01 + 0.64) = **±1.58**. It hardly shrinks with more data.

</details>

**8.** Two strategies, 100 days: difference of means 0.04%, standard deviations 1% and 1%, correlation 0.95. t-value paired and unpaired?

<details class="answer">
<summary>Solution</summary>

Unpaired: 0.04/0.1414 = **0.28**. Paired: standard deviation of the difference √(2 − 1.9) = 0.316: 0.04/0.0316 = **1.26**.

</details>

**9.** A Sharpe ratio of 0.9 over 6 years. Interval?

<details class="answer">
<summary>Solution</summary>

0.9 ± 1.96/√6 = **0.10 to 1.70**.

</details>

### Hard

**10.** Uniform on (0, θ), n = 10. Compare the estimators 2x̄ and (11/10)·max. Variances?

<details class="answer">
<summary>Solution</summary>

2x̄: 4 × θ²/12/10 = θ²/30. The other: θ²/(n(n + 2)) = θ²/120. **Four times** better: the largest value knows more about the edge.

</details>

**11.** The median of normal data has variance πσ²/(2n). How many more data does it need than the mean? When would you use it anyway?

<details class="answer">
<summary>Solution</summary>

**57% more**. With fat tails or errors, where the mean suffers far more.

</details>

**12.** You estimate σ from n = 60 days. Relative standard error? And with a kurtosis of 9?

<details class="answer">
<summary>Solution</summary>

√((k − 1)/(4n)): normal **9.1%**, with 9: **18%**.

</details>

### Interview

**13.** *"A tank factory numbers its tanks 1, 2, 3, … You have captured four: 19, 40, 42, 60. How many are there?"*

<details class="answer">
<summary>Solution</summary>

max × (1 + 1/n) − 1 = 60 × 1.25 − 1 = **74**. Idea: the largest lies on average one gap below the end, and an average gap is about max/n.

</details>

**14.** *"How accurate is a volatility estimated from one year of daily data? And from one year of 5-minute data?"*

<details class="answer">
<summary>Solution</summary>

1/√(2 × 252) = **4.5%** against, in theory, 0.5%. In practice intraday data are limited by microstructure noise (I05.01). The *mean* return on the other hand is not improved at all by finer data.

</details>
