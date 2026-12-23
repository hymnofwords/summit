Division by 3, with a from -7 to 7.

| a | a / 3 in C++ | a % 3 in C++ | floor | floor mod | ceil |
|---:|---:|---:|---:|---:|---:|
| -7 | -2 | -1 | -3 | 2 | -2 |
| -6 | -2 | 0 | -2 | 0 | -2 |
| -5 | -1 | -2 | -2 | 1 | -1 |
| -4 | -1 | -1 | -2 | 2 | -1 |
| -3 | -1 | 0 | -1 | 0 | -1 |
| -2 | 0 | -2 | -1 | 1 | 0 |
| -1 | 0 | -1 | -1 | 2 | 0 |
| 0 | 0 | 0 | 0 | 0 | 0 |
| 1 | 0 | 1 | 0 | 1 | 1 |
| 2 | 0 | 2 | 0 | 2 | 1 |
| 3 | 1 | 0 | 1 | 0 | 1 |
| 4 | 1 | 1 | 1 | 1 | 2 |
| 5 | 1 | 2 | 1 | 2 | 2 |
| 6 | 2 | 0 | 2 | 0 | 2 |
| 7 | 2 | 1 | 2 | 1 | 3 |

ceil(a / b) equals (a + b - 1) / b for every a in 0..200 and b in 1..30.

Near the top of long long: a = 9223372036854775802, b = 10

| form | value |
|---|---:|
| a / 10 + (a % 10 != 0) | 922337203685477581 |
| (a + 9) / 10 would need a + 9 = 9223372036854775811 | more than the largest long long |

Floor of a square root, checked on small and very large n.

| n | sum of floor(n / i) | blocks needed | 2 * sqrt(n) |
|---:|---:|---:|---:|
| 10 | 27 | 5 | 6 |
| 100 | 482 | 19 | 20 |
| 10000 | 93668 | 199 | 200 |
| 1000000 | 13970034 | 1999 | 2000 |

The block jump matched the plain loop on 300 random n, and nested floors agreed: floor(floor(n / a) / b) == floor(n / (a * b)).
