# Practice · 9 problems

### Warm-up

**1.** Delta 0.3, 20 contracts, multiplier 100. Hedge?

<details class="answer">
<summary>Solution</summary>

Sell **600** shares.

</details>

**2.** Gamma 0.05 per share, S from 100 to 103. New delta (was 0.5)?

<details class="answer">
<summary>Solution</summary>

**0.65**.

</details>

**3.** Theta −0.04 per day, vega 0.12 per point. How far must volatility rise to pay for a week?

<details class="answer">
<summary>Solution</summary>

0.28/0.12 = **2.3 points**.

</details>

### Core

**4.** You are long gamma 80 per 1 (position), theta −400 a day. Which daily move pays for it?

<details class="answer">
<summary>Solution</summary>

40·dS² = 400: **±3.16**.

</details>

**5.** At the money, S = 100, σ = 20%, T = 1 month. Gamma, theta per day (r = 0) with the formula? Check: θ = −½Γσ²S².

<details class="answer">
<summary>Solution</summary>

Γ = 0.399/(100 × 0.2 × 0.2887) = 0.0691; θ = −½ × 0.0691 × 0.04 × 10,000/365 = **−0.038**.

</details>

**6.** Total position: +50 calls (delta 0.6, gamma 0.03), −80 puts (delta −0.4, gamma 0.03), multiplier 100. Delta, gamma?

<details class="answer">
<summary>Solution</summary>

3,000 + 3,200 = **+6,200**; 150 − 240 = **−90**.

</details>

**7.** Charm: a 105 call, share 100, delta 0.25, 5 days left. Tomorrow, everything else equal?

<details class="answer">
<summary>Solution</summary>

Delta **falls** towards 0. Over a weekend it moves without a trade: hedges on Monday morning.

</details>

**8.** Your book has a vega of +5,000 in 1 month and −5,000 in 1 year. All volatilities move ∝ 1/√T, the 1-month one by 4 points. P&L?

<details class="answer">
<summary>Solution</summary>

20,000 − 5,000 × 4/3.46 = **+14,200**.

</details>

### Interview

**9.** *"Where is gamma largest: just before expiry at the strike. And what does this mean for you as a seller?"*

<details class="answer">
<summary>Solution</summary>

The delta flips between 0 and 1 with every tick; the hedge buys high and sells low. Reduce the position **before** expiry.

</details>
