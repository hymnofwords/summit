# Practice · 8 problems

### Warm-up

**1.** 15:30 in New York in January, in UTC? In July?

<details class="answer">
<summary>Solution</summary>

**20:30**; 19:30.

</details>

**2.** Trading in a future on Sunday, 18:00. Which trading day?

<details class="answer">
<summary>Solution</summary>

Usually **Monday**. The session decides, not the calendar.

</details>

### Core

**3.** Weekly bars, ending on Friday. Monday's decision may use which bar?

<details class="answer">
<summary>Solution</summary>

That of last Friday, stamped with its **end**.

</details>

**4.** An `asof` join: trades at 10:00:05, quotes 10:00:04 and 10:00:05.200. Which one?

<details class="answer">
<summary>Solution</summary>

**10:00:04** (backward). At equal time: decide whether equal is permitted.

</details>

**5.** EWMA with a half-life of 10 days: λ? Weight of today?

<details class="answer">
<summary>Solution</summary>

0.5^{0.1} = **0.933**; 0.067.

</details>

**6.** A rolling mean over 20 days for day t with the value of t, traded at the opening of t. Error?

<details class="answer">
<summary>Solution</summary>

Look-ahead: `.shift(1)`.

</details>

**7.** On the night of the change to winter time 02:30 occurs twice. Storage?

<details class="answer">
<summary>Solution</summary>

In **UTC**, with the zone as an additional field.

</details>

### Think further

**8.** Asia, Europe, America: "correlation of daily returns" of closing prices is 0.3 between Tokyo and New York, 0.6 with a lag of one day. Why?

<details class="answer">
<summary>Solution</summary>

The closing times are 14 hours apart: the same news falls on *different* days.

</details>
