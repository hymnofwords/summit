# Practice · 7 problems

### Warm-up

**1.** Signal from the close on day t, fill at the close of day t. Permitted?

<details class="answer">
<summary>Solution</summary>

Only if you could compute before the close, e.g. with the price at 15:50. Otherwise from **t + 1**.

</details>

**2.** `pos.shift(1) * ret`: what does the shift do?

<details class="answer">
<summary>Solution</summary>

Yesterday's position earns today's return: without it you would trade with today's knowledge.

</details>

### Core

**3.** The vector test shows +12.0%, the event-driven one +10.8%. Name three legitimate reasons.

<details class="answer">
<summary>Solution</summary>

Whole numbers of shares, cash limits, fees per order, orders not filled. Every single one must be **shown by a number**.

</details>

**4.** Metamorphic: all prices ×10 and capital ×10. What must hold? All prices from day 500 on changed?

<details class="answer">
<summary>Solution</summary>

The same returns; orders up to day 499 **identical**.

</details>

**5.** A test: signal 0 everywhere. Expected?

<details class="answer">
<summary>Solution</summary>

P&L exactly the interest, no fees, **no** trades. Banal, and it finds errors surprisingly often.

</details>

**6.** Two engines agree to the cent and were written by the same person from the same specification. Conclusion?

<details class="answer">
<summary>Solution</summary>

The *calculation* is right. An error in the specification is in both.

</details>

### Interview

**7.** *"Which test do you write first for a backtester?"*

<details class="answer">
<summary>Solution</summary>

A series of five prices by hand, with one purchase, one dividend, one sale and a fee, to the cent. Then the change of the future.

</details>
