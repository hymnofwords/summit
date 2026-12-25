---
id: QT-D02.FRAME
title: "Approximation and roots"
---

A bond is offered to you at 95. It pays 4 a year for three years, then 100 back. **What rate of return is that?**

You can work out the price from any rate you like (A06). Going backwards is the problem: no rearranging gives you the rate from the price. So you **search** for it, and then you have to answer a harder question: *how do I know the number I stopped at is right?*

![A falling price curve crossed by a flat line at the quoted price of 95.](figures/root.svg)

Traders do this all day: bond yields, implied volatility, break-even sizes. Behind each one is a curve, a target, and a search.

### The five steps

1. **Extrema and curvature.** Where is a result highest or lowest, and which way does the curve bend?
2. **Mean value reasoning.** Turn facts about the slope into guarantees about the result.
3. **Taylor approximation.** Replace a hard function by a simple one, and know the error.
4. **Brackets, bisection and Newton.** Two ways to search, with opposite strengths.
5. **Scale and termination.** When to stop, and what you may claim when you do.

You need D01: the derivative, straight-line estimates and continuity.

### Can you skip this?

> [!pause] Try it
> A program searches for a root. Its last two guesses differ by only 0.0000001. Is the latest guess close to a root?

<details class="answer">
<summary>Answer</summary>

**You cannot tell.** A tiny step says the search has slowed down, not that it has arrived. It could be crawling, or closing in on a jump where no root exists. You need to check something else as well. Lesson 5 shows what.

</details>
