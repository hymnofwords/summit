---
id: QT-B03.FRAME
title: "Overview: choosing containers that protect your data"
level: L0
version: 1
status: numerically_verified
---

Two rows arrive from a broker:

- fill F1: buy 1 at 7.00
- fill F2: buy 1 at 7.00

Is the second one a copy? A program that compares price and size says yes and deletes it. But F1 and F2 are different fills. Two people sold you a share at the same price. The program has just lost one of your shares.

In `B02` you handled one fill at a time. Now there are many, and you have to choose how to store them. The choice decides two things: whether the answer is right, and whether you get it today.

| Lesson | What you store or do | What goes wrong without it |
|---|---|---|
| 01 | text such as names and times | one share under two names |
| 02 | a list, or a fixed record | a "backup" that changes by itself |
| 03 | a dictionary | real trades deleted as copies |
| 04 | sorted rows with a rule for ties | a different result every run |
| 05 | a running sum | hours of waiting for a simple average |

In the lab you clean a small batch of fills by hand and then compare your result with code.

> [!pause] Before you start
> F1 arrives a second time, and now it says: buy 2 at 7.00. Should the program keep the first, keep the second, or do something else?

<details class="answer">
<summary>Answer</summary>

Something else. The same fill cannot be for 1 share and for 2 shares. One of the messages is wrong, and the program cannot know which. It should stop and show both. Lesson 03 does that.
</details>
