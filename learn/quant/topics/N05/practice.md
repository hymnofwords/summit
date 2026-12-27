# Practice · 9 problems

### Warm-up

**1.** At the money, S = 80, σ = 25%, T = 1/4, r = 0. Approximation?

<details class="answer">
<summary>Solution</summary>

0.4 × 80 × 0.125 = **4.0**.

</details>

**2.** Meaning of N(d₂) and N(d₁)?

<details class="answer">
<summary>Solution</summary>

Risk-neutral **probability of exercise**; delta (and the probability with the share as numeraire).

</details>

**3.** A call at 6.2 with σ = 20% and vega 0.35 per point. Market 6.9. Implied, approximately?

<details class="answer">
<summary>Solution</summary>

20 + 0.7/0.35 = **22%**.

</details>

### Core

**4.** S = 100, K = 110, σ = 30%, T = 1, r = 2%. d₁, d₂, call?

<details class="answer">
<summary>Solution</summary>

d₁ = (ln(100/110) + 0.02 + 0.045)/0.3 = −0.101; d₂ = −0.401; 100 × 0.460 − 107.82 × 0.344 = **8.9**.

</details>

**5.** Show that the drift does not appear in the pricing equation.

<details class="answer">
<summary>Solution</summary>

dΠ for the hedged portfolio C − ΔS: the dS terms cancel, there remain (Θ + ½σ²S²Γ)dt, which must equal r(C − ΔS)dt. μ occurred only in dS.

</details>

**6.** Continuous dividend yield 3%: how do the formula and delta change?

<details class="answer">
<summary>Solution</summary>

S is replaced by **S·e^{−0.03T}**; delta = e^{−qT}N(d₁).

</details>

**7.** Implied volatility from a price below the intrinsic value?

<details class="answer">
<summary>Solution</summary>

**None exists**: the price violates a bound (N02.04). Check the quotes.

</details>

**8.** How large is the error of a daily hedge for a 3-month at-the-money option (premium 5), in rough terms?

<details class="answer">
<summary>Solution</summary>

√(π/4)·vega·σ/√N ≈ 0.89 × premium/√63: ±**0.56**, 11%.

</details>

### Interview

**9.** *"Everybody knows that Black–Scholes is wrong. Why does everybody use it?"*

<details class="answer">
<summary>Solution</summary>

As a **language**: it translates a price into *one* number, comparable across strikes and time. One does not need to believe in constant volatility to do so.

</details>
