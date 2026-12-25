---
id: QT-H03.FRAME
title: "Chronological evaluation"
version: 2
---

We took 400 days of **pure noise**. Nothing in it can be predicted. Then we tested the same simple model in two ways.

| How it was tested | Link between forecast and outcome |
|---|---|
| Days shuffled, then split | **0.79** |
| Always trained on the past, tested on what came next | **−0.04** |

A link of 1 is perfect and 0 is none. The model learned nothing. The first **test** was broken.

### The five steps

1. **Three jobs for data.** Learn, choose, judge.
2. **Moving forward.** Expanding and rolling windows.
3. **What was known.** Outcomes that had not finished yet.
4. **Choosing inside.** Keep the choice away from the final score.
5. **Fixed rules.** When to refit, and what stays frozen.

### Can you skip this?

> [!pause] Try it
> You predict the move over the next 5 days. You train a model after the close on day 10. What is the latest day whose outcome is known?

<details class="answer">
<summary>Answer</summary>

**Day 5.** Its outcome ends at the close of day 10. Day 6's outcome needs day 11.

</details>
