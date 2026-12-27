# Practice · 21 problems

### Warm-up

**1.** A wait averages 4 minutes and is never negative. What is the largest possible P(wait ≥ 20)?

<details class="answer">
<summary>Solution</summary>

Markov: 4/20 = **20%**.

</details>

**2.** Mean 50, standard deviation 5, nothing else known. At most how likely is a value outside 35 to 65?

<details class="answer">
<summary>Solution</summary>

Chebyshev, 3 standard deviations: **1/9**. (With a normal distribution it would be 0.27%.)

</details>

**3.** You average 400 independent numbers with a standard deviation of 12. Standard error?

<details class="answer">
<summary>Solution</summary>

12/20 = **0.6**.

</details>

**4.** For which error bar do you need four times as many data?

<details class="answer">
<summary>Solution</summary>

**Half** as large.

</details>

### Core

**5.** A fair coin 10,000 times. In which range does the number of heads lie with about 95%? And the *share* of heads?

<details class="answer">
<summary>Solution</summary>

5,000 ± 1.96 × 50 = **4,902 to 5,098**; share 0.490 to 0.510. The share settles, while the absolute gap to half grows like √n.

</details>

**6.** A trade earns 2 on average with a standard deviation of 60. Chance of a loss over 100 trades? 1,000? 4,000?

<details class="answer">
<summary>Solution</summary>

z = 2√n/60 = 0.333, 1.054, 2.108: **37%, 15%, 1.8%**.

</details>

**7.** 60% of voters are for A. A poll asks 500. Chance that A gets less than half of the sample?

<details class="answer">
<summary>Solution</summary>

Standard error √(0.24/500) = 0.0219: z = −4.56: **0.0003%**. Polls fail through *whom* they reach, not through this.

</details>

**8.** An insurance sells 10,000 policies: claim 5,000 with probability 1%. Which premium per policy covers all claims with 99%?

<details class="answer">
<summary>Solution</summary>

Mean 50, standard deviation per policy 5,000 × √(0.0099) = 497.5; average 4.975. 50 + 2.33 × 4.975 = **61.6**.

</details>

**9.** The same, but in 1% of years a flood raises *all* claim probabilities to 20%. What does the law of large numbers help now?

<details class="answer">
<summary>Solution</summary>

Nothing: in a flood year the average claim is 1,000 for everybody. The policies are only independent *given* the year. The fund needs capital for 1,000 per policy, or reinsurance.

</details>

**10.** Lower bound for the number of trades that show an edge of 1 with a standard deviation of 40 with "2 standard errors"?

<details class="answer">
<summary>Solution</summary>

2 × 40/√n = 1: n = **6,400**.

</details>

**11.** Use Hoeffding: values between 0 and 1, n = 1,000. Bound for P(|average − μ| > 0.05)?

<details class="answer">
<summary>Solution</summary>

2e^{−2 × 1,000 × 0.0025} = 2e^{−5} = **1.3%**. The normal approximation gives at most 0.16%; Hoeffding holds without an approximation.

</details>

**12.** The daily returns have a volatility of 1% and an autocorrelation of 0.2 at lag 1 only. Standard error of the average over 250 days?

<details class="answer">
<summary>Solution</summary>

1%/√250 × √1.4 = **0.0748%** instead of 0.0632%.

</details>

### Hard

**13.** Values have density 1/x² for x ≥ 1. Is there an average? What does the running average do?

<details class="answer">
<summary>Solution</summary>

∫x · x^{−2} dx = ∞: **no**. The running average keeps rising, in jumps, roughly like ln n. More data help nothing.

</details>

**14.** 1,000 days: calm with 1% daily volatility, except for 10 days with 8%. How much of the variance of the sum comes from the 10 days?

<details class="answer">
<summary>Solution</summary>

10 × 64 = 640 against 990 × 1 = 990: **39%**. So the sum is far less normal than "1,000 days" suggests.

</details>

**15.** X_n = n with probability 1/n, otherwise 0. Does X_n converge to 0 in probability? Does the average?

<details class="answer">
<summary>Solution</summary>

In probability **yes** (P(X_n ≠ 0) = 1/n → 0). The average stays **1**. So "it almost always goes to zero" says nothing about the average. (Think of a strategy that sells insurance.)

</details>

**16.** You repeat a bet that turns wealth into 1.5× or 0.6×, half each. Average factor after 100 rounds? Median?

<details class="answer">
<summary>Solution</summary>

Average 1.05¹⁰⁰ = **131**. Median (1.5 × 0.6)^{50} = 0.9⁵⁰ = **0.005**. The average consists of a few paths that nobody experiences.

</details>

**17.** In 100 rounds of this bet, what is the chance of finishing above the start?

<details class="answer">
<summary>Solution</summary>

You need k wins with 1.5^k·0.6^{100−k} > 1: k > 55.7. P(at least 56) = **13.6%**.

</details>

### Interview

**18.** *"I toss a coin 1,000 times and get 532 heads. Fair?"*

<details class="answer">
<summary>Solution</summary>

z = 32/15.8 = **2.02**: a two-sided p of about 4%. Suspicious, but if I had tested 20 coins, one such would be normal.

</details>

**19.** *"Which is more likely: at least 1 six in 6 rolls, at least 2 in 12, or at least 3 in 18?"*

<details class="answer">
<summary>Solution</summary>

66.5%, 61.9%, 59.7%. The **first**. With more rolls the result concentrates around the average, and the chance falls towards ½. (Pepys asked Newton this question.)

</details>

**20.** *"Your Sharpe ratio is 1. How long until you can be 95% sure that it is not zero?"*

<details class="answer">
<summary>Solution</summary>

t = 1 × √years > 1.65 to 2: **3 to 4 years**, if nobody has searched for it and nothing changes.

</details>

**21.** *"A casino game has an edge of 1% with a standard deviation of 1 per unit staked. A player bets 100 rounds of 1, the casino has a million such rounds a day. Chance that each one loses money?"*

<details class="answer">
<summary>Solution</summary>

Player: mean −1 ± 10: wins with **46%**. Casino: +10,000 ± 1,000: practically **never** loses.

</details>
