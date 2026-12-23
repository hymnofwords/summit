prefix products: 1, 2, 6, 24 mod 13 = 11, 120 mod 13 = 3 -> 1 2 6 11 3 

the only power: inverse of 3 is 9

| i | number | inverse = invAll * prefix[i] | invAll after peeling the number off |
|---:|---:|---:|---:|
| 3 | 5 | 8 (check: 5 * 8 = 40 = 1 mod 13) | 6 |
| 2 | 4 | 10 (check: 4 * 10 = 40 = 1 mod 13) | 11 |
| 1 | 3 | 9 (check: 3 * 9 = 27 = 1 mod 13) | 7 |
| 0 | 2 | 7 (check: 2 * 7 = 14 = 1 mod 13) | 1 |
