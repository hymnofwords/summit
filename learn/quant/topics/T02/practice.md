# Practice · 27 problems

### Linear algebra and regression

**1.** *"What is a covariance matrix, and why can it have no negative eigenvalue?"*

<details class="answer">
<summary>Solution</summary>

Entry (i, j) is cov(xᵢ, xⱼ). For any weights w, wᵀΣw is the variance of the portfolio, and so ≥ 0. For an eigenvector v: vᵀΣv = λ|v|², so **λ ≥ 0**.

</details>

**2.** *"Three assets: ρ₁₂ = 0.9, ρ₂₃ = 0.9. What values may ρ₁₃ have?"*

<details class="spoiler">
<summary>Hint</summary>

Think of angles, or demand determinant ≥ 0.

</details>

<details class="answer">
<summary>Solution</summary>

0.81 ± 0.19: **0.62 to 1**.

</details>

**3.** *"Derive the least squares estimate."*

<details class="answer">
<summary>Solution</summary>

Minimise |y − Xb|²: gradient −2Xᵀ(y − Xb) = 0 → **b = (XᵀX)⁻¹Xᵀy**. In words: residuals perpendicular to every column. Then say when it fails: XᵀX not invertible.

</details>

**4.** *"You regress y on x, then y on x and z, where z is uncorrelated with x. What happens to the coefficient of x? To its standard error?"*

<details class="answer">
<summary>Solution</summary>

Coefficient practically **unchanged**; standard error **smaller**, if z explains y (less residual variance).

</details>

**5.** *"What does ridge do to a portfolio optimisation?"*

<details class="answer">
<summary>Solution</summary>

Adding λ to the diagonal of Σ is as if every asset had extra risk of its own: the weights become less extreme, and for λ → ∞ they are proportional to the expected returns.

</details>

### Probability

**6.** *"A coin with P(heads) = p. Expected number of tosses until both sides have appeared?"*

<details class="answer">
<summary>Solution</summary>

1 + p·(1/(1 − p)) + (1 − p)·(1/p). For p = ½: **3**. For 0.9: 10.1.

</details>

**7.** *"Bivariate normal with ρ = 0.5: E[X | X + Y = 3]? E[X | Y = 2]?"*

<details class="answer">
<summary>Solution</summary>

By symmetry **1.5**; ρ·2 = **1**.

</details>

**8.** *"X ~ N(0,1). Correlation of X and X²? And of X and X³?"*

<details class="answer">
<summary>Solution</summary>

E[X³] = 0: **0**; 3/√15 = **0.77**.

</details>

**9.** *"Random walk from 0. Expected number of steps until |position| = 10? Probability of touching +10 before −5?"*

<details class="answer">
<summary>Solution</summary>

X² − n is a martingale: **100**; 5/15 = **⅓**.

</details>

**10.** *"Expected maximum of a Brownian path over one unit of time?"*

<details class="answer">
<summary>Solution</summary>

Reflection: distributed like |Z|: √(2/π) = **0.80**.

</details>

**11.** *"Four points at random on a sphere. Is the centre inside their tetrahedron?"*

<details class="spoiler">
<summary>Hint</summary>

Choose the first three as lines through the centre, then toss for the sides.

</details>

<details class="answer">
<summary>Solution</summary>

Given three lines and a fourth point, exactly one of the 8 choices of sides encloses the centre: **1/8**. (In the plane, three points on a circle: ¼.)

</details>

### Options

**12.** *"Share at 100, tomorrow 110 with 90% or 95 with 10%, no interest. Price of a call with strike 100?"*

<details class="answer">
<summary>Solution</summary>

Hedge: q = 5/15 = ⅓: **3.33**. The 90% is irrelevant to the price! (It is reflected in the share price of 100 – one should wonder about that.)

</details>

**13.** *"What is a call with strike 0 worth? A digital 'pays S if S > K'?"*

<details class="answer">
<summary>Solution</summary>

The share minus the dividends until then: S; **S·N(d₁)**.

