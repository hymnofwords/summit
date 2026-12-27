# Practice · 10 problems

### Warm-up

**1.** f(x, y) = x²y + 3y. Partial derivatives at (2, 1)?

<details class="answer">
<summary>Solution</summary>

2xy = **4**; x² + 3 = **7**.

</details>

**2.** Gradient of the same at (2, 1): direction of steepest rise? Rise per small step of length 0.01?

<details class="answer">
<summary>Solution</summary>

(4, 7)/8.06; **0.081**.

</details>

**3.** Gradient of wᵀΣw?

<details class="answer">
<summary>Solution</summary>

**2Σw**.

</details>

### Core

**4.** Value of an option: delta 0.6, gamma 0.04, vega 0.25 (per point), theta −0.03 per day. Share +2, volatility −1 point, one day. Change?

<details class="answer">
<summary>Solution</summary>

1.2 + 0.08 − 0.25 − 0.03 = **+1.00**.

</details>

**5.** f = x² − y². What is (0, 0)?

<details class="answer">
<summary>Solution</summary>

Hessian diag(2, −2): a **saddle**.

</details>

**6.** z = xy, x = t², y = e^{t}. dz/dt at t = 1?

<details class="answer">
<summary>Solution</summary>

2t·e^t + t²·e^t = 3e = **8.15**.

</details>

**7.** Portfolio volatility σ(w) = √(wᵀΣw). Contribution to risk of asset i? Sum?

<details class="answer">
<summary>Solution</summary>

wᵢ(Σw)ᵢ/σ; the sum is **σ** (Euler, since σ is homogeneous of degree 1).

</details>

### Hard

**8.** Minimise x² + y² subject to x + y = 4. Value as a function of the 4? Derivative of the value?

<details class="answer">
<summary>Solution</summary>

c²/2 = 8; derivative **c = 4** = the multiplier (D09.05).

</details>

**9.** A function of 1,000 parameters: cost of a gradient by differences against backpropagation?

<details class="answer">
<summary>Solution</summary>

1,001 evaluations against about **4**.

</details>

### Interview

**10.** *"Delta and gamma are zero. Can you lose?"*

<details class="answer">
<summary>Solution</summary>

Yes: vega, theta, large moves, correlation, dividends, interest. "Zero" only means: zero in *these* directions, *here*.

</details>
