---
id: REF-04.001
title: "Working with O, Θ and Ω"
level: L3
book: CM
pages: [452, 501]
---

Symbols for growth, without constants. The introduction: [[CPX-01]]. Here are the exact meaning and the rules for calculating.

### The symbols

| Symbol | Means, for large `n` | Like |
|---|---|:---:|
| `f = O(g)` | `f(n) ≤ c·g(n)` for one constant `c` | `≤` |
| `f = Ω(g)` | `f(n) ≥ c·g(n)` for one `c > 0` | `≥` |
| `f = Θ(g)` | both | `=` |
| `f = o(g)` | `f(n)/g(n) → 0` | `<` |
| `f = ω(g)` | `f(n)/g(n) → ∞` | `>` |
| `f ~ g` | `f(n)/g(n) → 1` | equal including the constant |

The `=` is really "belongs to" and is read from left to right only. `n = O(n²)` is right, `O(n²) = n` makes no sense.

### Rules

- **Sum:** the largest term wins. `3n² + 5n log n + 100 = Θ(n²)`.
- **Product:** `O(f)·O(g) = O(f·g)`.
- **Constants** disappear, also the base of a logarithm: `log₁₀ n = Θ(log₂ n)`.
- **Not in the exponent:** `2^{2n} = 4^n` is not `O(2^n)`.
- **Two variables stay two:** `O(n + m)`, not `O(n)`.

### Worked example

Show `3n² + 5n = O(n²)` with constants: for `n ≥ 5`, `5n ≤ n²`, so `3n² + 5n ≤ 4n²`. With `c = 4` from `n = 5` on ✓.

Show `n² ≠ O(n)`: from `n² ≤ c·n` it would follow that `n ≤ c` for all large `n`. For `n = c + 1`, that is false.

### An O inside a formula

`H_n = ln n + γ + O(1/n)` means: the error is at most a constant times `1/n`. This says much more than `H_n = O(log n)`. One may calculate with it:

- `ln(1 + x) = x − x²/2 + O(x³)` for small `x`.
- `e^x = 1 + x + O(x²)`.
- `(1 + 1/n)^n = e^{n·ln(1 + 1/n)} = e^{1 − 1/(2n) + O(1/n²)} = e·(1 − 1/(2n) + O(1/n²))`.

Test for `n = 100`: exactly 2.70481, by the formula `2.71828·0.995 = 2.70469` ✓.

### Best, worst and average case

`O` is not "worst case". The three cases are **which** running time is meant, `O` and `Ω` are **how** it is bounded. Insertion sort: best case `Θ(n)`, worst case `Θ(n²)`. "Its running time is `O(n²)`" is right for all inputs, "is `Θ(n²)`" is not.

> [!watch] An induction with a hidden constant
> "`T(n) = T(n − 1) + n`. Claim `T(n) = O(n)`. Step: `T(n) = O(n − 1) + n = O(n)`." Wrong: the constant grows in each step. With a fixed `c`: `c(n − 1) + n ≤ c·n` would need `n ≤ c`.

> [!watch] Adding `n` times an `O(1)`
> `Σ_{i=1}^{n} O(1) = O(n)`, not `O(1)`. "A constant number of terms" is needed for the sum rule.
