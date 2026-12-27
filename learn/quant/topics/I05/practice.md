# Practice · 8 problems

### Warm-up

**1.** EWMA with λ = 0.94, yesterday's variance 1.00 (%²), return −3%. New variance, volatility?

<details class="answer">
<summary>Solution</summary>

0.94 + 0.54 = **1.48**; 1.22%.

</details>

**2.** GARCH: ω = 0.02, α = 0.08, β = 0.90. Long-run variance? Half-life of a shock?

<details class="answer">
<summary>Solution</summary>

0.02/0.02 = **1.0**; ln 0.5/ln 0.98 = **34 days**.

</details>

### Core

**3.** Today's variance is 4 in this model. Forecast in 34 days? Average over the next 34 days?

<details class="answer">
<summary>Solution</summary>

1 + 3 × 0.5 = **2.5**; 1 + 3 × (1 − 0.98³⁴)/(34 × 0.02) = **3.2**.

</details>

**4.** Kurtosis of a GARCH(1,1) with normal shocks: 3(1 − (α+β)²)/(1 − (α+β)² − 2α²). For these values?

<details class="answer">
<summary>Solution</summary>

3 × 0.0396/(0.0396 − 0.0128) = **4.4**.

</details>

**5.** ARCH test: squares regressed on 5 lags, n = 800, R² = 0.03. Statistic, limit χ²₅ = 11.07?

<details class="answer">
<summary>Solution</summary>

**24**: clustering.

</details>

**6.** GJR: α = 0.03, γ = 0.10 extra after falls. Effect of −2% and +2% on the variance?

<details class="answer">
<summary>Solution</summary>

0.13 × 4 = **0.52** against **0.12**.

</details>

**7.** Score forecasts: variance 1 and 2, realised 1.5 in both. QLIKE = r/f − ln(r/f) − 1?

<details class="answer">
<summary>Solution</summary>

1.5 − 0.405 − 1 = **0.095**; 0.75 + 0.288 − 1 = **0.038**: too low is punished more than too high.

</details>

### Interview

**8.** *"Volatility can be forecast, returns can hardly. What use is it then?"*

<details class="answer">
<summary>Solution</summary>

Sizing: constant risk, better drawdowns, margin planning; and options, where volatility *is* the product.

</details>
