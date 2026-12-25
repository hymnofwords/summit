---
id: QT-B04.FRAME
title: "Overview: never let a parser quietly drop your history"
level: L0
version: 1
status: numerically_verified
---

A vendor sends you a file with 100 trades. Your script reads it, prints nothing, and gives you 97.

What happened to the other three? They may have been empty lines. They may have been the three worst days of the year. You cannot tell, and your backtest will not tell you either.

This topic has one rule, and every lesson serves it:

**rows in the file = rows accepted + rows rejected**

A rejected row is not a problem, as long as you can see it, with its line number and a reason. A row that vanishes is.

| Lesson | What can go wrong |
|---|---|
| 01 | a comma inside a company name moves every value one column |
| 02 | a time stamp has the right shape and is still impossible |
| 03 | the vendor gives a column a new name |
| 04 | page 2 of the download fails |
| 05 | you improve your code, and old and new results no longer match |

> [!pause] Before you start
> A script returns 97 good rows and a list of 2 rejected ones. The file had 100. What do you do?

<details class="answer">
<summary>Answer</summary>

Stop and look for the last row. 97 + 2 = 99, so one row left the program without being accepted or rejected. Until you know why, you cannot say how many others will do the same tomorrow.
</details>
