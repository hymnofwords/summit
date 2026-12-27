# Practice · 8 problems

### Warm-up

**1.** Data 2010–2024. Name a reasonable division.

<details class="answer">
<summary>Solution</summary>

Building 2010–2018, choosing 2019–2021, sealed 2022–2024.

</details>

**2.** Scaling by the mean of the *whole* series before the split. Error?

<details class="answer">
<summary>Solution</summary>

Look-ahead: the future mean is in the training.

</details>

### Core

**3.** Horizon 20 days, training until day 500, test from 501. Which training rows must go?

<details class="answer">
<summary>Solution</summary>

Those with labels reaching beyond 500: from day **481** on (purging).

</details>

**4.** Nested tuning: 5 outer, 4 inner folds, 30 settings. How many fits?

<details class="answer">
<summary>Solution</summary>

5 × (4 × 30 + 1) = **605**.

</details>

**5.** Walk-forward with training of 3 years and tests of 6 months over 12 years. Number of test periods? Total length?

<details class="answer">
<summary>Solution</summary>

(12 − 3)/0.5 = **18**; 9 years.

</details>

**6.** Expanding or rolling window when a regulation in 2018 changed everything?

<details class="answer">
<summary>Solution</summary>

**Rolling** (or start in 2018): old data describe another market.

</details>

**7.** The best setting changes from period to period: 20, 150, 35, 90 days. What does that say?

<details class="answer">
<summary>Solution</summary>

The search follows the noise. Average over settings, or fix one by reason.

</details>

### Interview

**8.** *"You have looked at the holdout and are disappointed. And now?"*

<details class="answer">
<summary>Solution</summary>

Report it. The period is used up for this idea and its relatives. New evidence only from **new** data (or other markets).

</details>
