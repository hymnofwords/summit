a = 1000000006, b = 1000000005, c = 1000000004

| Computation | Result |
|---|---:|
| a x b in 32 bits, then mod | 923446814 |
| a x b in 64 bits, then mod | 2 |
| a x b x c in 64 bits, then mod | 71805646 |
| (a x b mod p) x c mod p | 1000000001 |

a x b = 1000000011000000030 fits in 64 bits (limit 9223372036854775807); a x b x c is about 10^27.
