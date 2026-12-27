# Practice · 9 problems

### Warm-up

**1.** d(W²)? d(W³)?

<details class="answer">
<summary>Solution</summary>

2W dW + dt; 3W² dW + 3W dt.

</details>

**2.** S follows a geometric Brownian motion with μ = 8%, σ = 30%. Drift of ln S?

<details class="answer">
<summary>Solution</summary>

8% − 4.5% = **3.5%**.

</details>

**3.** Variance of ∫₀^T t dW?

<details class="answer">
<summary>Solution</summary>

∫t² dt = **T³/3**.

</details>

### Core

**4.** ∫₀^T W dW? Check the average.

<details class="answer">
<summary>Solution</summary>

(W(T)² − T)/2. Average (T − T)/2 = **0** ✓.

</details>

**5.** S is a geometric Brownian motion. What does 1/S follow?

<details class="answer">
<summary>Solution</summary>

f″ = 2/S³: d(1/S) = (1/S)[(−μ + **σ²**)dt − σ dW]. So if EUR/USD has no drift, USD/EUR has one (Siegel).

</details>

**6.** S² ? Which growth rate does its average have?

<details class="answer">
<summary>Solution</summary>

dS² = S²[(2μ + σ²)dt + 2σ dW]: **2μ + σ²** (see T02.04).

</details>

**7.** Ornstein–Uhlenbeck: θ = 5 a year, σ = 10. Half-life? Long-run standard deviation?

<details class="answer">
<summary>Solution</summary>

ln 2/5 = 0.139 years = **35 trading days**; 10/√10 = **3.16**.

</details>

**8.** Two shares with the same Brownian motion, σ₁ = 20%, σ₂ = 30%. d(S₁S₂): extra drift term?

<details class="answer">
<summary>Solution</summary>

The cross term σ₁σ₂ρ = **6%**.

</details>

### Interview

**9.** *"The average of a geometric Brownian motion grows with μ, its median with μ − σ²/2. Which do you experience?"*

<details class="answer">
<summary>Solution</summary>

The median: *one* path has in the long run the growth rate **μ − σ²/2** with certainty. For σ = 60%, μ = 15% it is −3%.

</details>
