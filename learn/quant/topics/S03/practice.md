# Practice · 5 problems

### Warm-up

**1.** Window 10:00–10:01, watermark 10:01:05, event from 10:00:58 arrives at 10:01:07. What now?

<details class="answer">
<summary>Solution</summary>

**Too late**: correct the result (new version) or put it into a side channel, by a fixed rule.

</details>

### Core

**2.** Checkpoint every 60 s, crash after 45 s, 20,000 events a second. How many are repeated?

<details class="answer">
<summary>Solution</summary>

**900,000**. The sink must tolerate duplicates.

</details>

**3.** The stream and the nightly batch show 1,000,000 and 1,000,340 trades. Which one counts?

<details class="answer">
<summary>Solution</summary>

Usually the batch (all late ones are in it). The difference must be explainable: count late events.

</details>

**4.** Privacy: a person's data must be deleted, the log is unchangeable. Idea?

<details class="answer">
<summary>Solution</summary>

Encrypt per person and destroy the **key**.

</details>

### Interview

**5.** *"Why event time and not processing time?"*

<details class="answer">
<summary>Solution</summary>

Only with it do you obtain the same windows on repeating. Otherwise the result depends on how fast the computer was.

</details>
