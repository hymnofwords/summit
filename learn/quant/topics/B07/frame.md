---
id: QT-B07.FRAME
title: "Overview: shaping multi-symbol tables without silent row explosions"
level: L0
version: 1
status: numerically_verified
---

Your price table has two rows for AAPL, one for each day. A second table should tell you the sector of each company. By mistake it lists AAPL twice. You join the two tables, and now you have **four** rows for AAPL. Every total is twice as large as it should be, and there was no error message.

NumPy arrays know only positions: item 0, item 1, item 2. Real tables have dates and names, and some rows are missing. **pandas** is made for that. It keeps the labels with the numbers and does in one line what took you twenty in `B04`.

The price is that it decides many things for you, and does not mention them.

| Lesson | What it does without telling you |
|---|---|
| 01 | matches rows by label, not by position |
| 02 | treats a missing price as you tell it to, also when that is wrong |
| 03 | averages two prices that contradict each other |
| 04 | repeats rows when a key is there twice |
| 05 | compares the first MSFT price with the last AAPL price |

> [!pause] Before you start
> You have a table with 1,000 trades and join it with a table of companies. The result has 1,040 rows. Is that possible? Is it right?

<details class="answer">
<summary>Answer</summary>

It is possible, if some companies are listed more than once. It is almost certainly wrong, because looking up a company should not create new trades. The number of rows before and after a join is the first thing to compare.
</details>
