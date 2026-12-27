# Practice · 17 problems

### Warm-up

**1.** cov(x, y) = 0.0006, var(x) = 0.0004, means 0.05% and 0.08%. Slope and intercept?

<details class="answer">
<summary>Solution</summary>

**1.5**; 0.08 − 0.075 = **0.005%**.

</details>

**2.** Correlation 0.4. R²?

<details class="answer">
<summary>Solution</summary>

**16%**.

</details>

**3.** Slope 0.9, standard error 0.3. t against 0? Against 1?

<details class="answer">
<summary>Solution</summary>

3; **−0.33**. Beta "significant" does not mean "different from 1".

</details>

### Core

**4.** log(volume) = 2 + 0.7·log(volatility). Volatility rises by 10%. Volume?

<details class="answer">
<summary>Solution</summary>

1.1^{0.7} − 1 = **+6.9%**.

</details>

**5.** log(price) = … + 0.18·D. What does D = 1 mean in percent?

<details class="answer">
<summary>Solution</summary>

e^{0.18} − 1 = **+19.7%**.

</details>

**6.** y depends on x₁ (coefficient 2) and x₂ (coefficient 3), and x₂ moves on average by 0.5 per unit of x₁. You leave out x₂. What does the regression on x₁ show?

<details class="answer">
<summary>Solution</summary>

2 + 3 × 0.5 = **3.5**: omitted-variable bias.

</details>

**7.** Two regressors with correlation 0.95. By how much do the standard errors grow against uncorrelated ones?

<details class="answer">
<summary>Solution</summary>

1/√(1 − 0.9025) = **3.2 times**.

</details>

**8.** x is measured with noise: var(true) = 4, var(noise) = 1. True slope 1. Estimated slope?

<details class="answer">
<summary>Solution</summary>

4/5 = **0.8**. Noise in x always pulls towards zero.

</details>

**9.** Residuals are larger if x is large. Is the slope biased? The error bar?

<details class="answer">
<summary>Solution</summary>

Slope **no**, error bar **yes**. Use robust errors.

</details>

**10.** 200 days, 20 regressors of pure noise. Expected R²?

<details class="answer">
<summary>Solution</summary>

About 20/199 = **10%**. Look at adjusted or out-of-sample R².

</details>

**11.** You use month as a number from 1 to 12. What are you assuming? Better?

<details class="answer">
<summary>Solution</summary>

That December is twelve times January. **11 indicators** (or waves, I02).

</details>

### Hard

**12.** A point has leverage h = 0.8 and a residual of 0.5 with s = 1. Standardised residual? What would the residual be if the point were left out of the fit?

<details class="answer">
<summary>Solution</summary>

0.5/√0.2 = 1.12; 0.5/(1 − 0.8) = **2.5**. The small residual is only small since the line runs after the point.

</details>

**13.** Show in two lines that the residuals are uncorrelated with x.

<details class="answer">
<summary>Solution</summary>

Least squares requires Σeᵢ = 0 and Σxᵢeᵢ = 0 (derivatives by a and b set to zero). Then cov(x, e) = mean(xe) − mean(x)·mean(e) = **0**. So this is no test of the model: it is always so.

</details>

**14.** A regression of y on x gives slope 0.5, of x on y 0.8. Correlation?

<details class="answer">
<summary>Solution</summary>

√(0.5 × 0.8) = **0.63**. And note that 1/0.8 = 1.25 ≠ 0.5.

</details>

### Interview

**15.** *"R² is 0.5%. Useless?"*

<details class="answer">
<summary>Solution</summary>

With daily data a correlation of 7% would be excellent: Sharpe ratio roughly 0.07 × √252 = 1.1 before costs for a single asset.

</details>

**16.** *"You double the data by copying every row. What changes?"*

<details class="answer">
<summary>Solution</summary>

Coefficients **no**; standard errors fall by √2: **wrongly**. Exactly that happens with overlapping or clustered data.

</details>

**17.** *"When would you not add an additional variable although it raises R²?"*

<details class="answer">
<summary>Solution</summary>

If it is known only later than the forecast; if it is a consequence of y; if the gain disappears out of sample; if it is nearly a copy of another one.

</details>
