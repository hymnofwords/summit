# Practice · 6 problems

### Warm-up

**1.** The feature was between −2 and 2 in training. Today 7. What does the system do?

<details class="answer">
<summary>Solution</summary>

Mark, position 0 or cap, inform. Not silently calculate on.

</details>

### Core

**2.** Paper: expected 6 bp slippage, actual 11, over 90 trades with a spread of 20 bp. Alarm?

<details class="answer">
<summary>Solution</summary>

5/(20/√90) = **2.4 errors**: yes, investigate.

</details>

**3.** Shortfall 11 bp = delay 5 + spread 3 + impact 2 + unfilled 1. Where do you begin?

<details class="answer">
<summary>Solution</summary>

With the **delay**: it is the largest, and it can be repaired by technology.

</details>

**4.** The new version is worse. Rollback: what must be prepared?

<details class="answer">
<summary>Solution</summary>

The old version ready to run, compatible state (positions, orders), a tested procedure, and who decides.

</details>

**5.** Order of actions in an incident?

<details class="answer">
<summary>Solution</summary>

**Stop the damage**, establish the state (positions, open orders), inform, find the cause, repair, learn.

</details>

### Interview

**6.** *"What does a good incident report not contain?"*

<details class="answer">
<summary>Solution</summary>

Names of the guilty. It contains: timeline, cause, why it was not noticed earlier, measures with owner and date.

</details>
