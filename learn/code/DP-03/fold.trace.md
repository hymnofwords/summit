Word GGAAAUUCC (positions 0 to 8), gap 2 (a tie needs j - i > 2). ties[l][r] = most ties inside letters l..r.

| l \ r | 0 (G) | 1 (G) | 2 (A) | 3 (A) | 4 (A) | 5 (U) | 6 (U) | 7 (C) | 8 (C) |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 (G) | 0 | 0 | 0 | 0 | 0 | 1 | 1 | 2 | 3 |
| 1 (G) |  | 0 | 0 | 0 | 0 | 1 | 1 | 2 | 2 |
| 2 (A) |  |  | 0 | 0 | 0 | 1 | 1 | 1 | 1 |
| 3 (A) |  |  |  | 0 | 0 | 0 | 1 | 1 | 1 |
| 4 (A) |  |  |  |  | 0 | 0 | 0 | 0 | 0 |
| 5 (U) |  |  |  |  |  | 0 | 0 | 0 | 0 |
| 6 (U) |  |  |  |  |  |  | 0 | 0 | 0 |
| 7 (C) |  |  |  |  |  |  |  | 0 | 0 |
| 8 (C) |  |  |  |  |  |  |  |  | 0 |

The most ties: 3. Walking back from (0, 8):

- (0, 8): tie letter 0 (G) with letter 8 (C)
- (1, 7): tie letter 1 (G) with letter 7 (C)
- (2, 6): letter 2 stays free
- (3, 6): tie letter 3 (A) with letter 6 (U)
- (4, 5): letter 4 stays free