</details>

**14.** *"Interest rises. What happens to calls, puts? And volatility up for a deep in-the-money digital?"*

<details class="answer">
<summary>Solution</summary>

Call **up**, put **down** (N06.04). The digital **falls**: it is already "yes", and fluctuation can only harm it.

</details>

**15.** *"An option at the money, 3 months, volatility 32%, share 50. Price in your head?"*

<details class="answer">
<summary>Solution</summary>

0.4 × 50 × 0.32 × 0.5 = **3.2**.

</details>

**16.** *"You sold a call and hedge daily. Implied 20%, realised 20%. Profit?"*

<details class="answer">
<summary>Solution</summary>

**About zero on average**, but spread around it: relative error about 0.9/√(number of hedges)... with 63 days about ±10% of the premium. And costs on top.

</details>

**17.** *"Which has more vega: the 1-month or the 1-year option at the money? Which has more gamma?"*

<details class="answer">
<summary>Solution</summary>

Vega ∝ √T: 1 year, 3.5 times. Gamma ∝ 1/√T: **1 month**, 3.5 times.

</details>

**18.** *"A put at 90 costs 4, one at 80 costs 5. What do you do?"*

<details class="answer">
<summary>Solution</summary>

Buy the 90, sell the 80: receive 1 and own something that pays 0 to 10. **Arbitrage** – or an old quote. First check the quote.

</details>

### Statistics and markets

**19.** *"Your signal has a correlation of 0.03 with the next day's return, over 1,000 shares. Sharpe ratio?"*

<details class="answer">
<summary>Solution</summary>

IC × √(number of independent bets) = 0.03 × √(1000 × 252) = 15 if everything were independent. Realistically perhaps 20 independent bets a day: 0.03 × √5,040 = **2.1**, before costs.

</details>

**20.** *"Two strategies, Sharpe ratio 1 each, correlation 0.5. Combined?"*

<details class="answer">
<summary>Solution</summary>

2/√(2 + 2 × 0.5) = **1.15**.

</details>

**21.** *"How would you notice that a backtest looks into the future?"*

<details class="answer">
<summary>Solution</summary>

Delay the signal by a day; change future prices and see whether orders change; Sharpe ratio above 3 with daily data; profits exactly on days with corrections of data.

</details>

**22.** *"The price of a future is below the spot price. Free money?"*

<details class="answer">
<summary>Solution</summary>

No: income (dividends, convenience yield, foreign interest) above financing (C08.02). Only a deviation from *that* counts.

</details>

**23.** *"You have 10 seconds: buy at 100.02 or bid at 99.98?"*

<details class="answer">
<summary>Solution</summary>

Depends: how urgent (does my signal expire?), how long is the queue, which side is heavier? The 4 cents are paid in the one case and risked in the other (Q03).

</details>

**24.** *"A fund has returned +1% every month for 5 years. What do you think of?"*

<details class="answer">
<summary>Solution</summary>

Three things: smoothed valuations, sold insurance, **fraud**. I ask who values the positions and who holds them in custody.

</details>

**25.** *"What happens in the overnight market if everyone wants to sell at the opening?"*

<details class="answer">
<summary>Solution</summary>

The opening auction looks for *one* price with the largest volume; the price jumps, and stop orders are executed far below their limit (C02.04).

</details>

### Estimation and judgement

**26.** *"How many options contracts would you have to trade to hedge the vega of a pension fund?"* You do not know the size. What do you do?

<details class="answer">
<summary>Solution</summary>

Ask for the size and term; assume aloud: say 1 billion of insurance-like promises, vega 0.3% per point = 3 million per point; an index option with a vega of 10 × 100 = 1,000 per contract: **3,000 contracts**. Then compare with the daily volume.

</details>

**27.** *"Tell me about a mistake."*

<details class="answer">
<summary>Solution</summary>

Real one, short: what happened, what it cost, how it was found, **what you changed so that it cannot happen again**. The last part is what they listen for.

</details>
