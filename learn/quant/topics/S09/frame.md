---
id: QT-S09.FRAME
title: "Threads, queues and binary messages"
version: 1
---

Two threads each count to a million, on the same counter. The result should be 2,000,000. We obtained 1,736,641, and in the next run 1,538,510. The program contains no typing error. It has a *race*.

A trading system has at least two things to do at once: receive messages and decide. If one waits for the other, prices get old. If both touch the same data, they get wrong. This topic shows how to do both correctly.

### The five steps

1. **Races and locks.** Why updates vanish, and the simple cure.
2. **Atomic values and memory order.** What another thread sees, and when.
3. **A queue between two threads.** One writes, one reads, nobody waits.
4. **Reading binary messages.** Bytes from the network, gaps and repeats.
5. **Making threads repeatable.** How to test something that runs differently each time.

All programs are in `lab/threads.cpp`. Your numbers for the lost updates will be different each time. That is precisely the point.

### Can you skip this?

> [!pause] Try it
> Thread A writes `price = 101;` and then `ready = true;`. Thread B waits until `ready` is true and then reads `price`. Both are ordinary variables. Can B see the old price?

<details class="answer">
<summary>Answer</summary>

**Yes.** Compiler and processor may exchange the order, and B need not even ever see the change of `ready`. It is a data race, so the behaviour is undefined. If you know the cure (`release` and `acquire`), go to lesson 3.

</details>
