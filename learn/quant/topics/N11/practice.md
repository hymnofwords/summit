# Practice · 7 problems

### Warm-up

**1.** Variance swap with strike 20², 1,000 per variance point, realised 26. Payoff? And a volatility swap with the same vega (vega = 2 × 20 × 1,000 = 40,000)?

<details class="answer">
<summary>Solution</summary>

(676 − 400) × 1,000 = **276,000** against 240,000.

</details>

**2.** Short, realised 14?

<details class="answer">
<summary>Solution</summary>

(400 − 196) × 1,000 = **+204,000**.

</details>

### Core

**3.** Why does the strike of a variance swap lie above the at-the-money volatility?

<details class="answer">
<summary>Solution</summary>

It averages over all strikes, incl. the dear puts; and E[σ²] > (E[σ])².

</details>

**4.** Return per month +2% with 95%, −30% with 5%. Average, Sharpe ratio measured over the good months? True one per month?

<details class="answer">
<summary>Solution</summary>

**+0.4%**; "infinite" (no fluctuation); 0.4/6.97 = 0.057 a month, 0.2 a year.

</details>

**5.** A tail hedge costs 0.5% a year and pays 10% in a crash that occurs every 15 years. Expected cost? When is it still sensible?

<details class="answer">
<summary>Solution</summary>

Gains 10%/15 = 0.67% a year on average, costs 0.5%: here it even **earns 0.17%**. Usually it costs something. It is still sensible if the protection lets you hold *more* of your main strategy.

</details>

**6.** The daily loss limit caps a variance swap at "2.5 × strike". Who gives what to whom?

<details class="answer">
<summary>Solution</summary>

The buyer gives up the worst cases; the swap therefore becomes **cheaper**.

</details>

### Interview

**7.** *"Two strategies both have a Sharpe ratio of 1. One sells options, one follows trends. Which one do you want?"*

<details class="answer">
<summary>Solution</summary>

Trend: positive skewness, losses in small pieces, and rather gains in crises. With the seller I first ask for the worst day, then for margin.

</details>
