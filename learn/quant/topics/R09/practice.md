# Practice · 6 problems

### Warm-up

**1.** 80% of the work can be parallelised. Largest speed-up with 8 cores? With infinitely many?

<details class="answer">
<summary>Solution</summary>

1/(0.2 + 0.1) = **3.3**; 5.

</details>

**2.** 20 shares, choose any subset. Number?

<details class="answer">
<summary>Solution</summary>

2²⁰ = **1.05 million**.

</details>

### Core

**3.** 50 shares, choose exactly 10. Number? At a million per second?

<details class="answer">
<summary>Solution</summary>

1.03 × 10¹⁰: **2.9 hours**.

</details>

**4.** The relaxed solution has the value 7.9, rounding gives 7.6. How good is the rounded one at least?

<details class="answer">
<summary>Solution</summary>

At most **0.3** (4%) below the optimum: a relaxation is an upper bound.

</details>

**5.** A loop over 10⁷ rows takes 6 s, the vectorised form 0.08 s, but needs 4 GB. What do you do?

<details class="answer">
<summary>Solution</summary>

**Blocks** of e.g. 10⁵ rows: nearly the same speed with 1% of the memory.

</details>

### Interview

**6.** *"The graphics card is 100 times faster, says the brochure."*

<details class="answer">
<summary>Solution</summary>

Compared with what (one core, unvectorised)? With transfer of data? With the same accuracy? Measure your own problem from beginning to end.

</details>
