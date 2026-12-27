# Practice · 6 problems

### Warm-up

**1.** Triple barrier: ±2%, 5 days. Path: +0.5, +1.1, −0.3, +2.2. Label, day?

<details class="answer">
<summary>Solution</summary>

**+1**, day 4.

</details>

**2.** Label "return over 5 days", daily rows. How many labels overlap with a given one?

<details class="answer">
<summary>Solution</summary>

**8** (4 before, 4 after).

</details>

### Core

**3.** Barriers of ±1% in a week with daily volatility of 0.3% and one of 3%. Problem? Cure?

<details class="answer">
<summary>Solution</summary>

In calm weeks always "time", in wild ones chance after an hour. Barriers in units of **volatility**.

</details>

**4.** CUSUM filter with threshold 1%: moves +0.4, +0.3, +0.5, −0.2, −0.9 . Events?

<details class="answer">
<summary>Solution</summary>

Sum 0.4, 0.7, 1.2 → **event**, reset; down: −0.2, −1.1 → **event**.

</details>

**5.** A model for direction (side) has 53% precision; the meta model rejects half of the trades and lifts it to 57%. Win. What has to be checked?

<details class="answer">
<summary>Solution</summary>

Recall/number of trades (√n), costs, and whether the meta model was trained on **later** predictions of the first than those it was fitted to.

</details>

### Interview

**6.** *"What is the first question about a machine-learning strategy?"*

<details class="answer">
<summary>Solution</summary>

What exactly is the label, and *when* is it known? Not: which model.

</details>
