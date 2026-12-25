---
id: QT-G09.FRAME
title: "Audit a vendor-style dataset"
version: 2
---

Two companies sell you the same history. One says a stock paid a dividend of 0.80. The other says 0.95. Your program must run tonight.

Averaging gives 0.875, a dividend nobody ever paid. Picking one at random hides the problem. This topic is about what to do instead: check the delivery, decide what may be used, and know which old results are affected.

### The five steps

1. **Permission.** What you may do with the data.
2. **Compare.** Rows, names and changes since last time.
3. **Check by hand.** Choose the rows that matter.
4. **Time.** Lost messages and wrong clocks.
5. **Decide.** Release, hold back, and follow the consequences.

### Can you skip this?

> [!pause] Try it
> 1% of the rows in a file are wrong. You check 50 random rows and all are fine. Is the file good?

<details class="answer">
<summary>Answer</summary>

You cannot say. You had only a **39%** chance of meeting a bad row.

</details>
