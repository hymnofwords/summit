| step | recursion (leave out first) | mask | binary | by bitmask |
|---:|---|---:|:---:|---|
| 1 | {} | 0 | 000 | {} |
| 2 | {2} | 1 | 001 | {0} |
| 3 | {1} | 2 | 010 | {1} |
| 4 | {1, 2} | 3 | 011 | {0, 1} |
| 5 | {0} | 4 | 100 | {2} |
| 6 | {0, 2} | 5 | 101 | {0, 2} |
| 7 | {0, 1} | 6 | 110 | {1, 2} |
| 8 | {0, 1, 2} | 7 | 111 | {0, 1, 2} |

both methods give the same 2^n subsets for every n from 0 to 10

| n (numbers 1 to n) | limit | subsets with sum at most limit | calls with pruning | calls without pruning |
|---:|---:|---:|---:|---:|
| 10 | 10 | 43 | 415 | 2047 |
| 16 | 20 | 360 | 4957 | 131071 |
| 20 | 25 | 886 | 15975 | 2097151 |

items (weight, value): (4, 7) (3, 4) (5, 9) (2, 3) (6, 10) 
| weight limit | best value |
|---:|---:|
| 0 | 0 |
| 2 | 3 |
| 5 | 9 |
| 8 | 13 |
| 10 | 17 |
| 20 | 33 |
