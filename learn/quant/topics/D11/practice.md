# Practice · 8 problems

### Warm-up

**1.** e^{0.1} by a Taylor polynomial of degree 2. Error bound?

<details class="answer">
<summary>Solution</summary>

1.105; remainder ≤ e^{0.1} × 0.001/6 = **0.00018**.

</details>

**2.** Yields 3% at 2 years and 4% at 5 years. At 3 years, linear? At 10 years?

<details class="answer">
<summary>Solution</summary>

**3.33%**; the line gives 5.67%: extrapolation, do not believe it.

</details>

### Core

**3.** Simpson's rule for ∫₀^1 x³ dx with 2 intervals?

<details class="answer">
<summary>Solution</summary>

(0 + 4 × 0.125 + 1)/6 = **0.25**: exact up to degree 3.

</details>

**4.** The integral ∫₀^∞ e^{−x²}dx on a finite grid: which substitution?

<details class="answer">
<summary>Solution</summary>

x = t/(1 − t), dx = dt/(1 − t)²; or simply cut at 6: the rest is below 10⁻¹⁶.

</details>

**5.** Ridge for singular values 10 and 0.1 with λ = 1: by which factors are the two directions shrunk?

<details class="answer">
<summary>Solution</summary>

s²/(s² + λ): **0.99** and **0.0099**. Only the badly determined direction is suppressed.

</details>

**6.** A polynomial of degree 9 through 10 yields. What can go wrong?

<details class="answer">
<summary>Solution</summary>

It oscillates between the points, especially at the edges, and forward rates may become negative. **Splines** or fewer parameters.

</details>

### Hard

**7.** 5 quadrature points per dimension, 10 dimensions. How many evaluations? Monte Carlo with 100,000: relative error for σ/μ = 1?

<details class="answer">
<summary>Solution</summary>

5¹⁰ = 9.8 million; **0.3%**. From about 4 or 5 dimensions on, chance wins.

</details>

### Interview

**8.** *"Your price function is computed by a Monte Carlo with 10,000 paths. How do you compute its delta?"*

<details class="answer">
<summary>Solution</summary>

The same random numbers at S + h and S − h; or the derivative inside the average (pathwise). With *new* random numbers the error is σ/(h√n) and explodes for small h.

</details>
