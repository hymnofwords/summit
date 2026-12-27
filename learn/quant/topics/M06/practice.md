# Practice · 8 problems

### Warm-up

**1.** Two parameters, one option price. Identified?

<details class="answer">
<summary>Solution</summary>

**No**: a whole curve of pairs fits.

</details>

**2.** A quote 4.0 at 4.4 and another 2.00 at 2.02. Ratio of weights 1/spread²?

<details class="answer">
<summary>Solution</summary>

1 : **400**.

</details>

**3.** Error in-sample 0.01, on options held out 0.35. Diagnosis?

<details class="answer">
<summary>Solution</summary>

**Overfitted**; fewer parameters or a penalty.

</details>

### Core

**4.** The error surface is a long narrow valley along a·b = const. What do you report?

<details class="answer">
<summary>Solution</summary>

Only the product is determined. Fix one by other information, or report the *range*.

</details>

**5.** Yesterday's parameters (0.04, 2.1), today's (0.09, 0.9), prices almost unchanged. What helps?

<details class="answer">
<summary>Solution</summary>

A penalty for the distance to yesterday, or fix one of the two. Otherwise the hedges jump although the market does not.

</details>

**6.** Longstaff–Schwartz with 1,000 paths and 10 basis functions gives a value *above* the tree. Why?

<details class="answer">
<summary>Solution</summary>

The regression sees the future of its own paths (**look-ahead**). Estimate the rule on some paths and value it on fresh ones: that gives a lower bound.

</details>

**7.** Which data belong in the test, not in the fit?

<details class="answer">
<summary>Solution</summary>

Strikes in between, a maturity left out, *tomorrow's* prices, and the hedging error.

</details>

### Interview

**8.** *"Two models fit perfectly. Which do you use for the hedge?"*

<details class="answer">
<summary>Solution</summary>

Neither by the fit alone. Compare hedging errors on past days, and report the difference as model risk.

</details>
