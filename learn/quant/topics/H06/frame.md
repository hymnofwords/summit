---
id: QT-H06.FRAME
title: "Advanced validation"
version: 2
---

A model predicts the next five days. You train it on Monday's row and test it on Tuesday's. The two rows look separate, yet their outcomes share four days. The model has already seen most of the answer.

This topic is about tests that look honest and are not, and about how much a good result really proves.

![Rows drawn as bars over days. Bars that share a day with a test bar are removed from training.](figures/purge-rows.svg)

### The five steps

1. **Purge.** Remove training rows that share outcome days with the test.
2. **Embargo.** Leave a gap after the test as well.
3. **Many paths or one history.** What reshuffled tests can and cannot tell you.
4. **Best of many.** Judge a result by how many you tried.
5. **How long, how fragile.** How much record you need, and how small a slip ruins the plan.

### Can you skip this?

> [!pause] Try it
> Each row's outcome covers its own day and the next two. The test rows start on days 4, 5 and 6. Which training rows must go?

<details class="answer">
<summary>Answer</summary>

Rows **2, 3, 7 and 8**. The test outcomes run to day **8**, not day 6.

</details>
