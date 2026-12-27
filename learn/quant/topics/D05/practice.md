# Practice · 11 problems

### Warm-up

**1.** A is 3×2, B is 2×4. Shape of AB? Does BA exist?

<details class="answer">
<summary>Solution</summary>

**3×4**; no.

</details>

**2.** Determinant and inverse of [[2, 1], [5, 3]]?

<details class="answer">
<summary>Solution</summary>

1; **[[3, −1], [−5, 2]]**.

</details>

**3.** Solve 2x + y = 5, x − y = 1.

<details class="answer">
<summary>Solution</summary>

x = **2**, y = **1**.

</details>

### Core

**4.** [[1, 2], [2, 4]]·x = (3, 7). Solutions? And for (3, 6)?

<details class="answer">
<summary>Solution</summary>

**None**; infinitely many: the rank is 1.

</details>

**5.** A state (calm, wild) with columns or rows summing to 1: P = [[0.9, 0.1], [0.3, 0.7]], row vector (1, 0). After two steps?

<details class="answer">
<summary>Solution</summary>

(0.9, 0.1) → (0.84, 0.16): **16% wild**.

</details>

**6.** (AB)ᵀ? (AB)⁻¹?

<details class="answer">
<summary>Solution</summary>

BᵀAᵀ; B⁻¹A⁻¹: the order **reverses** (put on socks, then shoes).

</details>

**7.** Why does one solve Ax = b instead of computing A⁻¹b?

<details class="answer">
<summary>Solution</summary>

Fewer operations (about a third) and smaller errors, especially with a badly conditioned A.

</details>

**8.** Positions matrix W (days × assets), returns R (same shape). P&L per day in one formula?

<details class="answer">
<summary>Solution</summary>

Row sums of the **elementwise** product; W·Rᵀ would give a days × days table with the P&L on the diagonal: at 5,000 days 25 million numbers for 5,000 useful ones.

</details>

### Hard

**9.** [[1, 1], [1, 1.0001]]·x = (2, 2.0001) and with (2, 2.0002). Solutions?

<details class="answer">
<summary>Solution</summary>

(1, 1) and **(0, 2)**. A change of 0.0001 turns everything round: ill-conditioned.

</details>

**10.** A = [[1, 1], [0, 1]]. A^{50}?

<details class="answer">
<summary>Solution</summary>

**[[1, 50], [0, 1]]**.

</details>

### Interview

**11.** *"A 1,000 × 1,000 covariance matrix from 500 days. What is wrong with it?"*

<details class="answer">
<summary>Solution</summary>

Rank at most 499: **not invertible**, 501 directions with apparently no risk. Shrinkage or a factor model (I07).

</details>
