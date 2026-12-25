---
id: QT-B01.FRAME
title: "First program"
---

In A02 you turned a price and a quantity into cash by hand. That is fine once. It is not fine for 300 orders a day, and it is easy to slip on the three hundredth.

A **program** is a list of instructions that a computer carries out exactly, as many times as you ask. In this topic you write your first one. It asks for a quantity and a price and prints what the order is worth.

The program is tiny on purpose. The real skill is knowing what happens between pressing Enter and seeing the answer, so that you can trust the number.

![Two typed inputs go into a script, and the script prints one order value.](figures/plan.svg)

You do not need to have programmed before, and Python does not need to be installed yet.

### The five steps

1. **Files and interpreter.** What a program is made of and how to run one.
2. **Values and names.** How a program remembers things.
3. **Expressions and types.** Why `"3" + "4"` is not `7`.
4. **Tracebacks and the debugger.** Reading errors and looking inside a running program.
5. **Script, shell and notebook state.** Why code can work for you and fail for everyone else.

### Can you skip this?

> [!pause] Try it without running anything
> What does this print when the user types `6` and then `2`?

```python
a = input("First: ")
b = input("Second: ")
print(a + b)
```

<details class="answer">
<summary>Answer</summary>

It prints `62`. `input` always hands back text, and `+` between two pieces of text joins them.

</details>

If you knew that, and you can also say why a notebook cell may give a result that a fresh run cannot, go straight to the topic check. Otherwise start with lesson 1.
