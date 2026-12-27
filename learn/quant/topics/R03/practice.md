# Practice · 7 problems

### Warm-up

**1.** Ridge for one standardised variable: least squares 0.8, n = 100, λ = 25. Estimate?

<details class="answer">
<summary>Solution</summary>

0.8 × 100/125 = **0.64**.

</details>

**2.** Lasso with threshold 0.3: 0.8, −0.2, 0.35?

<details class="answer">
<summary>Solution</summary>

**0.5; 0; 0.05**.

</details>

### Core

**3.** True β = 0.1, standard error 0.2. MSE of the least squares and of the ridge with factor k? Best k?

<details class="answer">
<summary>Solution</summary>

0.04; k²·0.04 + (1 − k)²·0.01 → k = 0.01/0.05 = **0.2**: MSE 0.008.

</details>

**4.** 200 noise features, choose the 10 best by correlation on all data, then cross-validate. What comes out?

<details class="answer">
<summary>Solution</summary>

An apparently good model of nothing: the **selection** must happen inside each fold.

</details>

**5.** Two features with correlation 0.99, both useful. Lasso? Ridge?

<details class="answer">
<summary>Solution</summary>

Lasso picks one, almost at random; ridge divides **evenly**.

</details>

**6.** Degree 1, 3, 12 on 40 points: training error 1.0, 0.7, 0.2; test 1.1, 0.9, 6. Choose?

<details class="answer">
<summary>Solution</summary>

**3**.

</details>

### Interview

**7.** *"More data or a better model?"*

<details class="answer">
<summary>Solution</summary>

Look at training and test error: far apart → more data/penalty; both bad → another model/features.

</details>
