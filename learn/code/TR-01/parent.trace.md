edges: 3-1, 2-5, 1-2, 6-3, 2-4, 3-7

| step | node taken | neighbours (parent skipped) | stack afterwards | parent of 1..7 (0 = none yet) |
|---:|---:|:---|:---|:---|
| 1 | 1 | 3, 2 | [3, 2] | 0 1 1 0 0 0 0 |
| 2 | 2 | 5, 4 | [3, 5, 4] | 0 1 1 2 2 0 0 |
| 3 | 4 | none | [3, 5] | 0 1 1 2 2 0 0 |
| 4 | 5 | none | [3] | 0 1 1 2 2 0 0 |
| 5 | 3 | 6, 7 | [6, 7] | 0 1 1 2 2 3 3 |
| 6 | 7 | none | [6] | 0 1 1 2 2 3 3 |
| 7 | 6 | none | [] | 0 1 1 2 2 3 3 |

Ancestors of node 7 by climbing: 7 -> 3 -> 1
