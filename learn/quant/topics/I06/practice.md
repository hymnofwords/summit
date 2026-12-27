# Practice · 9 problems

### Warm-up

**1.** "A Granger-causes B." Does A cause B?

<details class="answer">
<summary>Solution</summary>

Not necessarily: A's past helps to **forecast** B. Both may follow a third one, with different speed.

</details>

**2.** Two random walks with correlation of levels of 0.9. Evidence?

<details class="answer">
<summary>Solution</summary>

**None**. Look at the changes, or test for cointegration.

</details>

### Core

**3.** VAR(1): A = [[0.5, 0.2], [0, 0.4]]. Shock of 1 in the second variable. Effect on the first after 1, 2, 3 steps?

<details class="answer">
<summary>Solution</summary>

0.2; 0.5 × 0.2 + 0.2 × 0.4 = 0.18; 0.09 + 0.2 × 0.16 = **0.122**.

</details>

**4.** Is this system stable?

<details class="answer">
<summary>Solution</summary>

Eigenvalues 0.5 and 0.4: **yes**.

</details>

**5.** Error correction: Δy = −0.15·(y − 1.2x) + noise. Gap 2. Expected change? Half-life?

<details class="answer">
<summary>Solution</summary>

**−0.30**; ln 0.5/ln 0.85 = **4.3** steps.

</details>

**6.** β = (1, −1.2) and (2, −2.4): different cointegration vectors?

<details class="answer">
<summary>Solution</summary>

**The same**: only the direction is determined. Normalise by a tradable unit, e.g. 1 share of y.

</details>

**7.** 5 series, one VAR with 4 lags. Number of coefficients? With 300 days?

<details class="answer">
<summary>Solution</summary>

5 × (20 + 1) = **105** out of 1,500 values: shrink or fewer lags.

</details>

**8.** You test 300 pairs at 5%. How many "cointegrated" ones among random walks?

<details class="answer">
<summary>Solution</summary>

About **15**.

</details>

### Interview

**9.** *"The futures lead the shares by 200 ms. How do you make money, and why perhaps not?"*

<details class="answer">
<summary>Solution</summary>

Forecast the shares from the future. But: cost of the spread, own latency, stale prints (apparent lead), others who are faster.

</details>
