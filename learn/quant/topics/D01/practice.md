# Practice · 11 problems

### Warm-up

**1.** Derivative of 3x⁴ − 2x + 7? Of e^{2x}? Of ln(5x)?

<details class="answer">
<summary>Solution</summary>

12x³ − 2; 2e^{2x}; **1/x** (the 5 disappears, since ln 5x = ln 5 + ln x).

</details>

**2.** f(x) = √x at x = 25: slope? Estimate √26.

<details class="answer">
<summary>Solution</summary>

1/(2·5) = 0.1; **5.1** (exact 5.099).

</details>

**3.** Is |x| differentiable at 0? Continuous?

<details class="answer">
<summary>Solution</summary>

Continuous **yes**, differentiable **no**: slope −1 on the left, +1 on the right. The payoff of an option at the strike is the same.

</details>

### Core

**4.** Derivative of x·e^{−x²/2}?

<details class="answer">
<summary>Solution</summary>

e^{−x²/2}(1 − **x²**).

</details>

**5.** lim_{h→0} (e^{h} − 1)/h? lim_{x→0} (1 − cos x)/x²? lim_{n→∞} (1 + 0.05/n)^n?

<details class="answer">
<summary>Solution</summary>

**1**; **½**; **e^{0.05}**.

</details>

**6.** Price P = 1000/(1 + y)^5. dP/dy at y = 4%? What does +0.1% in yield do?

<details class="answer">
<summary>Solution</summary>

−5000/(1.04)^6 = −3,952: price −**3.95** (from 821.9).

</details>

**7.** x² + xy + y² = 7 at the point (1, 2). dy/dx?

<details class="answer">
<summary>Solution</summary>

2x + y + (x + 2y)y′ = 0: 4 + 5y′ = 0: **−0.8**.

</details>

**8.** A volatility σ is defined by C(σ) = price, dC/dσ = 38 (vega). By how much does σ change per 0.50 of price?

<details class="answer">
<summary>Solution</summary>

1/38 per unit: 0.0132 = **1.3 points**.

</details>

### Hard

**9.** Numerical derivative of e^x at 0 with step h: forward difference. Error for h = 0.01, 10⁻⁸, 10⁻¹⁵ in double precision?

<details class="answer">
<summary>Solution</summary>

Truncation h/2: 0.005; at 10⁻⁸ about 10⁻⁸ (optimum); at 10⁻¹⁵ rounding error of about **10%**. Smaller is not always better.

</details>

**10.** Derivative of x^x?

<details class="answer">
<summary>Solution</summary>

Write e^{x ln x}: **x^x(1 + ln x)**.

</details>

### Interview

**11.** *"Which grows faster: x^{100} or 1.01^x?"*

<details class="answer">
<summary>Solution</summary>

1.01^x, for large x: 100·ln x against 0.00995·x. The crossing lies at about x = **117,000**.

</details>
