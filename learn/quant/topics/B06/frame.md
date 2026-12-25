---
id: QT-B06.FRAME
title: "Overview: fast arrays without quiet numerical traps"
level: L0
version: 1
status: numerically_verified
---

You have 5 closing prices: 100, 102, 101, 105, 105. How many daily returns are there?

Four. The first day has no day before it. Yet one common way to write this in Python returns five numbers. It uses the **last** price as the day before the first. Your first return is then calculated from the future, and nothing tells you.

In `B03` you worked with lists and loops. For ten years of prices on 500 shares, that is slow. **NumPy** stores the numbers side by side in an **array** and calculates on all of them at once. It is often tens of times faster. It also trusts you more than a list does.

| Lesson | What NumPy does without a warning |
|---|---|
| 01 | turns a sum that is too large into a negative number |
| 02 | makes 9 results out of two rows of 3 |
| 03 | changes your original when you change a piece of it |
| 04 | gives a variance of zero for numbers that differ |
| 05 | means something else than the book you copy from |

> [!pause] Before you start
> You calculate daily returns for one year of 252 prices and get an array of 252. What do you check first?

<details class="answer">
<summary>Answer</summary>

The first value. There can be only 251 returns, so one of them was invented. It may be an empty value put there on purpose, which is fine. Or it was calculated from the last price, and then it is wrong. A count that is off by one is the cheapest warning you will ever get.
</details>
