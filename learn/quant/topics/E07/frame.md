---
id: QT-E07.FRAME
title: "Markov processes and games"
---

You have 2 chips. Each round you win one or lose one. You stop when you reach 4 or have none. With a fair coin you reach 4 half the time.

Now tilt the coin very slightly: 45% to win each round. What happens to your chance? Most people say "45%". It falls to about **40%**. Make the target 20 chips starting from 10, and it falls to about **12%**.

A small disadvantage, repeated, is brutal. To see why, we need a way to reason about things that move from **state** to state: your bankroll, the width of a spread, your place in a queue, the regime of a market.

![Five states from 0 to 4 chips. Each middle state moves right with probability p and left with 1 minus p. States 0 and 4 keep you.](figures/ruin.svg)

### The five steps

1. **States and transition matrices.** Writing the rules down.
2. **Several steps ahead.** Multiplying the rules.
3. **Absorption, hitting and return times.** Where you end up, and when.
4. **Long-run shares.** What a chain settles into.
5. **Stopping decisions.** When to take what you have.

### The one idea

A process is **Markov** if, given where it is **now**, the past adds nothing about where it goes next.
