# Practice · 9 problems

### Warm-up

**1.** Standard deviation of payoffs 20, N = 40,000. Standard error?

<details class="answer">
<summary>Solution</summary>

**0.1**.

</details>

**2.** Δx = 0.02, u_t = u_xx, explicit. Largest Δt?

<details class="answer">
<summary>Solution</summary>

0.5 × 0.0004 = **0.0002**.

</details>

**3.** Prices from trees with 200 and 201 steps: 5.312 and 5.348. Best guess?

<details class="answer">
<summary>Solution</summary>

**5.330**.

</details>

### Core

**4.** Show that the best control coefficient is c = cov(x, y)/var(y), and what remains.

<details class="answer">
<summary>Solution</summary>

var(x − cy) = var x − 2c·cov + c²·var y; derivative 0 → c = cov/var y. Remaining: **(1 − ρ²)·var x**.

</details>

**5.** ρ = 0.92 between option payoff and share. Factor for the paths saved?

<details class="answer">
<summary>Solution</summary>

1/(1 − 0.8464) = **6.5**.

</details>

**6.** Explicit scheme with λ = 0.6: by what is the fastest oscillation (+1, −1, +1, …) multiplied per step?

<details class="answer">
<summary>Solution</summary>

1 − 4λ = **−1.4**: after 50 steps 2 × 10⁷. With λ ≤ ½ the size is ≤ 1.

</details>

**7.** Estimate the digital's delta by simulation: why does the pathwise derivative fail?

<details class="answer">
<summary>Solution</summary>

The payoff is a step: its derivative is 0 almost everywhere, so the estimate is 0. Use the **likelihood ratio** Z/(Sσ√T) × payoff, or a smoothed step.

</details>

**8.** Work: tree error ∝ 1/n with cost n²; simulation error ∝ 1/√N with cost N. Ten times more accurate costs?

<details class="answer">
<summary>Solution</summary>

Both **100 times**. In one dimension the grid (error ∝ Δx², cost ∝ 1/Δx³ explicit) needs 32 times.

</details>

### Interview

**9.** *"How would you test your new pricer?"*

<details class="answer">
<summary>Solution</summary>

Known cases (Black–Scholes), limits (σ → 0, K → 0), parity, refinement with the expected order, a second method, and signs of the Greeks. At least one test per *way of being wrong*.

</details>
