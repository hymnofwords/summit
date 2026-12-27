# Practice · 14 problems

### Warm-up

**1.** Log-odds of 1.2. Probability? And for −1.2?

<details class="answer">
<summary>Solution</summary>

1/(1 + e^{−1.2}) = **76.9%**; 23.1%.

</details>

**2.** A coefficient of 0.4 in a logistic model. What does one unit more do to the odds?

<details class="answer">
<summary>Solution</summary>

× e^{0.4} = **1.49**.

</details>

**3.** 1,000 cases, 50 positive. A model that always says "negative" has which accuracy and which recall?

<details class="answer">
<summary>Solution</summary>

**95%** and **0**.

</details>

### Core

**4.** True positives 40, false positives 60, false negatives 20, true negatives 880. Precision, recall, false alarm rate?

<details class="answer">
<summary>Solution</summary>

**40%**, **66.7%**, 60/940 = **6.4%**.

</details>

**5.** A false alarm costs 1, a missed case 9. From which probability on do you act?

<details class="answer">
<summary>Solution</summary>

p × 9 > (1 − p) × 1 → p > **10%**.

</details>

**6.** Forecasts 0.9, 0.6, 0.2; results 1, 0, 0. Brier score? Log loss?

<details class="answer">
<summary>Solution</summary>

(0.01 + 0.36 + 0.04)/3 = **0.137**; −(ln 0.9 + ln 0.4 + ln 0.8)/3 = **0.415**.

</details>

**7.** You trained on data balanced to 50:50, the real share is 5%. The model says 0.7. Corrected?

<details class="spoiler">
<summary>Hint</summary>

Odds × (0.05/0.95).

</details>

<details class="answer">
<summary>Solution</summary>

2.333 × 0.0526 = 0.1228: **10.9%**.

</details>

**8.** AUC of 0.5, of 0.8, of 0.2. Meaning?

<details class="answer">
<summary>Solution</summary>

Chance; a positive case ranks above a negative one with 80%; **better than chance if one turns the sign around** (or a bug).

</details>

**9.** Bins: forecast 0.7 on average, 41 of 80 occurred. Is the calibration bad?

<details class="answer">
<summary>Solution</summary>

Actual 51%, standard error √(0.7 × 0.3/80) = 5.1%: **3.7 errors** away: yes, too confident.

</details>

### Hard

**10.** Two classes N(0, 1) and N(2, 1), prior 80% and 20%. Where is the best boundary?

<details class="spoiler">
<summary>Hint</summary>

ln(0.2/0.8) + 2x − 2 = 0.

</details>

<details class="answer">
<summary>Solution</summary>

x = 1 + ln(4)/2 = **1.69**, moved towards the rarer class.

</details>

**11.** In a logistic regression one variable separates the classes perfectly. What happens to the coefficient?

<details class="answer">
<summary>Solution</summary>

It grows **without limit**; the software warns or gives a huge standard error. A penalty (R03) or more data. And first ask whether the variable contains the answer.

</details>

**12.** 20 inputs, k = 5 neighbours, 1,000 points uniform in the cube. How long must the edge of a cube be to hold 0.5% of the points?

<details class="answer">
<summary>Solution</summary>

0.005^{1/20} = **0.77** of the whole width: "neighbours" in 20 dimensions are not near.

</details>

### Interview

**13.** *"Your model has 99% accuracy. Congratulations?"*

<details class="answer">
<summary>Solution</summary>

Question back: what is the base rate? With 1% positives, "never" has 99% as well. Then precision, recall, and at which costs.

</details>

**14.** *"Better AUC, worse Brier score than the old model. Which one do you take?"*

<details class="answer">
<summary>Solution</summary>

It **ranks** better but the numbers are wrong. If you only need the order: the new one. If the probability enters position size: calibrate it first (R04.05).

</details>
