# Practice · 7 problems

### Warm-up

**1.** Swaption: annuity 4.2, forward swap rate 3%, strike 3%, normal volatility 0.8 percentage points, 1 year. Price per 100?

<details class="answer">
<summary>Solution</summary>

At the money 0.4 × 0.8 × 1 × 4.2 = **1.34**.

</details>

**2.** A cap at 4% on 6-month interest, notional 10 million, actual rate 5%. Payment for the period?

<details class="answer">
<summary>Solution</summary>

**50,000**.

</details>

### Core

**3.** Black volatility 25% at a forward of 3%. Which normal volatility approximately?

<details class="answer">
<summary>Solution</summary>

**0.75 points**. At 1% it would be 0.25: therefore one quotes normally when rates are low.

</details>

**4.** Cap − floor with the same strike = ?

<details class="answer">
<summary>Solution</summary>

A **payer swap** at this strike (parity).

</details>

**5.** Why does one use the annuity as numeraire for swaptions?

<details class="answer">
<summary>Solution</summary>

The swap rate is (d₀ − d_n)/annuity: a tradable thing divided by the annuity, so **without drift** in this measure.

</details>

**6.** In-arrears: a rate paid at the *beginning* of its period instead of the end. Correction for F = 4%, σ = 20%, T = 5, τ = 1?

<details class="answer">
<summary>Solution</summary>

≈ F²σ²Tτ/(1 + Fτ) = 0.0016 × 0.04 × 5/1.04 = 0.031%: **3 bp**.

</details>

### Interview

**7.** *"Rates are at −0.3%. What does Black do?"*

<details class="answer">
<summary>Solution</summary>

Logarithm of a negative number: **fails**. Normal model, or shifted lognormal.

</details>
