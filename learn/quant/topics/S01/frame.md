---
id: QT-S01.FRAME
title: "Data contracts and storage"
version: 2
---

A broker sends you two fills. Their IDs are 9007199254740992 and 9007199254740993. Your web page reads the IDs as ordinary numbers, and both turn into 9007199254740992. The program sees the same ID twice, decides the second fill is a repeat, and throws it away.

Nothing crashed. You now own shares that your records do not show.

Data lives longer than the program that wrote it. A **contract** says what each field means, so that a program written next year still reads today's records correctly, or refuses them out loud.

### The five steps

1. **Targets.** What must never be lost, and what may be late.
2. **Shapes.** Store each fact once, in a form that fits the questions.
3. **Storage.** Why one question takes a moment and another takes minutes.
4. **Change.** Add a field without breaking old records or old programs.
5. **Rebuilds.** Convert everything, and prove that nothing moved.

### Can you skip this?

> [!pause] Try it
> A fill arrives with a field your program has never seen: contract size 100. The program skips fields it does not know, as many programs do. The fill is 2 contracts at 5.00. What does your program think you spent, and what did you spend?

<details class="answer">
<summary>Answer</summary>

It thinks 2 × 5.00 = **10**. You spent 2 × 100 × 5.00 = **1,000**. No error appears anywhere.

</details>
