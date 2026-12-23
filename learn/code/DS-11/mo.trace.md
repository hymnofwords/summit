Values 1 2 1 3 2 3 at positions 0 to 5, four queries, blocks of 2.

| query (l, r) | left moves | right moves | distinct values |
|:---:|:---:|:---:|:---:|
| (1, 2) | 1 | 3 | 2 |
| (0, 3) | 1 | 1 | 3 |
| (2, 5) | 2 | 2 | 3 |
| (4, 5) | 2 | 0 | 2 |

Total pointer moves: 12.
