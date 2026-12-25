---
id: QT-E01.FRAME
title: "Counting without bias"
---

A friend offers you a game. Two fair dice are rolled. You win if the total is 7, they win if the total is 12, and anything else is a push. Each of you puts in 1.

"Fair enough," says your friend. "7 is one total and 12 is one total. One result each."

It is not fair at all. There are six ways to make 7 and only one way to make 12. You should take that bet all day.

Your friend counted **names of results**. What matters is the number of **ways each result can happen**, when those ways are equally likely. Almost every probability mistake in a mental pricing question starts here. In A04 you averaged over equal cases. This topic is about making sure the cases really are equal, and then counting them correctly when there are too many to write out.

### The five steps

1. **Outcomes and events.** What exactly can happen, and which of it you care about.
2. **Sum and product rules.** When to add counts and when to multiply.
3. **Permutations and combinations.** Counting when order matters, and when it does not.
4. **Replacement and symmetry.** What changes when you put things back, and a shortcut.
5. **Complements and overlaps.** Counting "at least one" without counting anything twice.

### Can you skip this?

> [!pause] Try it
> A fair coin is tossed 4 times. What is the chance of exactly two heads? Say it before opening.

<details class="answer">
<summary>Answer</summary>

**3/8**. There are 16 equally likely sequences and 6 of them have two heads: HHTT, HTHT, HTTH, THHT, THTH, TTHH.

</details>

If you got that by counting sequences, and you know why "0, 1, 2, 3 or 4 heads, so 1 in 5" is wrong, try the topic check first.
