---
id: REF-08.006
title: "Calculus ideas for discrete problems"
level: L6
book: ZTZ
pages: [330, 370]
---

Derivatives, convexity and integrals help even where everything is whole: for finding optima, comparing growth, and estimating sums.

### Translation

| Continuous | Discrete |
|---|---|
| `f'(x)` | `Δf(n) = f(n + 1) − f(n)` |
| `∫ f` | `Σ f` |
| `f' = 0` at the maximum | `Δf` changes its sign |
| `f'' ≥ 0`: convex | `f(n+1) − 2f(n) + f(n−1) ≥ 0` |
| `(x^k)' = k·x^{k−1}` | `Δ(n^{(k)}) = k·n^{(k−1)}` for falling powers |
| `(e^x)' = e^x` | `Δ(2^n) = 2^n` |
| partial integration | `Σ u·Δv = u·v − Σ v(n+1)·Δu` (Abel) |
| `∫ 1/x = ln x` | `Σ 1/n = H_n` |

### Convex: the most useful property

A convex function has no local minimum that is not global. This gives:

- **Ternary search** or binary search on `Δf` ([[SRC-05]]).
- **Greedy:** if each additional unit brings less (concave gain), always take the largest next gain, with a heap.
- **Slope trick, Aliens trick, Minkowski sums** ([[DP-10]]).
- **Jensen:** at a fixed sum, `Σ x_i²` is smallest if all are as equal as possible.

Sums and maxima of convex functions are convex. Minima usually are not.

### Worked example 1: derivative as a guide

Splitting `n` items into blocks of size `s` costs `s + n/s`. Derivative: `1 − n/s² = 0`, so `s = √n`, cost `2√n`. If a block operation costs four times as much: `s + 4n/s`, `s = 2√n`. This is how block sizes are chosen for square root decomposition ([[DS-11]]).

### Worked example 2: Abel's summation

`Σ_{k=1}^{n} k·2^k`. `u = k`, `Δv = 2^k`, `v = 2^k`: `[k·2^k]_1^{n+1} − Σ 2^{k+1}·1 = (n+1)·2^{n+1} − 2 − (2^{n+2} − 4) = (n − 1)·2^{n+1} + 2`. For `n = 3`: `2·16 + 2 = 34 = 2 + 8 + 24` ✓.

### Worked example 3: comparing powers

`e^π` or `π^e`? Compare `π` with `e·ln π`, that is `ln x/x` at `e` and `π`. This function has its maximum at `x = e` (derivative `(1 − ln x)/x²`). So `1/e > ln π/π`, `π > e·ln π`: `e^π` is larger. In programs, large powers are compared the same way: by `b·ln a`, and exactly by whole numbers if they are very close.

For whole numbers: `ln 2/2 = ln 4/4 < ln 3/3`. That is why, for a fixed sum, factors of 3 give the largest product.

### Mean value theorem

Between two places, the slope takes the average value somewhere. Consequences:

- If `|f'| ≤ L`, then `|f(x) − f(y)| ≤ L·|x − y|`. Discrete: if neighbours differ by at most 1, `f` takes **every whole value** between `f(a)` and `f(b)`. This "discrete intermediate value theorem" solves many constructive problems: move a window by one, and the number of ones changes by at most 1.
- `√(n+1) − √n ≈ 1/(2√n)`.

*Example.* A row of 0 and 1 with `2k` ones in `2m` places. There is always a window of length `m` with exactly `k` ones: the first and the last half together have `2k`; so one has at most `k`, the other at least `k`, and in between the number changes by at most 1.

### Series worth knowing

`1/(1−x) = Σ x^n`, `e^x = Σ x^n/n!`, `ln(1+x) = x − x²/2 + x³/3 − …`, `(1+x)^a = Σ C(a, n)·x^n`. As a formal calculation with coefficients: [[ALG-05]] and [[CMB-05.08]].

### Newton's method

`x_{new} = x − f(x)/f'(x)`. For `√a`: `(x + a/x)/2`. From 1 for `a = 2`: 1.5, 1.41667, 1.4142157: the number of right digits doubles in each step. The same idea doubles the number of right coefficients of a power series ([[ALG-05]]).

> [!watch] The optimum is not whole
> If `s = √n` is not whole, test `⌊s⌋` and `⌈s⌉`. For a convex function that is enough, for others it is not.
