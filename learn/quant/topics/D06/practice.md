# Practice · 11 problems

### Warm-up

**1.** Projection of (3, 4) onto the direction (1, 0)? Onto (1, 1)?

<details class="answer">
<summary>Solution</summary>

(3, 0); **(3.5, 3.5)**.

</details>

**2.** Eigenvalues of [[2, 1], [1, 2]]?

<details class="answer">
<summary>Solution</summary>

**3 and 1**, directions (1, 1) and (1, −1).

</details>

**3.** Is [[1, 2], [2, 1]] a possible covariance matrix?

<details class="answer">
<summary>Solution</summary>

Determinant −3: **no**.

</details>

### Core

**4.** Best line through (0, 1), (1, 2), (2, 4)?

<details class="answer">
<summary>Solution</summary>

Slope 1.5, intercept **0.833**.

</details>

**5.** Residuals of this fit? Check with x.

<details class="answer">
<summary>Solution</summary>

0.167, −0.333, 0.167: sum 0, with x: −0.333 + 0.333 = **0** ✓.

</details>

**6.** Correlation matrix with ρ = 0.6 for 2 assets: share of the first principal component? For 10 assets with all ρ = 0.6?

<details class="answer">
<summary>Solution</summary>

1.6/2 = **80%**; (1 + 9 × 0.6)/10 = **64%**.

</details>

**7.** Condition number of a matrix with singular values 100 and 0.01? What does XᵀX make of it?

<details class="answer">
<summary>Solution</summary>

10⁴; **10⁸**: half of the 16 digits are gone.

</details>

**8.** Cholesky factor of [[4, 2], [2, 5]]? What for?

<details class="answer">
<summary>Solution</summary>

[[2, 0], [1, 2]]. It turns independent random numbers into correlated ones.

</details>

### Hard

**9.** Projection matrix P. Show P² = P, and that its eigenvalues are 0 or 1.

<details class="answer">
<summary>Solution</summary>

Projecting twice changes nothing. Pv = λv → λ²v = λv → λ(λ − 1) = 0.

</details>

**10.** Smallest-norm solution of x + 2y = 5?

<details class="answer">
<summary>Solution</summary>

Along the direction (1, 2): **(1, 2)**.

</details>

### Interview

**11.** *"What does PCA of government bond yields show?"*

<details class="answer">
<summary>Solution</summary>

Level (about 80–90%), slope, curvature. Then the follow-up: is the *sign* of a component meaningful? No, it is arbitrary.

</details>
