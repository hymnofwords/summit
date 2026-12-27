# Practice · 7 problems

### Warm-up

**1.** Sales on 100 days, 80 of them zero, average size of the others 5. Forecast per day (Croston)?

<details class="answer">
<summary>Solution</summary>

5 × 1/5 = **1**.

</details>

**2.** Quantity between 0 and 1: which transformation?

<details class="answer">
<summary>Solution</summary>

**Logit**: ln(p/(1 − p)).

</details>

### Core

**3.** Hourly data with daily and weekly season. Full dummies for both? Waves with K = 4 and 3?

<details class="answer">
<summary>Solution</summary>

23 + 6 (or 167 for each hour of the week); 8 + 6 = **14** coefficients.

</details>

**4.** Total forecast 100, parts 40, 35, 30. Reconcile proportionally? By variances if part 3 has four times the variance of the others (total fixed)?

<details class="answer">
<summary>Solution</summary>

38.1, 33.3, 28.6; correction −5 spread 1 : 1 : 4: **39.2, 34.2, 26.7**.

</details>

**5.** Two forecasts with error variances 4 and 9, uncorrelated. Weights?

<details class="answer">
<summary>Solution</summary>

9/13 and 4/13: variance **2.77**.

</details>

**6.** The log model forecasts 4.0 with σ = 0.5. Median? Mean?

<details class="answer">
<summary>Solution</summary>

e^4 = 54.6; × e^{0.125} = **61.9**.

</details>

### Interview

**7.** *"1,000 series, 1 hour of time. Which model?"*

<details class="answer">
<summary>Solution</summary>

A simple common baseline (seasonal naive, exponential smoothing), measured by rolling origin; manual work only on the few series with large value *and* large error.

</details>
