# Practice · 7 problems

### Warm-up

**1.** 1,000 random worlds, 37 are better than the strategy. p?

<details class="answer">
<summary>Solution</summary>

38/1001 = **3.8%**.

</details>

**2.** Why shuffle blocks and not days?

<details class="answer">
<summary>Solution</summary>

Shuffling single days destroys the dependence, volatility clusters and holding periods: the null world would be **too tame**.

</details>

### Core

**3.** The search over 200 rules gives 1.1. In shuffled worlds the best of 200 is on average 0.85, 95% quantile 1.15. Verdict?

<details class="answer">
<summary>Solution</summary>

p slightly above 5%: **not shown**, though a single test would give p < 0.1%.

</details>

**4.** Paired: A − B daily mean 0.006%, bootstrap 5% quantile −0.001%. Statement?

<details class="answer">
<summary>Solution</summary>

At 95% one-sided not better. The interval counts, not the mean.

</details>

**5.** Sharpe ratio 0.5, volatility 10%, 10 years. Is a drawdown of 25% unusual?

<details class="answer">
<summary>Solution</summary>

Median about 21 to 22%, a quarter of the paths exceeds about 26%: **no**.

</details>

**6.** You bootstrap the 1,000 best days of the backtest of an already chosen rule. What does the distribution not contain?

<details class="answer">
<summary>Solution</summary>

The **selection**. The whole search must run in every world.

</details>

### Interview

**7.** *"The bootstrap says: at most 18% loss with 95%. Your limit?"*

<details class="answer">
<summary>Solution</summary>

More than 18%, since it only rearranges the past: no new crises, no estimation error. Add about a half, and stress scenarios.

</details>
