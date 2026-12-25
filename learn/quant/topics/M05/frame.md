---
id: QT-M05.FRAME
title: "Optimal stopping and control"
---

You may roll a die up to three times. After each roll you either **keep** that number as your winnings or throw it away and roll again. The third roll you must keep.

You roll a 4 first. Keep it?

Most people do. You should not. What matters is not whether 4 is good in general, but whether it beats **what you can expect if you carry on**. To know that, you have to solve the last decision first, then the one before it.

Selling a large holding over a day is the same kind of problem. Each moment you choose how much to do now, knowing you will choose again later.

![Work backwards from the last decision to the first.](figures/back.svg)

### The five steps

1. **State, action, reward.** Writing the problem down.
2. **Bellman recursion.** Solving from the end.
3. **Stopping.** Take it now or continue.
4. **Generators.** The rate of change of a value.
5. **HJB and verification.** The continuous version, and checking it.
