---
id: QT-R01.FRAME
title: "Frame · Observations and labels"
level: L2
version: 2
status: numerically_verified
---

Before a model can learn anything, somebody has to decide what one row of the table is and what the right answer for that row was. Mistakes made here stay hidden, because the model trains happily on a wrong answer column.

Three examples of rows that look fine and are not:

- the answer is a five-day return, and it was used for training after two days;
- the same 1% move is called "big" in a calm month and in a crash;
- a daily bar touched both the profit target and the stop, and the row says "profit".

### The five steps

1. **Prediction contract.** For each row, write the decision time, what was known then, the question, and when the answer became known.
2. **Activity-based sampling.** Take rows when the market does something, not each time a clock ticks.
3. **Fixed-horizon labels.** The simplest answer column, and its two weak points.
4. **Three barriers.** Profit target, stop and time limit, with an honest rule for unclear cases.
5. **Side model and meta-label.** Separate "which direction?" from "should I take this trade?".

One rule runs through all of them: **a label may not be used before the time its outcome was known**, and an unclear outcome is recorded as unclear.
