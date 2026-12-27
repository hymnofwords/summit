---
id: QT-S07.FRAME
title: "C++ for people who know Python"
version: 1
---

Your Python program works. It reads trades, keeps positions and prints a report. Then somebody asks for the same thing on twenty million messages, and it takes eleven minutes. Or you read a job advert: "strong C++ required".

This topic starts the **optional C++ track** (S07 to S10). Nothing else in the course depends on it. Take it if you aim at a developer role, at electronic trading, or at an options desk with its own pricing library. If you want to be a researcher or a trader, Python with NumPy carries you a long way, and you may skip these four topics.

C++ gives you control over three things that Python hides: how wide a number is, when a thing is copied, and when it dies. That control is the source of the speed, and of almost every error.

### The five steps

1. **Compiling, types and overflow.** What happens before the program runs, and what happens to an integer that grows too large.
2. **Copies, references and pointers.** Why your function changed nothing.
3. **Lifetimes and ownership.** Who cleans up, even when something goes wrong halfway.
4. **Classes that keep a promise.** Data that nobody can bring into a wrong state.
5. **The standard library and a trade report.** The whole program, with bad rows counted.

### What you need

A compiler. On Windows: MSYS2 with `g++`. On Linux: the package `g++`. On a Mac: the Xcode command line tools. All programs of this track are in the folder `lab` of each topic, and each one tests itself.

### Can you skip this?

> [!pause] Try it
> What does this print, and why? `std::vector<int> v; std::cout << v.size() - 1;`

<details class="answer">
<summary>Answer</summary>

`18446744073709551615`. The size is an *unsigned* number. It has no −1, so it starts again from the top. If you knew this, and also know what `std::unique_ptr` is for, start with S08.

</details>
