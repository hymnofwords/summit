---
id: QT-D06.FRAME
title: "Projection and decomposition"
---

On three days the market moved 1, 2 and 3 points. A share moved 2, 3 and 5. You want one number: how much does the share move per point of market?

No number works. The first day says 2, the second 1.5, the third 1.67. With more conditions than unknowns there is usually **no exact answer**, so we ask a different question: which answer is **closest**?

The closest answer has a simple geometric shape, a perpendicular dropped onto a line. That picture explains regression, hedging with too few instruments, and why some models produce wild coefficients while their predictions look fine.

![The target vector, its shadow on the line of possible answers, and the leftover at a right angle.](figures/shadow.svg)

### The five steps

1. **Orthogonal projections.** The closest point and the right angle.
2. **Least squares and residuals.** Fitting a line with an intercept.
3. **QR factorisation.** The stable way to compute it.
4. **Eigenvectors, PSD and SVD.** The natural directions of a matrix.
5. **Pseudoinverse and conditioning.** When the data cannot decide.

> [!pause] Guess first
> Which single multiplier would you pick for the data above?

<details class="answer">
<summary>Answer</summary>

Least squares gives **23/14 ≈ 1.64**. Lesson 1 shows why.

</details>
