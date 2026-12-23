| Mistake | Smallest array that breaks it | Question | Wrong tree says | Right answer |
|---|---|---|---:|---:|
| One result for both sides, with the best-run card | {-2, 1, 1, -2} | best(0, 2) | 1 | 2 |
| Build loop running upwards (k = 1 to n - 1) | {0, 0, 0, 1} | sum(0, 3) | 0 | 1 |
| Half-open loop started with r + n instead of r + n + 1 | {1} | sum(0, 0) | 0 | 1 |
