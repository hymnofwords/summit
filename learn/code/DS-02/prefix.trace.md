| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| a[i] | 2 | 5 | 1 | 7 | 3 | 4 | 6 | 2 | – |
| P[i] | 0 | 2 | 7 | 8 | 15 | 18 | 22 | 28 | 30 |

| range | by loop | by prefix |
|---|---:|---:|
| [0, 8) | 30 | 30 - 0 = 30 |
| [3, 7) | 20 | 28 - 8 = 20 |
| [2, 3) | 1 | 8 - 7 = 1 |
| [5, 5) | 0 | 18 - 18 = 0 |
| [0, 1) | 2 | 2 - 0 = 2 |

Range sums matched a loop on every range of 1000 random arrays.

Array 2 1 3 0 0 3 1 2: total 12, split points where both sides are equal: 3 4 5

| range | xor by loop | xor by prefix |
|---|---:|---:|
| [0, 7) | 2 | 2 ^ 0 = 2 |
| [1, 4) | 6 | 3 ^ 5 = 6 |
| [4, 6) | 0 | 3 ^ 3 = 0 |
| [2, 3) | 12 | 0 ^ 12 = 12 |

200000 values of 10^9 give a prefix total of 200000000000000, which needs long long (int tops out at 2147483647).
