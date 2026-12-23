| i | a[i] | P[i + 1] (binary) | P[i + 1] |
|---:|---:|---|---:|
| 0 | 5 | 101 | 5 |
| 1 | 3 | 110 | 6 |
| 2 | 6 | 000 | 0 |
| 3 | 2 | 010 | 2 |
| 4 | 7 | 101 | 5 |
| 5 | 1 | 100 | 4 |
| 6 | 4 | 000 | 0 |

| range | by loop | by prefixes |
|---|---:|---|
| [0, 7) | 0 | 0 ^ 0 = 0 |
| [1, 4) | 7 | 2 ^ 5 = 7 |
| [2, 6) | 2 | 4 ^ 6 = 2 |
| [3, 3) | 0 | 0 ^ 0 = 0 |
| [4, 5) | 7 | 5 ^ 2 = 7 |

Prefix values of 3 5 6 3 5 6 1: 0 3 6 0 3 6 0 1

Stretches with xor 0: 5, longest length 6.

Three updates on 8 cells that start at 0: xor 5 on cells 1..4, xor 3 on cells 3..6, xor 8 on cells 0..7.

| cell | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 
|---|---|---|---|---|---|---|---|---|
| value | 8 | 13 | 13 | 14 | 14 | 11 | 11 | 8 | 
| D | 8 | 5 | 0 | 3 | 0 | 5 | 0 | 3 | 

Range xors, zero-xor stretches and xor updates matched double loops on 3000 random arrays.
