# Practice · 13 problems

### Warm-up

**1.** AR(1) with φ = 0.3. Autocorrelation at lag 2? Factor for the variance of the mean?

<details class="answer">
<summary>Solution</summary>

0.09; (1.3/0.7) = **1.86**.

</details>

**2.** 500 days with this φ correspond to how many independent ones?

<details class="answer">
<summary>Solution</summary>

500/1.86 = **269**.

</details>

**3.** Monthly returns, computed anew each day over 21 days. How many overlapping days do two neighbours share?

<details class="answer">
<summary>Solution</summary>

20 of 21: correlation **0.95**.

</details>

### Core

**4.** Autocorrelations 0.15, 0.10, 0.05, then 0. Newey–West with 3 lags (weights ¾, ½, ¼): factor for the variance?

<details class="answer">
<summary>Solution</summary>

1 + 2(0.1125 + 0.05 + 0.0125) = **1.35**. The full sum would be 1.6: the weights keep the result positive, at the price of a bias.

</details>

**5.** The naive t is 2.4, the factor 1.8. Corrected?

<details class="answer">
<summary>Solution</summary>

2.4/√1.8 = **1.79**.

</details>

**6.** 10 years, returns over 12 months, starting each month. Naive t = 3.5. A rough correction?

<details class="answer">
<summary>Solution</summary>

Divide by about √12·√(2/3) = 2.8: **1.24**. (For overlapping h-period sums of independent returns the variance factor is about 2h/3.)

</details>

**7.** A block bootstrap on daily data whose dependence dies after about 10 days. Block length 1, 20, 500 (of 1,000)?

<details class="answer">
<summary>Solution</summary>

1 destroys the dependence, 500 leaves only two blocks. **20 to 30**. Rough rule: n^{1/3} times a constant.

</details>

**8.** Negative autocorrelation −0.2 at lag 1. What happens to the standard error of the mean?

<details class="answer">
<summary>Solution</summary>

Factor 1 − 0.4 = 0.6: **22% smaller** than naive.

</details>

**9.** A rolling Sharpe ratio over 1 year runs from −0.8 to 2.4 over 10 years. Evidence for change?

<details class="answer">
<summary>Solution</summary>

Hardly: the standard error of each value is 1. Ten independent windows spread by about ±1.5 around the average: range about 3. Everything is as expected with a **constant** ratio.

</details>

### Hard

**10.** Volatility clusters, but the returns are uncorrelated. Are the usual standard errors of the mean right? Of the autocorrelation?

<details class="answer">
<summary>Solution</summary>

Mean: **yes** (variance of a sum of uncorrelated values). Autocorrelation: **no**, it is about √(kurtosis-like factor) too small: E[x²ₜx²ₜ₋₁]/σ⁴ > 1.

</details>

**11.** You test 1,000 days with a break in the mean at an unknown point, by taking the largest t over all break dates. Which limit instead of 1.96?

<details class="answer">
<summary>Solution</summary>

About **2.9 to 3** (the sup-test). You have searched, only over dates.

</details>

### Interview

**12.** *"Five-year returns are predicted by P/E with R² = 40%, 50 years of data. Impressed?"*

<details class="answer">
<summary>Solution</summary>

50 years are only **10** independent five-year periods. With 10 points an R² of 40% has a p of about 5%, and the predictor itself is persistent, which distorts it further. A cautious yes at most.

</details>

**13.** *"Your P&L has an autocorrelation of 0.3. Good or bad?"*

<details class="answer">
<summary>Solution</summary>

Both suspicious and useful. First: stale prices or smoothed marks? Then the annual volatility is understated by √(1.3/0.7) = 1.36 and the Sharpe ratio overstated by as much.

</details>
