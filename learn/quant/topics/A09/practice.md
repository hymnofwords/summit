# Practice · 7 problems

### Warm-up

**1.** Σ_{i=1}^{4} i²? Π_{i=1}^{3} (1 + 0.1)?

<details class="answer">
<summary>Solution</summary>

**30**; 1.331.

</details>

**2.** What does 1{P_t > P_{t−1}} mean, for prices 5, 6, 4, 4, 7?

<details class="answer">
<summary>Solution</summary>

1 on a rise: **1, 0, 0, 1**.

</details>

### Core

**3.** r_{t+1} = α + βx_t + ε_{t+1}. What is known at time t, what is not?

<details class="answer">
<summary>Solution</summary>

x_t is known; r_{t+1} and ε_{t+1} are not. α, β are **estimated**, from data up to t.

</details>

**4.** W_T = W₀ Π(1 + r_t). Return per year over T days?

<details class="answer">
<summary>Solution</summary>

(W_T/W₀)^{252/T} − 1.

</details>

**5.** Units of β, if r is in percent and x in volatility points?

<details class="answer">
<summary>Solution</summary>

Percent per volatility point.

</details>

**6.** Translate: "position = target risk ÷ volatility, at most 2, with yesterday's volatility".

<details class="answer">
<summary>Solution</summary>

p_t = min(σ*/σ_{t−1}, 2).

</details>

### Think further

**7.** A paper writes σ_t for the volatility used on day t, computed with r_t. What do you check?

<details class="answer">
<summary>Solution</summary>

Whether r_t is known at the time of trading. If not, the entire result rests on **look-ahead**.

</details>
