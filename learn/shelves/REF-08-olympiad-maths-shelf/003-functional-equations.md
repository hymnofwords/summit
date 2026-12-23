---
id: REF-08.003
title: "Functional equations"
level: L7
book: ENG
pages: [266, 290]
---

A function is unknown, and an equation holds for all `x, y`. Such problems train a skill that is also used for constructive and interactive tasks: **inserting clever values**.

### Tools

1. **Insert simple values:** 0, 1, `x = y`, `y = −x`.
2. **Insert so that terms cancel.**
3. **Is `f` injective?** From `f(a) = f(b)` derive `a = b`. Then `f(…) = f(…)` allows removing `f`.
4. **Is it surjective?** Then there is an `a` with `f(a) = 0`.
5. **Symmetry:** if the left side is symmetric in `x` and `y`, the right side must be as well.
6. **Fixed points:** what follows from `f(a) = a`?
7. **Iterate:** `f(f(x))` calculated in two ways.
8. **Guess the solution** (`x`, `c·x`, `x²`, `c^x`), and look at the difference `g = f − guess`.
9. **From whole numbers to fractions to real numbers**, the last step only with continuity or monotony.
10. **Always check** that the function found really fulfils the equation.

### Cauchy's four

| Equation | Solutions (continuous) |
|---|---|
| `f(x + y) = f(x) + f(y)` | `c·x` |
| `f(x + y) = f(x)·f(y)` | `c^x` or 0 |
| `f(x·y) = f(x) + f(y)`, `x, y > 0` | `c·ln x` |
| `f(x·y) = f(x)·f(y)`, `x, y > 0` | `x^c` or 0 |

*The first one.* `f(0) = 0`, `f(n) = n·f(1)` by induction, `f(−x) = −f(x)`. `n·f(m/n) = f(m) = m·f(1)`, so `f(q) = q·f(1)` for all fractions. By continuity for all real numbers.

### Worked example 1

`f: ℝ → ℝ`, `f(x + y) + f(x − y) = 2f(x) + 2f(y)`. `x = y = 0`: `f(0) = 0`. `x = y`: `f(2x) = 4f(x)`. `x = 0`: `f(−y) = f(y)`. By induction `f(nx) = n²·f(x)`. Continuous solutions: `f(x) = c·x²`. Check: `(x+y)² + (x−y)² = 2x² + 2y²` ✓.

### Worked example 2, on natural numbers

`f: ℕ → ℕ` strictly rising, `f(2) = 2`, `f(m·n) = f(m)·f(n)` for coprime `m, n`. Show `f(n) = n`.

`f(1) = 1`. Let `f(3) = a > 2`. `f(6) = 2a`, so `f(5) ≤ 2a − 1`, `f(10) ≤ 4a − 2`, `f(9) ≤ 4a − 3`, `f(18) ≤ 8a − 6`, `f(15) ≤ 8a − 9`. But `f(15) = a·f(5) ≥ a(a + 2)`. So `a² + 2a ≤ 8a − 9`, `(a − 3)² ≤ 0`, `a = 3`. Between two fixed places, a strictly rising function has no freedom. From 3 to 5·2 = 10 and so on without end ✓.

### Discrete cousins

- `f(n) = f(⌊n/2⌋) + (n mod 2)`: the number of ones. Writing out small values reveals the binary form.
- **Josephus:** `J(1) = 1`, `J(2n) = 2J(n) − 1`, `J(2n + 1) = 2J(n) + 1`: move the first binary digit to the end. `J(13)`: `1101₂ → 1011₂ = 11` ✓.
- `f(f(n)) = n + 2`-like equations on whole numbers: divide the numbers into chains and pair the chains.

### Use in contests

In **interactive** problems with an unknown function (XOR with a secret, a hidden linear map, a hidden polynomial), the questions are exactly "inserting clever values": 0, unit vectors, `x` and `x + d` ([[ADH-13]]).

> [!watch] "For all" and "there is" mixed up
> From `f(x)² = x²` for all `x`, it does **not** follow that `f(x) = x` everywhere or `f(x) = −x` everywhere. The sign can differ from place to place.
