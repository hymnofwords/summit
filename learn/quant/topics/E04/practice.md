# Practice · 23 problems

### Warm-up

**1.** X is uniform between 2 and 10. P(X < 5)? Average? Standard deviation?

<details class="answer">
<summary>Solution</summary>

3/8; 6; 8/√12 = **2.31**.

</details>

**2.** Waiting time exponential with an average of 4 minutes. P(more than 10)?

<details class="answer">
<summary>Solution</summary>

e^{−2.5} = **8.2%**.

</details>

**3.** Returns normal with mean 0.05% and standard deviation 1.2% a day. P(a day below −2%)?

<details class="answer">
<summary>Solution</summary>

z = −2.05/1.2 = −1.71: **4.4%**.

</details>

**4.** The 95% quantile of a normal distribution with mean 10 and standard deviation 3?

<details class="answer">
<summary>Solution</summary>

10 + 1.645 × 3 = **14.9**.

</details>

**5.** f(x) = c·x on [0, 4], otherwise 0. Find c, P(X > 2) and the median.

<details class="answer">
<summary>Solution</summary>

c × 8 = 1: c = **1/8**. P(X > 2) = 1 − 4/16 = **¾**. x²/16 = ½: **2.83**.

</details>

### Core

**6.** An exponential wait averages 5 minutes. You have already waited 7. How long on average still?

<details class="answer">
<summary>Solution</summary>

**5** minutes: it has no memory. P(X > 7 + t)/P(X > 7) = e^{−t/5}.

</details>

**7.** Two buses arrive independently, with exponential waits averaging 10 and 15 minutes. Average time until the first of them? Chance that it is the first line?

<details class="answer">
<summary>Solution</summary>

Rates add: 1/10 + 1/15 = 1/6: **6 minutes**. (1/10)/(1/6) = **60%**.

</details>

**8.** log of the price ratio over a year ~ N(0.04, 0.2²). Median and mean of the price ratio? P(loss)?

<details class="answer">
<summary>Solution</summary>

e^{0.04} = **1.041**; e^{0.04 + 0.02} = **1.062**; P(Z < −0.2) = **42%**.

</details>

**9.** X uniform on (0, 1). Which distribution has Y = −2 ln X?

<details class="spoiler">
<summary>Hint</summary>

P(Y > y) = P(X < e^{−y/2}).

</details>

<details class="answer">
<summary>Solution</summary>

P(Y > y) = e^{−y/2}: **exponential with mean 2**. This is how a computer generates exponential numbers.

</details>

**10.** X uniform on (0, 1), Y = X². Density of Y? Average?

<details class="answer">
<summary>Solution</summary>

P(Y ≤ y) = √y, density 1/(2√y). Average ∫x² dx = **⅓**.

</details>

**11.** Moves of a share have the density of a Student t with 3 degrees of freedom. Is there a variance? A fourth moment?

<details class="answer">
<summary>Solution</summary>

The tail falls like |x|^{−4}. The variance ∫x²·x^{−4} converges: **yes** (= 3). The fourth moment ∫x⁴·x^{−4} does **not**. So the sample kurtosis of such data never settles.

</details>

**12.** How much more likely is a move of 5 standard deviations for a t with 4 degrees of freedom (scaled to the same variance) than for a normal? P(|t₄| > 7.07) = 0.0021.

<details class="answer">
<summary>Solution</summary>

Normal: 5.7 × 10⁻⁷. Ratio about **3,700**.

</details>

**13.** Beta(3, 5): mean and standard deviation?

<details class="answer">
<summary>Solution</summary>

3/8 = **0.375**; √(15/(64 × 9)) = **0.161**.

</details>

**14.** The time until the fourth trade is the sum of four exponential waits with mean 2. Distribution, mean, standard deviation?

<details class="answer">
<summary>Solution</summary>

Gamma (shape 4, scale 2): mean **8**, standard deviation √4 × 2 = **4**.

</details>

### Hard

**15.** The largest of n uniform numbers on (0, 1): distribution, mean? Which n for a mean of 0.99?

<details class="answer">
<summary>Solution</summary>

P(M ≤ x) = x^n, density n·x^{n−1}, mean **n/(n + 1)**: n = **99**.

</details>

**16.** X, Y uniform and independent on (0, 1). Density of X + Y? P(X + Y > 1.5)?

<details class="answer">
<summary>Solution</summary>

A triangle: s for s < 1, 2 − s for s > 1. P = ½ × 0.5² = **0.125**.

</details>

**17.** A loss is exponential with mean 10. What is its expected shortfall at 95% (average of the worst 5%)?

<details class="answer">
<summary>Solution</summary>

VaR: 10 × ln 20 = 29.96. Because it has no memory, the average excess is again 10: **39.96**.

</details>

**18.** X ~ N(0, 1). E[max(X, 0)]? E|X|?

<details class="answer">
<summary>Solution</summary>

∫₀^∞ x φ(x) dx = φ(0) = 1/√(2π) = **0.399**; E|X| = **0.798**. Hence the rule: an at-the-money option costs 0.4 × S × σ√T.

</details>

**19.** A lognormal price: median 100, σ = 30%. P(price > 150)? E[price | price > 150]?

<details class="spoiler">
<summary>Hint</summary>

For lognormal X: E[X; X > K] = E[X]·N(d + σ), with d = ln(100/K)/σ.

</details>

<details class="answer">
<summary>Solution</summary>

d = ln(100/150)/0.3 = −1.352; N(d) = 0.088. E[X] = 100e^{0.045} = 104.6; N(−1.052) = 0.1465. So 104.6 × 0.1465/0.088 = **174**.

</details>

### Interview

**20.** *"You arrive at a bus stop at random. The buses come on average every 10 minutes. How long do you wait on average?"*

<details class="spoiler">
<summary>Hint</summary>

It depends on how regular the gaps are.

</details>

<details class="answer">
<summary>Solution</summary>

Regular every 10: **5**. Exponential gaps: **10**. In general E[gap²]/(2·E[gap]): you are more likely to arrive in a *long* gap.

</details>

**21.** *"Give me X and Y uniform. What is the average of |X − Y|? Of the smaller?"*

<details class="answer">
<summary>Solution</summary>

Three points at equal distances on average: **⅓** and ⅓.

</details>

**22.** *"Two people agree to meet between 12 and 1. Each waits 15 minutes. What is the chance that they meet?"*

<details class="answer">
<summary>Solution</summary>

In the unit square |x − y| < ¼. The two triangles outside have area (¾)² in total: 1 − 9/16 = **7/16**.

</details>

**23.** *"How would you draw a random point uniformly in a circle?"*

<details class="answer">
<summary>Solution</summary>

Angle uniform, radius **√U** and not U, since the area grows with r². Or: draw points in the square and discard those outside (keeps π/4 = 79%).

</details>
