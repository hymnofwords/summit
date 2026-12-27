# Practice · 22 problems

### Warm-up

**1.** A return is +4% or −2%, half each. Variance and standard deviation?

<details class="answer">
<summary>Solution</summary>

Mean 1%, deviations ±3%: 9 (in %²), **3%**.

</details>

**2.** Var(X) = 4. Var(3X + 7)?

<details class="answer">
<summary>Solution</summary>

9 × 4 = **36**.

</details>

**3.** Standard deviations 10% and 20%, correlation 0.3. Covariance? Standard deviation of the sum?

<details class="answer">
<summary>Solution</summary>

0.006; √(0.01 + 0.04 + 0.012) = **24.9%**.

</details>

**4.** The same two, half of the money in each. Standard deviation?

<details class="answer">
<summary>Solution</summary>

24.9%/2 = **12.4%**.

</details>

**5.** X and Y are uncorrelated. Are they independent?

<details class="answer">
<summary>Solution</summary>

**Not necessarily.** X = −1, 0, 1 with equal chances, Y = X²: covariance 0, although Y follows from X.

</details>

### Core

**6.** 16 independent bets with a standard deviation of 5 each. Of the sum? Of the average?

<details class="answer">
<summary>Solution</summary>

4 × 5 = **20**; 20/16 = **1.25**.

</details>

**7.** Daily volatility 1.1%. Yearly, if the days are independent (252)? And if neighbouring days have correlation 0.1?

<details class="answer">
<summary>Solution</summary>

1.1 × √252 = **17.5%**. With the correlation the variance grows by about 1 + 2 × 0.1: × √1.2 = **19.1%**.

</details>

**8.** 100 shares, each with 30% volatility, all correlations 0.25. Volatility of the equal mix? With infinitely many?

<details class="answer">
<summary>Solution</summary>

Variance 0.09 × (0.25 + 0.75/100) = 0.02318: **15.2%**. In the limit 30% × √0.25 = **15%**. From 100 on nothing more is gained.

</details>

**9.** Is there a set of three quantities with all pairwise correlations −0.6?

<details class="spoiler">
<summary>Hint</summary>

Variance of the sum of three standardised ones?

</details>

<details class="answer">
<summary>Solution</summary>

3 + 6 × (−0.6) = −0.6 < 0: **impossible**. The lowest value for three is −½.

</details>

**10.** A joint table: P(X=0,Y=0) = 0.4, P(0,1) = 0.1, P(1,0) = 0.2, P(1,1) = 0.3. E[X], E[Y], correlation?

<details class="answer">
<summary>Solution</summary>

0.5; 0.4; covariance 0.3 − 0.2 = 0.1; divided by √(0.25 × 0.24): **0.41**.

</details>

**11.** From this table, E[Y | X = 1] and E[Y | X = 0]? Check with the law of total expectation.

<details class="answer">
<summary>Solution</summary>

0.6 and 0.2; ½ × 0.6 + ½ × 0.2 = **0.4** ✓.

</details>

**12.** With 80% a day is calm (standard deviation 0.7%), otherwise wild (2.5%), mean 0 in both. Overall standard deviation? Kurtosis (normal within each)?

<details class="answer">
<summary>Solution</summary>

0.8 × 0.49 + 0.2 × 6.25 = 1.642: **1.28%**. Fourth moment 3 × (0.8 × 0.49² + 0.2 × 6.25²) = 24.01; divided by 1.642² = **8.9** instead of 3. Fat tails from a mixture of two normals.

</details>

**13.** The number of orders a day is Poisson with mean 50; each has an average size of 200 with standard deviation 150. Mean and standard deviation of the daily volume?

<details class="spoiler">
<summary>Hint</summary>

Var = E[N]·Var(size) + Var(N)·E[size]².

</details>

<details class="answer">
<summary>Solution</summary>

10,000; 50 × 22,500 + 50 × 40,000 = 3,125,000: **1,768**.

</details>

**14.** Hedge ratio: your position has a standard deviation of 8, the future one of 5, correlation 0.9. Best ratio? Remaining standard deviation?

<details class="answer">
<summary>Solution</summary>

0.9 × 8/5 = **1.44**; 8 × √(1 − 0.81) = **3.49**. At a correlation of 0.9, 44% of the risk still remains.

</details>

### Hard

**15.** X and Y are normal with mean 0, standard deviation 1 and correlation ρ. E[Y | X = x]? P(both > 0) for ρ = ½?

<details class="answer">
<summary>Solution</summary>

ρx. The probability is ¼ + arcsin(ρ)/(2π) = ¼ + 1/12 = **⅓**.

</details>

**16.** X₁, …, X_n uniform. You add numbers until the sum exceeds 1. How many do you need on average?

<details class="spoiler">
<summary>Hint</summary>

P(n numbers still have a sum below 1) = 1/n!.

</details>

<details class="answer">
<summary>Solution</summary>

Σ_{n≥0} P(more than n needed) = Σ 1/n! = **e ≈ 2.718**.

</details>

**17.** Moment generating function of N(μ, σ²)? Use it to find E[e^X], and E[X⁴] for μ = 0, σ = 1.

<details class="answer">
<summary>Solution</summary>

e^{μt + ½σ²t²}. t = 1: **e^{μ + σ²/2}**. Expand e^{t²/2}: the term t⁴/8 = E[X⁴]t⁴/24: **3**.

</details>

**18.** What does the correlation of returns do when both markets are equally exposed to a common factor (beta 1, own volatility 10%) and the factor's volatility jumps from 10% to 40%?

<details class="answer">
<summary>Solution</summary>

ρ = f²/(f² + e²): from 0.01/0.02 = **0.5** to 0.16/0.17 = **0.94**. "Correlations rise in a crisis" without anything having changed in the betas.

</details>

### Interview

**19.** *"Correlation of A and B is 0.8, of B and C 0.8. What can you say about A and C?"*

<details class="spoiler">
<summary>Hint</summary>

Think of angles: cos θ = 0.8.

</details>

<details class="answer">
<summary>Solution</summary>

The angle is 36.9° each; so A and C are at most 73.7° apart: correlation at least 2 × 0.64 − 1 = **0.28**, at most 1.

</details>

**20.** *"Roll a die, then toss as many coins as it shows. Average and variance of the number of heads?"*

<details class="answer">
<summary>Solution</summary>

Average 1.75. Variance: E[n]/4 + Var(n)/4 = 0.875 + 35/48 = **1.604**.

</details>

**21.** *"A share has a volatility of 20%, its option a delta of 0.5 and costs 5% of the share price. Volatility of the option?"*

<details class="answer">
<summary>Solution</summary>

Leverage 0.5/0.05 = 10: about **200%** at first.

</details>

**22.** *"The average of many uncorrelated shares has no risk any more. True?"*

<details class="answer">
<summary>Solution</summary>

Only with *truly* uncorrelated ones. With an average correlation ρ̄ a volatility of σ√ρ̄ remains. Even 0.05 leaves 22% of it.

</details>
