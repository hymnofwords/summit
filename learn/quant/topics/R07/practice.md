# Practice · 8 problems

### Warm-up

**1.** A layer with 20 inputs, 10 outputs. Parameters?

<details class="answer">
<summary>Solution</summary>

200 + 10 = **210**.

</details>

**2.** y = (wx)², w = 2, x = 3. dy/dw?

<details class="answer">
<summary>Solution</summary>

2·wx·x = **36**.

</details>

### Core

**3.** A net with 5,000 parameters, 2,500 days with a signal-to-noise like R² = 0.2%. Your expectation?

<details class="answer">
<summary>Solution</summary>

It learns the noise. First beat the linear model with 5 features.

</details>

**4.** Attention over the last 60 days without a mask. Error?

<details class="answer">
<summary>Solution</summary>

Day 10 sees day 60: **look-ahead** within the window.

</details>

**5.** A language model, trained until 2024, reads news from 2020 and forecasts returns of 2020. Problem?

<details class="answer">
<summary>Solution</summary>

It **knows** how it went on. Test only after the end of its training.

</details>

**6.** 30 architectures × 10 seeds, best result published. Honest comparison?

<details class="answer">
<summary>Solution</summary>

The same number of trials and the same compute for the baseline; report the average over the seeds.

</details>

**7.** Gradient of a product of 50 factors 0.8?

<details class="answer">
<summary>Solution</summary>

0.8⁵⁰ = **1.4 × 10⁻⁵**: it vanishes. Residual connections, gates.

</details>

### Interview

**8.** *"When does a deep net pay in trading?"*

<details class="answer">
<summary>Solution</summary>

Much data and high signal per time (order books, text). Rarely for daily returns of a few hundred shares.

</details>
