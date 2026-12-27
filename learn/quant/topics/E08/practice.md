# Practice · 20 problems

### Warm-up

**1.** Trades arrive at 12 a minute (Poisson). Average gap? Chance of a gap over 15 seconds?

<details class="answer">
<summary>Solution</summary>

5 seconds; e^{−3} = **5.0%**.

</details>

**2.** 40% of these trades are buys. Rate of the buys? Chance of no buy for 30 seconds?

<details class="answer">
<summary>Solution</summary>

4.8 a minute; e^{−2.4} = **9.1%**.

</details>

**3.** A simulation with 10,000 paths has a standard error of 0.08. How many for 0.02?

<details class="answer">
<summary>Solution</summary>

16 times: **160,000**.

</details>

**4.** Two streams with rates 3 and 5 an hour. Rate together? Chance that the next is from the first?

<details class="answer">
<summary>Solution</summary>

**8**; **3/8**.

</details>

### Core

**5.** Exactly 6 orders came in one hour (Poisson). Chance that all came in the first half hour? That 3 came in each half?

<details class="answer">
<summary>Solution</summary>

The arrival times are like 6 uniform points: 1/64 = **1.6%**; C(6,3)/64 = **31%**.

</details>

**6.** And on average when did the *last* of them come?

<details class="answer">
<summary>Solution</summary>

The largest of 6 uniform: 6/7 of an hour = **51.4 minutes**.

</details>

**7.** Calls: 2 per hour at night (8 h), 10 by day (16 h). Average per day? P(more than 200 in a day), normal approximation?

<details class="answer">
<summary>Solution</summary>

176, standard deviation 13.3: z = 1.85: **3.2%**.

</details>

**8.** Estimate π with random points in the square: 10,000 points. Standard error?

<details class="answer">
<summary>Solution</summary>

4·√(0.785 × 0.215/10,000) = **0.016**. So only one reliable digit after the point.

</details>

**9.** Price an option by simulation: average 8.02, standard deviation of the payoffs 13.0, 50,000 paths. 95% interval?

<details class="answer">
<summary>Solution</summary>

8.02 ± 1.96 × 0.0581 = **7.91 to 8.13**.

</details>

**10.** Antithetic pairs (Z and −Z) for the average of e^Z. Correlation of the two halves?

<details class="answer">
<summary>Solution</summary>

E[e^Z·e^{−Z}] = 1; covariance 1 − e = −1.718; variance e² − e = 4.671: **−0.368**. The variance per pair falls by the factor 1 − 0.368 = 0.632, compared with two independent draws.

</details>

**11.** A control variate has correlation 0.95 with the payoff. By what factor do you save paths?

<details class="answer">
<summary>Solution</summary>

1 − 0.9025 = 0.0975: **ten times** fewer.

</details>

**12.** 1,000 paths, an event with true probability 0.0005. Chance of not seeing it a single time?

<details class="answer">
<summary>Solution</summary>

0.9995^{1000} = **61%**. For rare events, plain simulation is blind.

</details>

### Hard

**13.** Importance sampling: estimate P(Z > 4) by drawing from N(4, 1). What weight does a draw x get? Roughly how much better is it?

<details class="spoiler">
<summary>Hint</summary>

Ratio of the densities φ(x)/φ(x − 4).

</details>

<details class="answer">
<summary>Solution</summary>

**e^{−4x + 8}**. Plain: relative error with n draws √(1/(3.17 × 10⁻⁵ n)) = 178/√n. Weighted: E[w²; x > 4] = e^{16}·N(−8) = 5.5 × 10⁻⁹, divided by p² = 1.0 × 10⁻⁹ is 5.5: relative error 2.1/√n. That is about **7,000 times** fewer draws.

</details>

**14.** Buy orders 30, sell orders 20 per minute, sizes 100 each. Standard deviation of the net flow in 10 minutes?

<details class="answer">
<summary>Solution</summary>

Difference of independent Poissons: variance 300 + 200 = 500: 22.4 orders, so **2,236** shares, with a mean of +10,000.

</details>

**15.** Shops open with rate λ(t) = 2t per hour, t from 0 to 3. Average number of customers in all? Time of the first: distribution?

<details class="answer">
<summary>Solution</summary>

∫2t dt = **9**. P(no one before t) = **e^{−t²}**.

</details>

**16.** Stratification: you draw one uniform number in each of the n intervals ((k−1)/n, k/n) in order to integrate x. Variance compared with n free draws?

<details class="answer">
<summary>Solution</summary>

Each stratum: 1/(12n²); average: 1/(12n³). Free: 1/(12n). So **n² times** smaller.

</details>

### Interview

**17.** *"Cars pass at 0.95 probability at least one in 30 minutes. Chance of at least one in 10?"*

<details class="answer">
<summary>Solution</summary>

None in 30: 0.05 = q³ → q = 0.368: **63%**.

</details>

**18.** *"How do you generate a normal number from uniform ones?"*

<details class="answer">
<summary>Solution</summary>

N⁻¹(U); or Box–Muller: √(−2 ln U₁)·cos(2πU₂). (−2 ln U₁ is exponential with mean 2: the squared radius of two normals.) A sum of 12 uniform ones minus 6 has the right variance but no tails beyond 6.

</details>

**19.** *"Buses every 10 minutes on average, Poisson. You have been waiting for 10 minutes. How long still?"*

<details class="answer">
<summary>Solution</summary>

**10** minutes. And the gap in which you arrived lasts 20 on average.

</details>

**20.** *"Your simulation gives a different price each time. What do you do?"*

<details class="answer">
<summary>Solution</summary>

Fix the seed for the *reproduction*; report the standard error for the *accuracy*. The first does not replace the second. Compare variants on the same random numbers.

</details>
