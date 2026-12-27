---
id: QT-S10.FRAME
title: "An order book in C++"
version: 1
---

"Write an order book." This is one of the most frequent tasks in interviews for quant developers, and the heart of every exchange and every fast strategy. In 45 minutes you can write something that works. Whether you can also say *why* it is right, and what limits its speed, separates the candidates.

You know the rules from P01: best price first, at the same price the oldest first, a trade happens at the price of the *waiting* order. Here you build it twice. Once so simple that you can check it by looking. Once fast. Then you let a million random messages decide whether both do the same.

### The five steps

1. **What the book must do.** The questions before the first line of code.
2. **The simple version.** Containers of the standard library, 60 lines.
3. **The fast version.** Arrays, indices and no memory requests.
4. **Proof by comparison.** Planted errors, and how fast they are found.
5. **Timing, and the interview.** What you measure, and what you say.

The code is in `lab/book.hpp` (both books) and `lab/book.cpp` (tests, comparison, timing).

### Can you skip this?

> [!pause] Try it
> 45% of the messages are cancels, most of them close to the best price. Your book stores each price level as a `std::vector` of orders. What is slow?

<details class="answer">
<summary>Answer</summary>

First finding the order (search through all levels), then removing it from the middle: everything behind moves up. You need a direct way from the id to the place, and a list from which one can remove without moving.

</details>
