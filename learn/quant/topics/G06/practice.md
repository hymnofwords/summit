# Practice · 7 problems

### Warm-up

**1.** Order 500, fills 200 and 150, then cancelled. Final state, position?

<details class="answer">
<summary>Solution</summary>

Cancelled with **350** filled, 150 cancelled.

</details>

**2.** Which transitions out of "filled" are permitted?

<details class="answer">
<summary>Solution</summary>

**None** (except a correction by the exchange, as an event of its own).

</details>

### Core

**3.** Cancel sent 10:00:00.100, fill 10:00:00.090 (exchange time) arrives 10:00:00.300, cancel confirmation arrives 10:00:00.250. Correct processing?

<details class="answer">
<summary>Solution</summary>

The fill was **before** the cancellation. After a cancellation too fills with an earlier time must be accepted. Position +fill.

</details>

**4.** You replace 100 with 200 while 60 of 100 have just been filled. How many still work, if 200 means the *total*?

<details class="answer">
<summary>Solution</summary>

**140**. If "200 new", 200: read the rules.

</details>

**5.** An order times out without an answer. You send again with a new number. What may happen? Right?

<details class="answer">
<summary>Solution</summary>

A double order. **Same** client number, or ask for the status first.

</details>

**6.** The end-of-day: own position 1,200, broker 1,250. What do you do first?

<details class="answer">
<summary>Solution</summary>

Stop new orders; compare fill by fill by exchange number; find the 50; **then** correct with an entry of its own, never by overwriting.

</details>

### Interview

**7.** *"What does idempotent mean? Example?"*

<details class="answer">
<summary>Solution</summary>

Processed twice, the same state as once. "Set position to 100" is, "add 100" is not, unless you remember the event's number.

</details>
