---
id: QT-B09.FRAME
title: "Overview: reports someone else can reproduce and trust"
level: L0
version: 1
status: numerically_verified
---

A colleague sends you a chart. A line goes up. The title says "Strategy growth". It has no unit, no dates, and no word about how many days are in it. Is it good?

You cannot say. It could be +0.1% in two days or +100% in ten years. And if you ask how it was made, the answer may be: "I ran some cells in a notebook, I am not sure in which order."

A report is good when a stranger can do two things with it. They can **read** it without asking you. And they can **make it again** and get the same page.

| Lesson | The question |
|---|---|
| 01 | Which chart fits my question, and what must be written on it? |
| 02 | How do I show a day without a price, or a number I am not sure of? |
| 03 | What has to stand next to an average? |
| 04 | Where do the settings go? |
| 05 | Does it still work in an empty folder, with the rows in another order? |

> [!pause] Before you start
> A chart says "Average daily return: +0.05%". Name two more numbers you would want to see before you believe that it is not luck.

<details class="answer">
<summary>Answer</summary>

How many days there were, and how much the daily returns jump around. With 2,500 days and a typical move of 0.5%, the average is about five times its own error. With 50 days and a typical move of 2%, it could easily be zero.
</details>
