| n | factorisation | divisors | sum of divisors |
|---:|---|---:|---:|
| 1 | 1 | 1 | 1 |
| 12 | 2^2 x 3 | 6 | 28 |
| 84 | 2^2 x 3 x 7 | 12 | 224 |
| 360 | 2^3 x 3^2 x 5 | 24 | 1170 |
| 97 | 97 | 2 | 98 |
| 1000000007 | 1000000007 | 2 | 1000000008 |
| 999999999989 | 999999999989 | 2 | 999999999990 |
| 720720 | 2^4 x 3^2 x 5 x 7 x 11 x 13 | 240 | 3249792 |

The formulas matched plain counting for every n up to 5000.

The divisor sieve and the smallest-prime-factor method agreed with the formula for every n up to 20000.

Numbers up to 100, grouped by how many divisors they have.

| divisors | how many numbers | the first few |
|---:|---:|---|
| 1 | 1 | 1 |
| 2 | 25 | 2, 3, 5, 7, 11, 13, ... |
| 3 | 4 | 4, 9, 25, 49 |
| 4 | 32 | 6, 8, 10, 14, 15, 21, ... |
| 5 | 2 | 16, 81 |
| 6 | 16 | 12, 18, 20, 28, 32, 44, ... |
| 7 | 1 | 64 |
| 8 | 10 | 24, 30, 40, 42, 54, 56, ... |
| 9 | 2 | 36, 100 |
| 10 | 2 | 48, 80 |
| 12 | 5 | 60, 72, 84, 90, 96 |

Exactly 3 divisors meant the square of a prime, and exactly 4 meant p * q or p^3, for every n up to 20000.

Ordered triples (a, b, c) with a * b * c = n.

| n | by the formula | by counting |
|---:|---:|---:|
| 1 | 1 | 1 |
| 6 | 9 | 9 |
| 12 | 18 | 18 |
| 36 | 36 | 36 |
| 60 | 54 | 54 |
| 360 | 180 | 180 |

Most divisors of any number up to 10^k.

| limit | most divisors |
|---:|---:|
| 100 | 12 |
| 10000 | 64 |
| 1000000 | 240 |
| 1000000000 | 1344 |
| 1000000000000 | 6720 |
| 1000000000000000000 | 103680 |

The shape search matched the sieve for every limit tried up to 20000.
