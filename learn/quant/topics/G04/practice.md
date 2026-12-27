# Practice · 7 problems

### Warm-up

**1.** Bid 10.00 × 300, ask 10.02 × 100. Mid? Microprice?

<details class="answer">
<summary>Solution</summary>

10.01; (10.02 × 300 + 10.00 × 100)/400 = **10.015**: nearer to the thin side.

</details>

**2.** A trade at 10.02. Sign by the quote rule? At 10.01, previous 10.00?

<details class="answer">
<summary>Solution</summary>

Buy; tick rule: **buy**.

</details>

### Core

**3.** The spread is 4 cents, the value does not move. Lag-1 covariance of price changes in Roll's model? Spread from a measured −0.0009?

<details class="answer">
<summary>Solution</summary>

−(s/2)² = **−0.0004**; 2√0.0009 = **6 cents**.

</details>

**4.** Bars every 100,000 in money. The price doubles. How does the number of shares per bar change? Why is this an advantage?

<details class="answer">
<summary>Solution</summary>

It **halves**; bars stay comparable over years.

</details>

**5.** Bar "10:00" contains 10:00:00–10:00:59.9 and is stamped with the start. Decision at 10:00:30 with this bar?

<details class="answer">
<summary>Solution</summary>

Look-ahead of up to **30 seconds**. Stamp with the end.

</details>

**6.** Buys 5, 3, sells 4, 2, 6 (tick signs + + − − −). Imbalance? When does an imbalance bar with an expected 10 close?

<details class="answer">
<summary>Solution</summary>

8 − 12 = **−4**: not yet; when |sum| exceeds 10.

</details>

### Interview

**7.** *"One-minute returns have an autocorrelation of −0.15. Trade it?"*

<details class="answer">
<summary>Solution</summary>

First test with **mid prices**. If it disappears, it was bouncing between bid and ask.

</details>
