# Practice · 7 problems

### Warm-up

**1.** Ticker "ABC" until 2018 company X, from 2019 on company Y. What breaks when you join by ticker?

<details class="answer">
<summary>Solution</summary>

The history of two companies becomes one. Join by a **permanent ID** with validity interval.

</details>

**2.** A future: tick 0.25, multiplier 50. Value of a tick? 7 ticks on 3 contracts?

<details class="answer">
<summary>Solution</summary>

12.50; **262.50**.

</details>

### Core

**3.** Intervals [start, end): X valid until 2024-03-01, Y from 2024-03-01. Which holds on 1 March?

<details class="answer">
<summary>Solution</summary>

**Y** alone. Half-open intervals leave no gap and no double.

</details>

**4.** An announcement: event 30 April (quarter end), published 12 May 16:30, received 16:31, your decision daily at 16:00. First use?

<details class="answer">
<summary>Solution</summary>

**13 May**, 16:00.

</details>

**5.** The multiplier changed from 100 to 10 in 2015. You use today's 10 for all years. Error?

<details class="answer">
<summary>Solution</summary>

P&L before 2015 is too small by a factor of **10**. Contract data need intervals as well.

</details>

**6.** Sketch a query: all instruments valid on day d.

<details class="answer">
<summary>Solution</summary>

`WHERE valid_from <= d AND (valid_to IS NULL OR d < valid_to)`; and for a revision: the row whose *recorded* time is ≤ the decision time.

</details>

### Interview

**7.** *"Which four times does a data row need?"*

<details class="answer">
<summary>Solution</summary>

Event, publication, receipt, (decision). Whoever stores only one of them can no longer check the look-ahead later.

</details>
