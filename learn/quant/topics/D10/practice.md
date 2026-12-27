# Practice · 9 problems

### Warm-up

**1.** Gradient descent on f = 5x² from x = 1 with step 0.05? Step 0.25?

<details class="answer">
<summary>Solution</summary>

× (1 − 0.5) = 0.5 per step: converges; × (1 − 2.5) = **−1.5**: explodes. Limit: 0.2.

</details>

**2.** Newton on the same function?

<details class="answer">
<summary>Solution</summary>

**One** step.

</details>

**3.** Which estimate minimises Σ|xᵢ − m|? Σ(xᵢ − m)²?

<details class="answer">
<summary>Solution</summary>

**Median**; mean.

</details>

### Core

**4.** f = x² + 100y². Largest stable step? Shrinkage of x per step then?

<details class="answer">
<summary>Solution</summary>

2/200 = 0.01; x is multiplied by 0.98: after 100 steps still 13%. The condition number 100 sets the pace.

</details>

**5.** The gradient check: analytical 2.4000, difference (h = 10⁻⁵) 2.4001; other component 1.00 and −1.00. Conclusion?

<details class="answer">
<summary>Solution</summary>

First fine; the second has a **wrong sign** in the code.

</details>

**6.** Your likelihood optimiser returns σ = −0.2. Remedy?

<details class="answer">
<summary>Solution</summary>

Optimise over **ln σ**. A restriction disappears by the choice of variables.

</details>

**7.** The loss is flat along a line in the parameter space. What does the optimiser return, and what does it mean?

<details class="answer">
<summary>Solution</summary>

Some point on it, depending on the start. The data do not **identify** the parameters (M06).

</details>

### Hard

**8.** Log barrier for min x subject to x ≥ 1: minimise x − μ·ln(x − 1). Solution? For μ → 0?

<details class="answer">
<summary>Solution</summary>

x = 1 + μ → **1**. The gap is μ per restriction.

</details>

### Interview

**9.** *"The optimiser says 'converged'. How do you check?"*

<details class="answer">
<summary>Solution</summary>

Gradient near zero? Other starting points? Known test case? Does the value become worse in random directions? Do parameters lie on a limit?

</details>
