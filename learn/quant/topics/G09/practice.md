# Practice · 6 problems

### Warm-up

**1.** Licence: "internal research, no redistribution". May the figure go into a public blog? The monthly average return of the strategy?

<details class="answer">
<summary>Solution</summary>

Raw data **no**; derived results only if the contract allows it: ask, in writing.

</details>

**2.** A provider covers 98% of trading days. Enough?

<details class="answer">
<summary>Solution</summary>

Which 2%? If they are crash days: **no**.

</details>

### Core

**3.** You check 60 of 100,000 values by hand and find no error. Upper limit for the error rate (95%)?

<details class="answer">
<summary>Solution</summary>

3/60 = **5%**. For 0.1% you would need 3,000.

</details>

**4.** The clock runs ahead of yours by 40 ms ± 5. What do you do with timestamps?

<details class="answer">
<summary>Solution</summary>

Subtract 40, treat differences under **±5 to 10 ms** as undecidable. Causality on this scale cannot be proven.

</details>

**5.** 0.02% of messages are missing: 200 of a million, all in one minute at 14:30. Consequence?

<details class="answer">
<summary>Solution</summary>

The book of this minute is unusable; mark it and rebuild it from a snapshot. The daily average "99.98%" conceals it.

</details>

### Interview

**6.** *"What is written in a release decision for a data set?"*

<details class="answer">
<summary>Solution</summary>

Purpose, version (checksum), tests with results, known gaps, permitted use, who decides, and **when it is withdrawn**.

</details>
