# Practice · 9 problems

### Warm-up

**1.** Convex? x², e^x, ln x, |x|, x³, max(x, 0)?

<details class="answer">
<summary>Solution</summary>

**yes, yes, no (concave), yes, no, yes.**

</details>

**2.** Is the set {(x, y): x² + y² ≥ 1} convex?

<details class="answer">
<summary>Solution</summary>

**No**: the hole.

</details>

**3.** Jensen: E[X²] against E[X]²?

<details class="answer">
<summary>Solution</summary>

**≥**, the difference is the variance.

</details>

### Core

**4.** The value of a call is convex in the strike. Calls at 90 and 110 cost 14 and 4. Upper bound for 100?

<details class="answer">
<summary>Solution</summary>

**9**.

</details>

**5.** Is "hold at most 20 shares of 500" a convex restriction?

<details class="answer">
<summary>Solution</summary>

**No**: the average of two portfolios with 20 names has up to 40.

</details>

**6.** Turn min |w₁| + |w₂| into a linear programme.

<details class="answer">
<summary>Solution</summary>

Variables uᵢ ≥ wᵢ, uᵢ ≥ −wᵢ; minimise **u₁ + u₂**.

</details>

**7.** Why is any local minimum of a convex function also a global one?

<details class="answer">
<summary>Solution</summary>

If there were a lower point elsewhere, the connecting line would lie below the local minimum immediately next to it, and the function lies below the line: contradiction.

</details>

### Hard

**8.** E[1/X] for X = 0.5 or 1.5 with ½ each against 1/E[X]?

<details class="answer">
<summary>Solution</summary>

1.333 against 1. That is why the average P/E is higher than the P/E of the averages.

</details>

### Interview

**9.** *"Shares at 100, will be 80 or 120 tomorrow. Somebody offers you a contract that pays S²/100. Fair value with zero interest?"*

<details class="answer">
<summary>Solution</summary>

½(64 + 144) = **104**, not 100: convexity is worth 4.

</details>
