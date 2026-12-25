---
id: QT-B02.FRAME
title: "Overview: turning rules into reliable code"
level: L0
version: 1
status: numerically_verified
---

You buy 2 shares at 7.00 and pay a fee of 1.00. Your cash changes by −15.00 and your shares by +2. On paper you did that in `A01`.

Now imagine 5,000 of those rows. You need code, and code has a bad habit: it can finish without any complaint and still be wrong.

- Somebody typed `BYU`. The program does not know the word, so it sells.
- A price is missing. The program puts in 0, and the report shows a loss that never happened.
- A function shows its answer on the screen but does not hand it back. The next step gets nothing.

In this topic you write small Python functions that do the sums from `A01` and `A03`, and that **stop and complain** when the input makes no sense.

| Lesson | The question it answers |
|---|---|
| 01 | How does code choose between buy and sell, and what does it do with a third word? |
| 02 | How does a function give its answer to the rest of the program? |
| 03 | How do you follow cash, shares and wealth over many fills, and check every step? |
| 04 | What should happen when a value is missing or a sum cannot be done? |
| 05 | How do you test a function without repeating its own mistake? |

One rule about numbers holds for the whole topic. The code counts in hundredths, as whole numbers: 700 means 7.00. Whole numbers add up exactly, so if an answer is off, the logic is wrong and not the rounding.

> [!pause] Before you start
> You sell those 2 shares again at 7.00 and pay the fee of 1.00 once more. What did the whole round trip do to your cash and your shares?

<details class="answer">
<summary>Answer</summary>

The sale brings in 14.00 − 1.00 = 13.00. Together with the −15.00 from the buy, cash is down 2.00. Shares are back at 0. You paid two fees and nothing else changed.
</details>
