# Practice · 11 problems

### Warm-up

**1.** Maximum of f(x) = 12x − 3x² ?

<details class="answer">
<summary>Solution</summary>

x = 2, value **12**; f″ = −6 < 0.

</details>

**2.** Taylor to second order of ln(1 + x) at 0. Value for x = 0.1?

<details class="answer">
<summary>Solution</summary>

x − x²/2 = **0.095** (exact 0.0953).

</details>

**3.** A root lies in [1, 2]. How many bisections to an accuracy of 10⁻⁶?

<details class="answer">
<summary>Solution</summary>

2^{−n} < 10⁻⁶: **20**.

</details>

### Core

**4.** Newton for √2: x → (x + 2/x)/2 from 1.5. Two steps?

<details class="answer">
<summary>Solution</summary>

1.41667; **1.4142157**. The number of right digits doubles each time.

</details>

**5.** A bond has duration 7 and convexity 60. Yield +2%. Price change to second order? Error if only the first is taken?

<details class="answer">
<summary>Solution</summary>

−14% + 1.2% = **−12.8%**; the first order overstates the loss by 1.2 points.

</details>

**6.** A cost of trading in n parts: 400/n + 9n. Best n?

<details class="answer">
<summary>Solution</summary>

√(400/9) = 6.67: n = **7** (120.1) against 6 (120.7).

</details>

**7.** Two years of returns: average drift 7%. Must there have been a moment with a speed of exactly 7%? What does the mean value theorem need?

<details class="answer">
<summary>Solution</summary>

Yes, for a **differentiable** path. Prices are not differentiable; the statement does not transfer.

</details>

**8.** f(x) = x³ − 2x + 2, Newton from 0. What happens?

<details class="answer">
<summary>Solution</summary>

0 → 1 → 0 → 1 …: a **cycle**. Hence combine with bisection.

</details>

### Hard

**9.** Kelly: maximise 0.55·ln(1 + f) + 0.45·ln(1 − f). Best f, growth? At f = 0.2?

<details class="answer">
<summary>Solution</summary>

f = **0.10**, growth 0.0050. At 0.2: 0.55 × 0.1823 − 0.45 × 0.2231 = −0.0001: **nothing** left. Twice Kelly costs the entire growth.

</details>

**10.** By how much may one miss the best size without losing more than 10% of the growth (quadratic approximation)?

<details class="answer">
<summary>Solution</summary>

Loss ∝ (f/f* − 1)²: √0.1 = **32%** too much or too little.

</details>

### Interview

**11.** *"Ladder over a wall: height 2.4 m, 1 m from the house. Shortest ladder?"*

<details class="answer">
<summary>Solution</summary>

(a^{2/3} + b^{2/3})^{3/2} with 1 and 2.4: (1 + 1.793)^{1.5} = **4.67 m**.

</details>
