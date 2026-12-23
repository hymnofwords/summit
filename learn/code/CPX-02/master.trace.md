The recursion tree of T(n) = 2 T(n/2) + n for n = 16, and of T(n) = 3 T(n/2) + n.

| level | problem size | calls (2 children) | work on level | calls (3 children) | work on level |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 16 | 1 | 16 | 1 | 16 |
| 1 | 8 | 2 | 16 | 3 | 24 |
| 2 | 4 | 4 | 16 | 9 | 36 |
| 3 | 2 | 8 | 16 | 27 | 54 |
| 4 | 1 | 16 | 16 | 81 | 81 |

Totals: 80 with two children (every level costs 16), 211 with three (levels grow by 3/2).
