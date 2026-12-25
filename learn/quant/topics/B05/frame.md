---
id: QT-B05.FRAME
title: "Overview: storing orders and fills so crashes cannot corrupt them"
level: L0
version: 1
status: numerically_verified
---

You sent two orders for 5 shares each. The first one is filled for 2. The second one has no fills yet. How many shares can still be bought in your name?

It is 3 + 5 = 8. But one of the most common ways to ask a database gives 3. It leaves out the order without fills, although that order is live and can be filled at any moment.

So far your data came in files. A file is fine for handing over a finished table. It is a poor place for something that changes all day. Two programs that write to it at the same time destroy each other's work, and a crash halfway leaves half a file.

A database is made for this. You will use **SQLite**. It keeps everything in one file on your computer, it comes with Python, and there is no server to set up.

| Lesson | The question |
|---|---|
| 01 | How do you store a trade so that nobody changes it by accident? |
| 02 | Which facts belong in which table? |
| 03 | How do you get the open quantity, also for orders without fills? |
| 04 | Why is a search slow, and how do you make it fast? |
| 05 | What if the program stops in the middle of an import? |

> [!pause] Before you start
> An import of 50 fills stops after 25. You run it again from the start. What could go wrong?

<details class="answer">
<summary>Answer</summary>

The first 25 are already stored. The second run either stores them twice, so you seem to own shares that you do not have, or it stops at the first one because the ID exists. In both cases you cannot simply try again. Lesson 05 shows how to make trying again safe.
</details>
