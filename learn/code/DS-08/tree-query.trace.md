| Visit | Depth | Node k | Covers | Case | Returns |
|---:|---:|---:|---|---|---:|
| 1 | 0 | 1 | [0, 7] | partly: ask both children | (sum of the two below) |
| 2 | 1 | 2 | [0, 3] | partly: ask both children | (sum of the two below) |
| 3 | 2 | 4 | [0, 1] | outside | 0 |
| 4 | 2 | 5 | [2, 3] | inside: use the total | 11 |
| 5 | 1 | 3 | [4, 7] | partly: ask both children | (sum of the two below) |
| 6 | 2 | 6 | [4, 5] | inside: use the total | 6 |
| 7 | 2 | 7 | [6, 7] | partly: ask both children | (sum of the two below) |
| 8 | 3 | 14 | [6, 6] | inside: use the total | 8 |
| 9 | 3 | 15 | [7, 7] | outside | 0 |

sum(2, 6) = 25, found with 9 visits. Check: 2 + 9 + 5 + 1 + 8 = 25.
