---
id: QT-M04.FRAME
title: "Numerical pricing engines"
---

A right to buy a share for 100 in one year, share at 100, rate 5%, volatility 20%. In this simple case a formula gives **10.4506**.

Change the contract a little (let it be used early, or depend on the average price) and the formula is gone. Then you need an **engine**: a tree, a simulation or a grid. Each returns a number with many decimal places whether or not it is right.

So the skill is not only running them. It is knowing **how wrong** each can be, and checking one against another. The case with a known answer is your test bench.

![Three engines, tree, simulation and grid, all checked against the same known value.](figures/engines.svg)

### The five steps

1. **Lattice convergence.** Trees, and why they wobble.
2. **Monte Carlo error.** A price with error bars.
3. **Variance reduction.** More accuracy for the same work.
4. **Finite differences.** Grids, edges and blow-ups.
5. **Calibration objectives.** Choosing parameters to match prices.
