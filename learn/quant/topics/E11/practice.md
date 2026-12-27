# Practice · 18 problems

### Warm-up

**1.** X and Y uniform on (0, 1), independent. Density of the sum at 0.5?

<details class="answer">
<summary>Solution</summary>

**0.5** (triangle).

</details>

**2.** The sum of two independent Poissons with means 2 and 3?

<details class="answer">
<summary>Solution</summary>

Poisson with mean **5**: the generating functions e^{2(z−1)} and e^{3(z−1)} multiply.

</details>

**3.** Rank correlation of (1, 2, 3, 4) with (1, 10, 100, 1000)?

<details class="answer">
<summary>Solution</summary>

**1**. The usual one is only 0.82.

</details>

**4.** Log-likelihoods −120 with 3 parameters, −117 with 7. Which does AIC prefer?

<details class="answer">
<summary>Solution</summary>

240 + 6 = 246 against 234 + 14 = 248: the **first**.

</details>

### Core

**5.** X, Y independent exponential with rate 1. Density of X + Y? Of X/(X + Y)?

<details class="answer">
<summary>Solution</summary>

**s·e^{−s}** (gamma); **uniform** on (0, 1), and independent of the sum.

</details>

**6.** (X, Y) → (U, V) = (X + Y, X − Y). Jacobian determinant of the inverse?

<details class="answer">
<summary>Solution</summary>

X = (U+V)/2, Y = (U−V)/2: |det| = **½**.

</details>

**7.** For independent standard normal X and Y: distribution of X² + Y²? P(both within a circle of radius 2)?

<details class="answer">
<summary>Solution</summary>

Exponential with mean 2; 1 − e^{−2} = **86.5%**.

</details>

**8.** Two loans default with 5% each. P(both) if independent? If the copula has them always default together? If their correlation as indicators is 0.2?

<details class="answer">
<summary>Solution</summary>

**0.25%**; **5%**; 0.0025 + 0.2 × 0.0475 = **1.2%**.

</details>

**9.** Pearson correlation is unchanged by which transformations? Rank correlation?

<details class="answer">
<summary>Solution</summary>

By increasing **linear** ones; by **all** increasing ones.

</details>

**10.** Tail dependence of a normal copula with ρ = 0.9? Of a t copula with 4 degrees of freedom and ρ = 0?

<details class="answer">
<summary>Solution</summary>

**0**; about **0.08**. For a normal one, extreme events become independent in the limit, even with a high correlation. That is exactly what was wrong in the credit models before 2008.

</details>

**11.** 100 loans of 2%, one-factor normal model with ρ = 0.2. Default rate in a bad year with factor M = −2.33?

<details class="spoiler">
<summary>Hint</summary>

N((N⁻¹(p) − √ρ·M)/√(1 − ρ)).

</details>

<details class="answer">
<summary>Solution</summary>

(−2.054 + 1.042)/0.894 = −1.131: **12.9%**.

</details>

**12.** Two models: average log-likelihood difference per day 0.004, standard deviation of the daily differences 0.09, 1,500 days. Significant?

<details class="answer">
<summary>Solution</summary>

Error 0.09/√1500 = 0.00232: t = **1.7**. Not quite.

</details>

### Hard

**13.** X and Y have the joint density 2 on 0 < x < y < 1. Marginal density of X? E[Y | X = x]? Independent?

<details class="answer">
<summary>Solution</summary>

2(1 − x); (1 + x)/2; **no**, the region is not a rectangle.

</details>

**14.** How do you draw a pair with uniform marginals and a normal copula with ρ = 0.5? And then make exponential marginals?

<details class="answer">
<summary>Solution</summary>

Draw Z₁, Z₂ independent; Z₂′ = 0.5Z₁ + 0.866Z₂; U = N(Z₁), V = N(Z₂′). Then −ln(1 − U), −ln(1 − V). The dependence is unchanged by the second step, only the Pearson correlation is not.

</details>

**15.** The true distribution is t with 5 degrees of freedom; you fit a normal one by maximum likelihood. To what does the estimate of σ converge? What does it get wrong?

<details class="answer">
<summary>Solution</summary>

To the true standard deviation (√(5/3) in units of the t): the normal model that is *closest* in the Kullback–Leibler sense. The spread is right, the tail beyond 4σ is far too thin.

</details>

**16.** The ratio of two independent standard normals: what is its average?

<details class="answer">
<summary>Solution</summary>

It has a Cauchy distribution: there is **none**. Beware of ratios with a denominator that may be near zero (P/E, for example).

</details>

### Interview

**17.** *"Two shares have a correlation of 0.95 every normal day. On a crash day one falls by 10%. What about the other?"*

<details class="answer">
<summary>Solution</summary>

Linear model: about −9.5% × (ratio of volatilities), with a remaining spread of 31% of its volatility: rather certain. But two caveats: on a crash day volatility is several times higher, and if the first fell for a reason of *its own*, the correlation says nothing. So first ask why.

</details>

**18.** *"X and Y are independent uniform. P(XY < ½)?"*

<details class="answer">
<summary>Solution</summary>

½ + ∫_{½}^{1} 1/(2x) dx = ½(1 + ln 2) = **0.847**.

</details>
