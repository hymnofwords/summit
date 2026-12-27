# Practice · 7 problems

### Warm-up

**1.** Replica 2 s behind. You write, then read there. What do you see?

<details class="answer">
<summary>Solution</summary>

Possibly the **old** value. Read your own writes from the leader.

</details>

**2.** Partition by date: all of today's writes go where?

<details class="answer">
<summary>Solution</summary>

To **one** partition (hot spot). By instrument, or date + instrument.

</details>

### Core

**3.** Two processes read position 100; one adds 20, the other 30, both write. Result? Cure?

<details class="answer">
<summary>Solution</summary>

120 or 130 instead of **150** (lost update). Atomic `SET q = q + 20`, a lock, or a version number.

</details>

**4.** 5 nodes. How many must agree? How many may fail?

<details class="answer">
<summary>Solution</summary>

**3; 2**.

</details>

**5.** A request had no answer after 1 s. Has it been carried out?

<details class="answer">
<summary>Solution</summary>

**Unknown**. Repeat only with the same key.

</details>

**6.** Clocks differ by up to 5 ms. Event A 10:00:00.001 on X, B .003 on Y. Order?

<details class="answer">
<summary>Solution</summary>

Not decidable. Logical counters, or one place that numbers.

</details>

### Interview

**7.** *"Exactly once: does it exist?"*

<details class="answer">
<summary>Solution</summary>

Delivery not; the **effect**, yes: at least once + ignoring duplicates.

</details>
