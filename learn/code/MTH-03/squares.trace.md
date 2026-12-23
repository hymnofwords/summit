| n | sum of i | sum of i^2 | sum of i^3 | (sum of i)^2 |
|---:|---:|---:|---:|---:|
| 1 | 1 | 1 | 1 | 1 |
| 2 | 3 | 5 | 9 | 9 |
| 3 | 6 | 14 | 36 | 36 |
| 4 | 10 | 30 | 100 | 100 |
| 5 | 15 | 55 | 225 | 225 |
| 10 | 55 | 385 | 3025 | 3025 |
| 100 | 5050 | 338350 | 25502500 | 25502500 |

The closed forms matched the loops for every n up to 2000.

| quantity | value |
|---|---:|
| largest n for which the sum of squares fits in long long | 3024616 |
| first n where n(n+1)(2n+1) overflows long long | 1664511 |
| naive formula at that n | -1537226305247058346 |
| correct value | 1537231040371200256 |

| l | r | sum of squares from l to r |
|---:|---:|---:|
| 1 | 3 | 14 |
| 4 | 6 | 77 |
| 10 | 10 | 100 |
| 1 | 2000000 | 2666668666667000000 |

| n | pairs i < j | triples i < j < k |
|---:|---:|---:|
| 3 | 3 | 1 |
| 4 | 6 | 4 |
| 5 | 10 | 10 |
| 10 | 45 | 120 |
| 100 | 4950 | 161700 |

A pyramid of layers 1x1, 2x2, ..., 10x10 holds 385 blocks.
