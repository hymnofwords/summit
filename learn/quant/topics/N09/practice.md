# Practice · 6 problems

### Warm-up

**1.** Sold at 25% implied, realised 20%, dollar gamma ½ΓS² = 2,000 (constant), a quarter of a year. Profit?

<details class="answer">
<summary>Solution</summary>

½ΓS² × (implied² − realised²) × T = 2,000 × 0.0225 × 0.25 = **11.25**.

</details>

**2.** What if you hedge weekly instead of daily? Mean result? Spread?

<details class="answer">
<summary>Solution</summary>

Mean the same, spread √5 = **2.2 times** larger, costs lower.

</details>

### Core

**3.** Whalley–Wilmott band ∝ (cost·Γ²)^{1/3}. Costs eight times as high?

<details class="answer">
<summary>Solution</summary>

Band **twice** as wide.

</details>

**4.** A share jumps from 100 to 85, you are short a delta-hedged at-the-money call (gamma 0.04, premium 6). Loss from the jump (quadratic), real one at most?

<details class="answer">
<summary>Solution</summary>

½ × 0.04 × 225 = **4.5**. Exact: hedge 0.52 shares × −15 = −7.8 + call falls from 6 to about 0.8 = +5.2: **−2.6**: the quadratic overstates in a large move.

</details>

**5.** Path A realises its volatility while the share is at the strike, path B when it is far away. The same realised volatility, the same P&L?

<details class="answer">
<summary>Solution</summary>

**No**: weighting by gamma. Only a variance swap pays regardless of the path.

</details>

### Interview

**6.** *"You bought volatility at 20%, realised was 24%, and you have lost. How?"*

<details class="answer">
<summary>Solution</summary>

Hedged too seldom or at bad times; the moves came when gamma was small; costs; the implied volatility fell and you closed early.

</details>
