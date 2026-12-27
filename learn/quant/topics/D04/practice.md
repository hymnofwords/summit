# Practice · 10 problems

### Warm-up

**1.** a = (3, 4), b = (4, −3). Lengths? Angle?

<details class="answer">
<summary>Solution</summary>

5 and 5; product 0: **90°**.

</details>

**2.** Positions (100, −50, 20) and price changes (0.5, 1, −2). P&L?

<details class="answer">
<summary>Solution</summary>

50 − 50 − 40 = **−40**.

</details>

**3.** Cosine between (1, 2, 2) and (2, 2, 1)?

<details class="answer">
<summary>Solution</summary>

8/9 = **0.89**.

</details>

### Core

**4.** Are (1, 2, 3), (2, 1, 0), (4, 5, 6) independent?

<details class="spoiler">
<summary>Hint</summary>

Try 2·first + second.

</details>

<details class="answer">
<summary>Solution</summary>

2(1,2,3) + (2,1,0) = (4, 5, 6): **no**.

</details>

**5.** Two strategies as vectors of centred daily returns. What are length and cosine?

<details class="answer">
<summary>Solution</summary>

Length = volatility × √n, cosine = **correlation**.

</details>

**6.** Distances with features "price 100 to 500" and "return −0.02 to 0.02". What dominates?

<details class="answer">
<summary>Solution</summary>

The price, completely. **Standardise** first.

</details>

**7.** Is f(x) = 3x + 2 linear? Which consequence has this for P&L with a fixed fee?

<details class="answer">
<summary>Solution</summary>

**Affine**, not linear: f(2x) ≠ 2f(x). Doubling the position does not double the P&L after a fixed fee.

</details>

**8.** Two-means clustering of 1, 2, 10, 12, 13 from the centres 1 and 2. Steps?

<details class="answer">
<summary>Solution</summary>

{1}, {2, 10, 12, 13} → centres 1, 9.25 → {1, 2}, {10, 12, 13} → 1.5, 11.67: **finished**.

</details>

### Hard

**9.** Two random vectors in 1,000 dimensions. Typical cosine?

<details class="answer">
<summary>Solution</summary>

0 ± 1/√1000 = **±0.03**: almost everything is nearly perpendicular. Hence a correlation of 0.1 over 1,000 days is already "large".

</details>

### Interview

**10.** *"Three assets with only two sources of risk. What must exist?"*

<details class="answer">
<summary>Solution</summary>

A combination without risk: three vectors in a plane are dependent. It must earn the riskless rate, otherwise there is an arbitrage.

</details>
