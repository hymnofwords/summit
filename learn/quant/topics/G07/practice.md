# Practice · 7 problems

### Warm-up

**1.** 20,000 shares at 25, half-spread 2 bp, impact 5 bp, fee 0.5 bp. Cost?

<details class="answer">
<summary>Solution</summary>

500,000 × 7.5 bp = **375**.

</details>

**2.** Rebate 0.2 cents per share for 10,000 passive fills, markout −0.5 cents. Result without the spread?

<details class="answer">
<summary>Solution</summary>

20 − 50 = **−30**.

</details>

### Core

**3.** Decision 40.00, arrival 40.06, average fill 40.10 for 800 of 1,000, end price 40.50. Implementation shortfall of a purchase?

<details class="answer">
<summary>Solution</summary>

800 × 0.10 + 200 × 0.50 = 80 + 100 = **180** on 40,000 = 45 bp. The unfilled part costs most.

</details>

**4.** Impact 10 bp at 1% of the volume. At 4% by the root rule? Total cost in money?

<details class="answer">
<summary>Solution</summary>

20 bp, on four times the amount: **8 times**.

</details>

**5.** Edge 12 bp per trade, fixed 3 bp, impact 10·√(Q in %) bp. Largest profitable Q? Best one for the profit?

<details class="spoiler">
<summary>Hint</summary>

Profit ∝ Q(9 − 10√Q).

</details>

<details class="answer">
<summary>Solution</summary>

Zero at Q = 0.81%. Best: 9 = 15√Q → **0.36%** of the volume. At the limit of profitability nothing is earned.

</details>

**6.** 400 fills, costs on average 4.1 bp, standard deviation 30 bp. Error? What does this say about a model of 3 bp?

<details class="answer">
<summary>Solution</summary>

1.5 bp: 0.7 errors: **compatible**.

</details>

### Interview

**7.** *"Your fills are better than the mid price on average. Good?"*

<details class="answer">
<summary>Solution</summary>

Look at the markout and at what was **not** filled. Passive orders look good because the bad story is in the missing ones.

</details>
