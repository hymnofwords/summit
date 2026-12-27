# Practice · 7 problems

### Warm-up

**1.** Orders: filled after 2, 5, 8 s; cancelled after 3, 6 s. Kaplan–Meier at 8 s?

<details class="answer">
<summary>Solution</summary>

4/5 × 2/3 × 0 : at 5 s: at risk 3 → **0.533**; at 8 s 0.

</details>

**2.** What happens if one leaves out the cancelled ones?

<details class="answer">
<summary>Solution</summary>

The fill time appears **too short**.

</details>

### Core

**3.** Hazard constant 0.1 per second. Chance of being unfilled after 20 s?

<details class="answer">
<summary>Solution</summary>

e^{−2} = **13.5%**.

</details>

**4.** Cox coefficient of queue length (per 100 shares) −0.25. Effect of 400 more?

<details class="answer">
<summary>Solution</summary>

e^{−1} = **0.37 times** the hazard.

</details>

**5.** Fill rate 0.06, cancel rate 0.04 per second (competing). Share finally filled?

<details class="answer">
<summary>Solution</summary>

**60%**. The Kaplan–Meier curve for fills (cancellation as censoring) goes to 100%: that would only hold if no one cancelled.

</details>

**6.** Traders cancel when the price runs away. Is censoring "uninformative"?

<details class="answer">
<summary>Solution</summary>

**No**: exactly those orders would hardly have been filled.

</details>

### Interview

**7.** *"What do survival curves have to do with trading?"*

<details class="answer">
<summary>Solution</summary>

Time to fill, life of a strategy, holding period, default. Everywhere where some have "not yet" had the event.

</details>
