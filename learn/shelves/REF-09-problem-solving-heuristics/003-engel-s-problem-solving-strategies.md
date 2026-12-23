---
id: REF-09.003
title: "Engel: strategies for problem solving"
level: L4
book: ENG
pages: [15, 98]
---

Arthur Engel's *Problem-Solving Strategies* sorts olympiad problems by the idea that solves them. This card gives for each strategy the sign to watch for and a short example. The lessons: [[ADH-06]], [[ADH-08]] and [[MTH-04]].

### The strategies

| Chapter | Idea | Sign in the statement |
|---|---|---|
| **Invariance** | A quantity stays the same (or only falls). | "The following step is repeated. Can … be reached?" |
| **Colouring** | Colour the board so that each piece covers a fixed number of each colour. | Tiling, knights, "can it be covered?" |
| **Extremal** | Take the largest, smallest, or best object. | "Show that there is …" |
| **Box principle** | More things than boxes. | "Among any `n + 1` …" |
| **Enumerative combinatorics** | Bijections, recurrences, inclusion and exclusion. | "How many …" |
| **Number theory** | Divisibility, remainders, sizes. | Whole-number equations |
| **Inequalities** | Squares, means, convexity. | "Show ≥", largest and smallest |
| **Induction** | From `n` to `n + 1`, also from smaller parts. | "For all `n`" |
| **Sequences** | Fixed point, matrix, limits. | `a_{n+1} = …` |
| **Polynomials** | Roots and coefficients. | Symmetric expressions |
| **Functional equations** | Insert clever values. | "Find all functions" |
| **Geometry** | Vectors, transformations, complex numbers. | Figures |
| **Games** | Losing positions, copying, strategy stealing. | "Who wins?" |

**Further strategies** (last chapter): descent (from a solution to a smaller one), working backwards, conjugate numbers, equations with functions and with floors.

### Worked example 1: invariance

The numbers 1, 2, …, 2n stand on a board, `n` odd. Repeatedly, two numbers `a, b` are replaced by `|a − b|`. Show that an odd number is left at the end.

`|a − b|` has the same parity as `a + b`. So the parity of the total sum never changes. At the beginning it is `n(2n + 1)`: odd, as both factors are odd ✓.

### Worked example 2: colouring

An 8 × 8 board without two opposite corners: can it be covered with 31 dominoes? Each domino covers one white and one black square. The two corners have the same colour, so 32 and 30 are left: impossible.

*A stronger colouring:* a 10 × 10 board with pieces of 1 × 4. Colour by `(i + j) mod 4`: each piece covers every colour once, so each colour would have to appear 25 times. But the colours appear 25, 26, 25, 24 times. Impossible.

### Worked example 3: conjugate numbers and floors

Which digit stands directly before the point in `(3 + √5)^20`? With `b = 3 − √5 ≈ 0.76`, `a_n = (3 + √5)^n + b^n` is whole: `a_n = 6a_{n−1} − 4a_{n−2}`, `a_0 = 2`, `a_1 = 6`. So `⌊(3 + √5)^n⌋ = a_n − 1`, since `0 < b^n < 1`. Now only `a_20 mod 10` is needed: 2, 6, 8, 4, 2, 6, 8, 4, …: period 4. `a_20 ≡ 2`, so the digit is 1.

### Worked example 4: descent

`x² + y² = 3z²` has no solution in positive whole numbers. Modulo 3, squares are 0 or 1, so both `x` and `y` must be divisible by 3. Then `9 | 3z²`, so `3 | z`. Divide all by 3: a smaller solution. This would go on for ever: impossible.

> [!pause] Quick check
> "In each step, one may recolour a row or a column of a board completely (invert). Can a board with exactly one black square become white?" Which invariant?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Look at a 2 × 2 part that contains the square: each step changes 0 or 2 of its squares. So the parity of its black squares stays odd: no. (From 2 × 2 on.)
>
> </details>

> [!watch] An invariant is no guarantee
> It shows only what is impossible. "The parity fits, so it works" needs a construction.
