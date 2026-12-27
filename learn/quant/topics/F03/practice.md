# Practice · 16 problems

### Warm-up

**1.** What is a p-value of 3% *not*?

<details class="answer">
<summary>Solution</summary>

Not the probability that the null hypothesis is true. It is: if it were true, data this extreme would occur in 3% of cases.

</details>

**2.** 40 worthless signals, each tested at 5%. Expected false alarms? Chance of at least one?

<details class="answer">
<summary>Solution</summary>

2; 1 − 0.95⁴⁰ = **87%**.

</details>

**3.** The same with Bonferroni: which threshold?

<details class="answer">
<summary>Solution</summary>

0.05/40 = **0.00125**.

</details>

**4.** 58 of 100 trades win. z against ½? Two-sided p?

<details class="answer">
<summary>Solution</summary>

1.6; **11%**.

</details>

### Core

**5.** A true Sharpe ratio of 0.6, 5 years of data, one-sided test at 5%. Power?

<details class="answer">
<summary>Solution</summary>

Expected t = 1.34; P(Z > 1.645 − 1.34) = **38%**.

</details>

**6.** Years for a power of 80%?

<details class="answer">
<summary>Solution</summary>

((1.645 + 0.842)/0.6)² = **17.2**.

</details>

**7.** A/B: 1,000 orders each; 520 and 565 filled. Significant?

<details class="answer">
<summary>Solution</summary>

Pooled 0.5425, error √(0.5425 × 0.4575 × 2/1000) = 0.02228: z = **2.02**, p = 4.3%.

</details>

**8.** A die is rolled 120 times: 15, 25, 18, 22, 28, 12. Chi-square? 5% limit with 5 degrees of freedom: 11.07.

<details class="answer">
<summary>Solution</summary>

(25 + 25 + 4 + 4 + 64 + 64)/20 = **9.3**: not significant.

</details>

**9.** p-values 0.001, 0.008, 0.021, 0.035, 0.30 with m = 5. Benjamini–Hochberg at 5%? Bonferroni?

<details class="answer">
<summary>Solution</summary>

Limits 0.01, 0.02, 0.03, 0.04, 0.05: the first **four** pass. Bonferroni (0.01): **two**.

</details>

**10.** Two worthless variants have correlation 0.9. Is the chance of at least one false alarm at 5% each 9.75%?

<details class="answer">
<summary>Solution</summary>

Lower: between 5% and 9.75%, here about **6.8%**. Related attempts count for less than their number.

</details>

**11.** Test of variances: s² = 2.25 from 30 days, claimed σ = 1.2. Significant (limit of χ²₂₉ at 95%: 42.6)?

<details class="answer">
<summary>Solution</summary>

29 × 2.25/1.44 = **45.3**: yes.

</details>

### Hard

**12.** You peek after each of 5 equal parts of the data and stop at the first t > 1.96. Roughly how large is the false alarm rate?

<details class="answer">
<summary>Solution</summary>

About **14%** (two-sided) instead of 5%. For 5 looks you need a limit of about 2.41 at each.

</details>

**13.** Of 200 ideas 10 really work (power 60%), test at 5%. How many pass, and what share of these is false?

<details class="answer">
<summary>Solution</summary>

6 + 9.5 = 15.5; **61%** false.

</details>

**14.** Which threshold brings the false share down to 10%, if power stays at 60%?

<details class="answer">
<summary>Solution</summary>

190α/(190α + 6) = 0.1 → α = 0.667/190 = **0.35%**, i.e. t > about 2.7 (one-sided). (In reality power falls as well.)

</details>

### Interview

**15.** *"p = 0.049. Do we trade?"*

<details class="answer">
<summary>Solution</summary>

Three counter-questions: how many attempts? How large is the effect *after costs*? What does the interval say? p = 0.049 and p = 0.051 say the same.

</details>

**16.** *"Why can a very small p be a bad sign?"*

<details class="answer">
<summary>Solution</summary>

With millions of rows, everything is "significant". Or the rows are not independent and the error is far too small. Or data are leaking. Look at the *size* of the effect.

</details>
