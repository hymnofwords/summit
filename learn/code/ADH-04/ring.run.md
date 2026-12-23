```output
| n | circles read from 1 | of which every neighbour is within 2 | first in dictionary order |
|---:|---:|---:|---|
| 3 | 2 | 2 | 1 2 3 |
| 4 | 6 | 2 | 1 2 4 3 |
| 5 | 24 | 2 | 1 2 4 5 3 |
| 6 | 120 | 2 | 1 2 4 6 5 3 |
| 7 | 720 | 2 | 1 2 4 6 7 5 3 |
| 8 | 5040 | 2 | 1 2 4 6 8 7 5 3 |
| 9 | 40320 | 2 | 1 2 4 6 8 9 7 5 3 |
| 10 | 362880 | 2 | 1 2 4 6 8 10 9 7 5 3 |

Valid circles are rare, yet the first one always has the same shape: climb through the evens, come back through the odds.
```

Exit code: 0
