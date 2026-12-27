# Practice · 7 problems

### Warm-up

**1.** Node with 6 plus, 4 minus. Gini? Split into (5, 1) and (1, 3): gain?

<details class="answer">
<summary>Solution</summary>

0.48; 0.6 × 0.278 + 0.4 × 0.375 = 0.317: **0.163**.

</details>

**2.** 100 trees with variance 1 each, correlation 0.3. Variance of the average?

<details class="answer">
<summary>Solution</summary>

0.3 + 0.007 = **0.307**.

</details>

### Core

**3.** 1,000 trees instead of 100: new variance? What helps more?

<details class="answer">
<summary>Solution</summary>

0.3007: nothing. Lower the **correlation** (random features per split).

</details>

**4.** Boosting: learning rate 0.1 and 0.01. How do you choose the number of trees?

<details class="answer">
<summary>Solution</summary>

Early stopping on *later* data; at 0.01 about ten times as many.

</details>

**5.** AdaBoost: error of a weak learner 30%. Weight α = ½ ln((1 − e)/e)?

<details class="answer">
<summary>Solution</summary>

**0.42**.

</details>

**6.** The forest says 0.9, but only 70% come true. What do you do before sizing?

<details class="answer">
<summary>Solution</summary>

**Calibrate** on separate, later data.

</details>

### Interview

**7.** *"Trees or linear model for daily return forecasts?"*

<details class="answer">
<summary>Solution</summary>

Start linear: with an R² of 0.3% variance dominates. Trees if interactions are *known* to matter, shallow and strongly restrained.

</details>
