---
id: REF-08.001
title: "Inequalities"
level: L6
book: ENG
pages: [175, 218]
---

The most important inequalities with the idea behind each. The lesson with proofs: [[MTH-04.06]]. In contests, they help to prove an upper or lower limit for a greedy method or a construction.

### Overview (all numbers positive where roots or quotients appear)

| Name | Statement | Equal when |
|---|---|---|
| squares | `(a − b)² ≥ 0`, so `a² + b² ≥ 2ab` | `a = b` |
| AM–GM | `(a_1 + … + a_n)/n ≥ (a_1·…·a_n)^{1/n}` | all equal |
| Cauchy–Schwarz | `(Σ a_i·b_i)² ≤ Σ a_i²·Σ b_i²` | proportional |
| in Engel's form | `Σ x_i²/y_i ≥ (Σ x_i)²/Σ y_i` | `x_i/y_i` equal |
| rearrangement | `Σ a_i·b_{σ(i)}` is largest for the same order, smallest for the opposite one | |
| Chebyshev | same order: `n·Σ a_i·b_i ≥ Σ a_i·Σ b_i` | one row constant |
| Jensen | `f` convex: `f(mean) ≤ mean of the f` | all equal |
| triangle | `\|a + b\| ≤ \|a\| + \|b\|` | same direction |
| Bernoulli | `(1 + x)^n ≥ 1 + n·x` for `x ≥ −1` | `x = 0` or `n = 1` |

**Means:** `min ≤ HM ≤ GM ≤ AM ≤ QM ≤ max`. For 2 and 8: 3.2, 4, 5, 5.83.

### Proof ideas

- **AM–GM by moving:** if not all are equal, one lies below and one above the mean `m`. Replace them by `m` and `a + b − m`. The sum stays, the product grows. After at most `n − 1` steps, all are equal.
- **Cauchy–Schwarz:** `Σ (a_i·t + b_i)² ≥ 0` for all `t`. A quadratic function without two zeros has a discriminant of at most 0.
- **Rearrangement:** if a larger one stands before a smaller one, exchange them: `(a_2 − a_1)(b_2 − b_1) ≥ 0`. That is the exchange argument for greedy methods.
- **Jensen:** the string between two points of a convex curve lies above it.

### Worked example 1: rearrangement

`a = 1, 2, 3`, `b = 4, 5, 6`. Same order: `4 + 10 + 18 = 32`. Opposite: `6 + 10 + 12 = 28`. Every other order lies between them. In contests: "minimise the sum of products": sort one up, one down.

### Worked example 2: Engel's form

Show `a/(b + c) + b/(c + a) + c/(a + b) ≥ 3/2` (Nesbitt).

`a/(b + c) = a²/(ab + ac)`. By Engel's form, the sum is at least `(a + b + c)²/(2(ab + bc + ca))`. And `(a + b + c)² ≥ 3(ab + bc + ca)`, since the difference is half of `(a−b)² + (b−c)² + (c−a)²`. Together `≥ 3/2` ✓.

### Worked example 3: an optimum

The sum of 10 numbers is 100. The largest product? By AM–GM, all equal to 10: 10^10. With **whole** numbers and any number of them, one takes threes: for the sum 10: `3·3·4 = 36`.

### Strategies

1. Guess when equality holds. Every step must be sharp there.
2. Homogeneous? Then one may set `a + b + c = 1`.
3. Substitute: for the sides of a triangle, `a = x + y`, `b = y + z`, `c = z + x`.
4. Test with extreme values: one towards 0, two equal.
5. Fix all but one variable: is the expression linear or convex in it? Then the maximum is at the border.

> [!watch] AM–GM with a sum that is not constant
> `x + 1/x² ≥ 2·√(1/x)` is right but useless, since the right side still contains `x`. Split so that the product is constant: `x/2 + x/2 + 1/x² ≥ 3·(1/4)^{1/3}`.
