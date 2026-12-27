# Practice · 7 problems

### Warm-up

**1.** Vasicek: a = 0.2, b = 4%, r = 2%. Expected rate in 5 years?

<details class="answer">
<summary>Solution</summary>

4 − 2e^{−1} = **3.26%**.

</details>

**2.** Long-run standard deviation with σ = 1%?

<details class="answer">
<summary>Solution</summary>

1%/√0.4 = **1.58%**.

</details>

### Core

**3.** Chance of a negative rate in 5 years?

<details class="answer">
<summary>Solution</summary>

Standard deviation 1% × √((1 − e^{−2})/0.4) = 1.47%: N(−2.22) = **1.3%**.

</details>

**4.** CIR: Feller condition 2ab ≥ σ². a = 0.2, b = 4%, σ = 15%?

<details class="answer">
<summary>Solution</summary>

0.016 < 0.0225: **violated**, the rate can reach 0.

</details>

**5.** Ho–Lee fits today's curve with one time-dependent drift. What does it fit *not*?

<details class="answer">
<summary>Solution</summary>

The volatilities (swaptions), and rates may wander without limit.

</details>

**6.** HJM: σ(t, T) = σ constant. Drift of the forward rate?

<details class="answer">
<summary>Solution</summary>

σ·∫σ = **σ²(T − t)**. The volatility fixes the drift.

</details>

### Interview

**7.** *"One-factor or two-factor model for an option on the 10-year minus 2-year spread?"*

<details class="answer">
<summary>Solution</summary>

At least **two**: with one factor all rates are perfectly correlated, and the spread hardly has any volatility of its own.

</details>
