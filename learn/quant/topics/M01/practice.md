# Practice · 8 problems

### Warm-up

**1.** σ = 30% a year. Typical move in a day, in a month, in 4 years?

<details class="answer">
<summary>Solution</summary>

1.89%; 8.7%; **60%**.

</details>

**2.** W(4) − W(1): distribution? cov(W(2), W(5))?

<details class="answer">
<summary>Solution</summary>

N(0, 3); **2**, the smaller of the two times.

</details>

**3.** "I sell at today's highest price." Adapted?

<details class="answer">
<summary>Solution</summary>

**No**. "I sell as soon as the price is 2% below today's highest so far" is.

</details>

### Core

**4.** A fair coin game with doubling after each loss, wealth 1,023, stake 1. Expected gain? Chance of ruin per series?

<details class="answer">
<summary>Solution</summary>

You win 1 with 1023/1024 and lose 1,023 with 1/1024: average **0**. The rule only turns many small risks into one big one.

</details>

**5.** Show that W(t)² − t is a martingale.

<details class="answer">
<summary>Solution</summary>

W(t)² = W(s)² + 2W(s)(W(t) − W(s)) + (W(t) − W(s))². Conditional average given s: W(s)² + 0 + (t − s). Subtract t: **W(s)² − s**.

</details>

**6.** The sum of squared changes for n = 100 steps over t = 1. Mean and standard deviation?

<details class="answer">
<summary>Solution</summary>

1; √(2/100) = **0.14**.

</details>

**7.** Daily standard deviation 1%, weekly 2.6%. What does this say?

<details class="answer">
<summary>Solution</summary>

√5 = 2.24 would be expected: variance ratio (2.6/2.24)² = **1.35**: moves continue rather than reverse.

</details>

### Interview

**8.** *"What is the probability that Brownian motion returns to 0 in the interval (1, 2)?"*

<details class="answer">
<summary>Solution</summary>

By the arcsine law (2/π)·arccos(√(1/2)) = **½**.

</details>
