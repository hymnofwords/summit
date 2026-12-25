---
id: QT-R09.FRAME
title: "Frame · Computation and discrete search"
level: L2
version: 2
status: numerically_verified
---

You cannot buy 0.37 of a futures contract, and you cannot wait three days for an answer you need at nine o'clock. This topic is about both limits: **whole numbers** and **computing time**.

### The five steps

1. **Vectorised evaluation.** Do the same sum much faster, and prove that it is the same sum.
2. **Work partitioning.** Share work between processors without drowning in the sharing.
3. **Combinatorial objectives.** Why whole numbers make a portfolio problem so much harder.
4. **Enumeration, relaxation and integer optimisation.** Find the true best answer on a small case and measure how far a quick method falls short.
5. **Hardware claims.** What to measure before believing "50 times faster".
