# Practice · 18 problems

### Warm-up

**1.** Prior Beta(1, 1), 7 successes in 10. Posterior? Mean?

<details class="answer">
<summary>Solution</summary>

Beta(8, 4): **0.667**.

</details>

**2.** Prior Beta(20, 20), the same data?

<details class="answer">
<summary>Solution</summary>

Beta(27, 23): **0.54**. The prior counts like 40 tosses already seen.

</details>

**3.** Prior N(0, 2²), a measurement of 6 with standard error 2. Posterior mean and standard deviation?

<details class="answer">
<summary>Solution</summary>

Equal precision: **3**; 2/√2 = **1.41**.

</details>

**4.** Name one difference between a 95% credible and a 95% confidence interval.

<details class="answer">
<summary>Solution</summary>

Credible: "with this prior and these data, the parameter lies in it with 95%." Confidence: "a procedure that hits in 95% of repetitions."

</details>

### Core

**5.** Prior Sharpe ratio 0 ± 0.4. Your backtest: 1.2 ± 0.5. Best estimate, uncertainty, P(ratio > 0)?

<details class="answer">
<summary>Solution</summary>

Precisions 6.25 and 4: 4.8/10.25 = **0.47 ± 0.31**; P(Z > −1.5) = **93%**.

</details>

**6.** Defects: prior Gamma (shape 2, rate 1 per day); in 5 days 14 defects. Posterior mean?

<details class="answer">
<summary>Solution</summary>

(2 + 14)/(1 + 5) = **2.67** per day.

</details>

**7.** With this posterior: chance of no defect tomorrow?

<details class="spoiler">
<summary>Hint</summary>

Average e^{−λ} over the posterior: (b/(b + 1))^a.

</details>

<details class="answer">
<summary>Solution</summary>

(6/7)^{16} = **8.5%**. Inserting λ = 2.67 gives 6.9%: too certain, since the uncertainty about λ is missing.

</details>

**8.** Beta(8, 4). Chance that the next *two* are both successes?

<details class="answer">
<summary>Solution</summary>

8/12 × 9/13 = **0.4615**, more than 0.667² = 0.444.

</details>

**9.** Which prior corresponds to ridge regression, which to lasso?

<details class="answer">
<summary>Solution</summary>

Normal around 0 for **ridge**; Laplace (double exponential) for **lasso**. The penalty is −log of the prior.

</details>

**10.** Metropolis: the target is proportional to e^{−x²/2}. You are at 1, proposal 2. Acceptance? Proposal 0.5?

<details class="answer">
<summary>Solution</summary>

e^{−1.5} = **22%**; higher density: **1**.

</details>

**11.** A chain of 20,000 draws has an autocorrelation that falls like 0.9^k. Effective number?

<details class="answer">
<summary>Solution</summary>

Factor (1 + 0.9)/(1 − 0.9) = 19: about **1,050**.

</details>

**12.** Acceptance rate 98%. Good?

<details class="answer">
<summary>Solution</summary>

No: the steps are **too small**, the chain creeps. At 1% they are too large. For one parameter 40–50% is typical, for many about 23%.

</details>

**13.** Two parameters with a correlation of 0.99 in the posterior. Why is Gibbs slow, and what helps?

<details class="answer">
<summary>Solution</summary>

It may move only parallel to the axes, and in a narrow diagonal ridge that means tiny steps (autocorrelation ρ² = 0.98). Remedy: draw both together, or rotate/standardise the parameters.

</details>

### Hard

**14.** Eight strategies have measured ratios with a mean of 0.5 and a standard deviation of 0.6; each standard error is 0.5. How large is the true spread? To which value do you shrink one with 1.4?

<details class="spoiler">
<summary>Hint</summary>

Var(measured) = Var(true) + SE².

</details>

<details class="answer">
<summary>Solution</summary>

0.36 − 0.25 = 0.11, so **0.33**. Weight of the measurement 0.11/0.36 = 0.306: 0.5 + 0.306 × 0.9 = **0.78**.

</details>

**15.** Model A: coin fair. Model B: p uniform on (0, 1). Data: 60 heads in 100. Bayes factor for B?

<details class="answer">
<summary>Solution</summary>

P(data | B) = 1/101 = 0.0099. P(data | A) = C(100,60)/2¹⁰⁰ = 0.01084. Factor **0.91**: slightly *for* the fair coin, though the p-value is 5.7%. A vague alternative wastes its probability on values such as 0.1.

</details>

**16.** A normal mean is measured with 1/16 of the prior's variance. How much of the way from prior to measurement does the posterior go?

<details class="answer">
<summary>Solution</summary>

16/17 = **94%**.

</details>

### Interview

**17.** *"I toss a coin from my pocket ten times: ten heads. What is the chance of heads next time?"*

<details class="answer">
<summary>Solution</summary>

With a uniform prior 11/12. But coins from pockets are almost all fair. Say 1 in 10,000 has two heads: odds 1/9,999 × 1,024 = 0.10, so 9.3% two-headed: chance **55%**. Whoever says 92% has not thought about the coin.

</details>

**18.** *"No accident in 500 days. Estimate the probability per day."*

<details class="answer">
<summary>Solution</summary>

The most likely value is 0, but nobody believes that. Uniform prior: 1/502 = **0.2%**. The 95% upper limit is about 3/500 = 0.6% ("rule of three").

</details>
