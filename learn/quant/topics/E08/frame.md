---
id: QT-E08.FRAME
title: "Events and Monte Carlo"
---

Orders do not arrive once a second like a metronome. You see a clump, a silence, then three at once. How would you build a pretend market that behaves like that, so you can try your rules on it?

And once you have run it and it says "your order fills 23% of the time", how much of that **23** should you believe? Run it again and you may get 21.

This topic covers both: how to generate events in time, and how to treat a simulation as a measurement with an error bar, not as an oracle.

![Arrivals on a time line, unevenly spaced, with clumps and gaps even though the average rate is constant.](figures/arrivals.svg)

### The five steps

1. **Gaps between arrivals.** The exponential as a clock.
2. **Counts, merging and thinning.** Splitting and joining streams.
3. **Where arrivals fall.** What you know once you know the count.
4. **Seeds and sampling error.** Repeatable runs and honest error bars.
5. **Variance reduction.** More accuracy from the same work.

### Can you skip this?

> [!pause] Try it
> Your simulation used 10,000 paths. You want half the error. How many paths?

<details class="answer">
<summary>Answer</summary>

**40,000.** Error falls with the square root of the number of independent paths.

</details>
