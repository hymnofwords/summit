---
id: REF-10.002
title: "Calculating with numbers: eleven problems from equations to Fourier"
level: L6
book: ADM
pages: [478, 517]
---

Numerical problems look like school mathematics. The traps are rounding, overflow, and methods that are correct but far too slow.

> [!picture] Weighing with an old scale
> The method may be right and the result still wrong.
>
> | Old scale | Numerical work |
> |---|---|
> | It rounds to 5 grams | `double` keeps about 16 digits |
> | Weighing a letter as "lorry with letter minus lorry" | Subtracting two nearly equal numbers |
> | Counting coins instead of weighing them | Calculating with integers modulo a prime |

**Linear equations.** *Ask first:* exact or approximate? Modulo a prime? Mostly zeros? *Known:* Gaussian elimination in `O(n³)`. With `double`, always choose the largest pivot. Modulo 2, use bit rows. *See* [[ALG-06.01]], [[ALG-06.02]].

**Bandwidth reduction.** Number the vertices so that every edge joins numbers close together. Then a system of equations with many zeros stays quick to solve. *Known:* hard to do best; numbering by BFS from a vertex at the edge of the graph is a good rule of thumb. On a grid of `r × c` with `r ≤ c`, numbering along the short side gives bandwidth `r`, and elimination costs about `n·r²` instead of `n³`.

**Matrix multiplication.** *Known:* three loops in the order `i, k, j` for good use of the cache. Strassen needs 7 instead of 8 products of half size, so `O(n^2.81)`; it pays off only for large matrices. *See* [[ALG-01.01]], [[LNG-20.01]].

**Determinants and permanents.** The determinant follows from elimination in `O(n³)`. The permanent has the same sum without signs, and no fast method is known: `O(2ⁿ·n)`. It counts perfect matchings in bipartite graphs. *See* [[ALG-06.03]], [[DP-04.04]].

**Optimising a function.** *Ask first:* does it have a single valley? *Known:* ternary search for one valley. With many valleys, only random starts and simulated annealing help, without a guarantee. *See* [[SRC-08.02]].

**Linear programming.** Maximise a linear function under linear inequalities. The simplex method walks from corner to corner. In contests look for the special case first: flow, shortest paths (difference constraints), or two variables (half-planes). *See* [[GR-12.07]], [[GEO-03.01]].

**Random numbers.** Use `mt19937` with a seed from the clock, never `rand()`. *See* [[LNG-19.09]], [[PRB-03.06]].

**Primes and factors.** Test by trial division up to `10¹²`, by Miller–Rabin beyond. Factor with Pollard's rho. *See* [[MTH-01.04]], [[NT-07.01]], [[NT-07.02]].

**Big numbers.** *Ask first:* do you need the number, or only its remainder? *Known:* digits in blocks of `10⁹`; Karatsuba or FFT for long products. *See* [[ALG-02.01]], [[ALG-02.03]].

**Knapsack.** *Ask first:* what is small: the number of items, the capacity, or the values? Each answer leads to a different table. *See* [[DP-02.01]], [[CPX-03.06]].

**Discrete Fourier transform.** Whenever all pairs `i + j` are to be added up, think of convolution. *See* [[ALG-04.02]], [[ALG-04.06]].

### Example: a sum that eats its own digits

`(10¹⁶ + 1) − 10¹⁶` is 1. In `double` you get 0, because `10¹⁶ + 1` has 17 digits and is rounded to `10¹⁶`. In `long long` you get 1. The lesson: do subtractions of large numbers in integers, or rearrange the formula. For example `√(x + 1) − √x` is better computed as `1 / (√(x + 1) + √x)`.

> [!watch] Solving equations modulo p with double
> The solution looks fine for `n = 3` and is noise for `n = 50`. Modulo a prime you divide by multiplying with the inverse ([[NT-03.05]]).
