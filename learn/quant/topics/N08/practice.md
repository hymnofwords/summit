# Practice · 7 problems

### Warm-up

**1.** 20% for 1 month, 24% for 3 months. Total variances? Permitted?

<details class="answer">
<summary>Solution</summary>

0.00333 and 0.0144: rising, **yes**.

</details>

**2.** The forward volatility between the two?

<details class="answer">
<summary>Solution</summary>

√((0.0144 − 0.00333)/(1/6)) = **25.8%**.

</details>

**3.** S = 100 → 98, slope −0.2 volatility points per point of strike. New implied volatility at the strike of 100 with "sticky strike"? With "sticky delta"?

<details class="answer">
<summary>Solution</summary>

**Unchanged**; with sticky delta the curve shifts along: the strike of 100 is now 2 above the money: 0.4 points lower.

</details>

### Core

**4.** Interpolate between 1 month (20%) and 3 months (24%) for 2 months, in total variance.

<details class="answer">
<summary>Solution</summary>

w = (0.003333 + 0.0144)/2 = 0.008867; /(1/6) = 0.0532: **23.1%**.

</details>

**5.** Calls 95, 100, 105 at 7.10, 4.20, 2.10. Probability density at 100 by the butterfly?

<details class="answer">
<summary>Solution</summary>

(7.10 − 8.40 + 2.10)/25 = **0.032** per point.

</details>

**6.** Skew: with "sticky strike" delta 0.50, vega 0.2 per point; in reality the at-the-money volatility rises by 0.3 points per point of fall. Corrected delta?

<details class="answer">
<summary>Solution</summary>

The volatility of the same strike moves by about −0.3 per +1: 0.50 − 0.06 = **0.44**.

</details>

### Interview

**7.** *"Why do index options have a skew, and currency options rather a smile?"*

<details class="answer">
<summary>Solution</summary>

Indices fall faster than they rise, and pension funds buy puts. A currency pair has two sides, and crashes in both directions are thinkable.

</details>
