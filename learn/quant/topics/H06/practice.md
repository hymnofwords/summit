# Practice · 7 problems

### Warm-up

**1.** Labels last 10 days, test from day 200 to 300. Which training rows go (without embargo)?

<details class="answer">
<summary>Solution</summary>

Days **191–199** before; after it those whose features use the days until 300.

</details>

**2.** 6 groups, 2 of them test. Number of combinations? Number of paths?

<details class="answer">
<summary>Solution</summary>

C(6,2) = **15**; 15 × 2/6 = **5**.

</details>

### Core

**3.** Combinatorial paths train on later years and test on earlier ones. Allowed for which question?

<details class="answer">
<summary>Solution</summary>

For the *robustness* of the method (spread over paths), not as a simulation of live trading.

</details>

**4.** Ratio 1.0 per year, target "above 0 with 95%", normal daily returns. Minimum track record?

<details class="answer">
<summary>Solution</summary>

(1.645/1.0)² = **2.7 years**; more with negative skewness.

</details>

**5.** Deflated: measured 1.2 over 6 years, expected maximum of the search 0.9. Probability that it is real?

<details class="answer">
<summary>Solution</summary>

z = 0.3/0.41 = 0.73: **77%**.

</details>

**6.** Hit rate 54%, gain = loss, 200 bets a year. Ratio? Chance that the true rate is below 50% if one year was measured?

<details class="answer">
<summary>Solution</summary>

0.08/0.997 × √200 = **1.13**; 13%.

</details>

### Interview

**7.** *"Your cross-validated ratio is 2, live 0.3. First suspicion?"*

<details class="answer">
<summary>Solution</summary>

Leak through overlapping labels or shared days. Second: the choice among many. Third: costs.

</details>
