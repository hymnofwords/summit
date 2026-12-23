| n | digits (right to left) | digit sum | digit count | reversed |
|---:|---|---:|---:|---:|
| 0 | 0 | 0 | 1 | 0 |
| 7 | 7 | 7 | 1 | 7 |
| 120 | 0 2 1 | 3 | 3 | 21 |
| 9045 | 5 4 0 9 | 18 | 4 | 5409 |
| 1000000000000000000 | 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1 | 1 | 19 | 1 |

Casting out nines: a number and its digit sum leave the same remainder when divided by 9.

| n | digit sum | n mod 9 | digit sum mod 9 | digital root |
|---:|---:|---:|---:|---:|
| 38 | 11 | 2 | 2 | 2 |
| 99 | 18 | 0 | 0 | 9 |
| 12345 | 15 | 6 | 6 | 6 |
| 987654321 | 45 | 0 | 0 | 9 |

The digital-root formula matched the loop for every n up to 100000.

Palindromic numbers up to 100000: 1098

Smallest number with a given length and digit sum.

| length | digit sum | smallest number |
|---:|---:|---|
| 3 | 20 | 299 |
| 4 | 1 | 1000 |
| 2 | 18 | 99 |
| 3 | 27 | 999 |
| 2 | 19 | impossible |
| 1 | 0 | 0 |
| 3 | 0 | impossible |

The greedy answer matched a search over every number of up to 5 digits.
