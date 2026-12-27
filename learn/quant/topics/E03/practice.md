# Practice · 23 problems

### Warm-up

**1.** X is the number of heads in 3 tosses. Give the mass function and the average.

<details class="answer">
<summary>Solution</summary>

P(0), …, P(3) = 1/8, 3/8, 3/8, 1/8. Average **1.5**.

</details>

**2.** A bet pays 5 with probability 0.3, 1 with 0.3 and −4 with 0.4. Expected value?

<details class="answer">
<summary>Solution</summary>

1.5 + 0.3 − 1.6 = **0.2**.

</details>

**3.** 10 independent orders, each filled with probability 0.7. Average number filled and standard deviation?

<details class="answer">
<summary>Solution</summary>

7; √(10 × 0.7 × 0.3) = **1.45**.

</details>

**4.** On average 3 trades arrive a minute (Poisson). Chance of none in a minute? Of exactly 3?

<details class="answer">
<summary>Solution</summary>

e⁻³ = **5.0%**; e⁻³ × 27/6 = **22.4%**.

</details>

**5.** An attempt succeeds with probability 0.25. Average number of attempts until the first success? Chance of more than 5?

<details class="answer">
<summary>Solution</summary>

**4**; 0.75⁵ = **24%**.

</details>

### Core

**6.** You guess at 12 questions with 4 answers each. Chance of at least 6 right?

<details class="answer">
<summary>Solution</summary>

Σ_{k≥6} C(12,k) 0.25^k 0.75^{12−k} = **5.4%**.

</details>

**7.** A strategy wins 52% of its trades. What is the chance of more wins than losses in 101 trades? In 1,001? (Normal approximation.)

<details class="answer">
<summary>Solution</summary>

Mean 0.02·n above half, in units of √n/2: z = 0.02√n/0.9992 ≈ 0.201: **58%**. For 1,001: z = 0.633·: **74%**. An advantage of 2% needs thousands of trades until it shows.

</details>

**8.** A box has 20 parts, 4 of them faulty. You test 5. What is the chance of finding none? Compare with the binomial approximation.

<details class="answer">
<summary>Solution</summary>

C(16,5)/C(20,5) = 4,368/15,504 = **28.2%**; binomial 0.8⁵ = 32.8%. Without replacement the chance is lower, since every good part taken raises the share of bad ones.

</details>

**9.** 5 people put their hats in a room and take one at random. How many get their own on average?

<details class="spoiler">
<summary>Hint</summary>

Linearity does not need independence.

</details>

<details class="answer">
<summary>Solution</summary>

Each has a chance of 1/5: 5 × 1/5 = **1**. For any number of people.

</details>

**10.** A die is rolled 10 times. How many *different* faces appear on average?

<details class="answer">
<summary>Solution</summary>

Each face is missing with (5/6)¹⁰ = 0.1615. So 6 × (1 − 0.1615) = **5.03**.

</details>

**11.** How many rolls do you need on average until every face has appeared?

<details class="spoiler">
<summary>Hint</summary>

After k different faces the chance of a new one is (6 − k)/6.

</details>

<details class="answer">
<summary>Solution</summary>

6/6 + 6/5 + 6/4 + 6/3 + 6/2 + 6/1 = **14.7**. Nearly half of it goes on the last face.

</details>

**12.** A large bank processes 10,000 payments a day; each fails independently with probability 0.0002. Chance of 5 or more failures on a day?

<details class="answer">
<summary>Solution</summary>

Poisson with mean 2: 1 − e⁻²(1 + 2 + 2 + 4/3 + 2/3) = **5.3%**.

</details>

**13.** Attempts succeed with 0.2. How many are needed on average for the third success, and what is the standard deviation?

<details class="answer">
<summary>Solution</summary>

3/0.2 = **15**; √(3 × 0.8)/0.2 = **7.7**.

</details>

**14.** The maximum of two dice: average?

<details class="spoiler">
<summary>Hint</summary>

P(max ≤ k) = (k/6)².

</details>

<details class="answer">
<summary>Solution</summary>

Σ k·(k² − (k−1)²)/36 = 161/36 = **4.47**. The minimum: 7 − 4.47 = 2.53.

</details>

### Hard

**15.** A Poisson stream with mean 4 a minute. Each arrival is a buy with probability ¾. Given that there were 6 *buys* in a minute, how many sells do you expect?

<details class="answer">
<summary>Solution</summary>

Buys and sells are **independent** Poisson streams (means 3 and 1). So the 6 buys tell you nothing: **1**. (If you knew the *total* it would be different.)

</details>

**16.** In 20 random coin tosses, how many runs (stretches of equal results) are there on average?

<details class="spoiler">
<summary>Hint</summary>

Count the places at which something changes.

</details>

<details class="answer">
<summary>Solution</summary>

The first toss begins a run. Each of the other 19 begins a new one with ½: 1 + 9.5 = **10.5**.

</details>

**17.** A coin is tossed until heads appears. You get 2^k if this happens at toss k. Expected value? Why does nobody pay 100 for it?

<details class="answer">
<summary>Solution</summary>

Σ 2^{−k} × 2^k = 1 + 1 + 1 + …: **infinite**. But if the bank can pay out at most 1,000,000 ≈ 2^{20}, the value is about 19 to 21. And a player with logarithmic utility and small wealth values it still lower. The average here lives entirely from events that you will never see.

</details>

**18.** You are paid the number of the roll, and may stop at any time, but a 1 ends the game with nothing: you collect the *sum* of all rolls so far. From which sum on should you stop?

<details class="answer">
<summary>Solution</summary>

With sum s: rolling again gives (5/6) × s + 20/6 (the average of 2 … 6, times 5/6). That is better than s as long as s/6 < 20/6, so s < 20. **Stop from 20.** (At 20 both are equal.)

</details>

**19.** n pairs of socks (2n socks) lie in a drawer. In the dark you take socks one by one. For n = 10: what is the chance that the first 4 contain no pair?

<details class="answer">
<summary>Solution</summary>

1 × 18/19 × 16/18 × 14/17 = **0.693**.

</details>

### Interview

**20.** *"You and I toss coins: you n + 1 times, I n times. What is the chance that you have more heads?"*

<details class="spoiler">
<summary>Hint</summary>

Either you have more heads or more tails than I do, never both.

</details>

<details class="answer">
<summary>Solution</summary>

You have one toss more. So you have either more heads or more tails than I have, exactly one of the two. By symmetry **½**.

</details>

**21.** *"100 light bulbs are off. Person k switches every k-th one. How many are on after 100 people?"*

<details class="answer">
<summary>Solution</summary>

Bulb m is switched once per divisor. The number of divisors is odd only for squares. So **10**.

</details>

**22.** *"An urn has 3 red and 7 black balls. We draw in turn without replacement, you first. Whoever draws red first wins. Your chance?"*

<details class="answer">
<summary>Solution</summary>

You win at draw 1, 3, 5, 7: 3/10 + (7·6/(10·9))·(3/8) + (7·6·5·4/(10·9·8·7))·(3/6) + (7·6·5·4·3·2/(10·9·8·7·6·5))·(3/4) = 0.3 + 0.175 + 0.0833 + 0.025 = **0.583**.

</details>

**23.** *"You roll a die; you may reroll once. What is the fair price? And how much is a third roll worth?"*

<details class="answer">
<summary>Solution</summary>

Second roll worth 3.5: keep 4, 5, 6. ½ × 5 + ½ × 3.5 = **4.25**. With three: keep 5, 6: ⅓ × 5.5 + ⅔ × 4.25 = 4.67. The third is worth **0.42**.

</details>
