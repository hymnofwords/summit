Searching for 23:

| Round | lo | hi | mid = lo + (hi − lo) / 2 | a[mid] | Decision |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 9 | 4 | 16 | 16 < 23, so the target can only be to the right: lo = 5 |
| 2 | 5 | 9 | 7 | 56 | 56 > 23, so the target can only be to the left: hi = 6 |
| 3 | 5 | 6 | 5 | 23 | 23 = 23: found at index 5 |

Searching for 40:

| Round | lo | hi | mid = lo + (hi − lo) / 2 | a[mid] | Decision |
|---:|---:|---:|---:|---:|---|
| 1 | 0 | 9 | 4 | 16 | 16 < 40, so the target can only be to the right: lo = 5 |
| 2 | 5 | 9 | 7 | 56 | 56 > 40, so the target can only be to the left: hi = 6 |
| 3 | 5 | 6 | 5 | 23 | 23 < 40, so the target can only be to the right: lo = 6 |
| 4 | 6 | 6 | 6 | 38 | 38 < 40, so the target can only be to the right: lo = 7 |
| 5 | 7 | 6 | — | — | lo > hi: the range is empty, so 40 is not in the array |

