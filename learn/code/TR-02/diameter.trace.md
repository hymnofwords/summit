Roads: 1-2, 1-3, 2-4, 2-5, 5-6, 5-7, 3-8, 8-9. Start the first pass at town 4 (any town would do).

| town | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| pass 1: distance from 4 | 2 | 1 | 3 | 0 | 2 | 3 | 3 | 4 | 5 |
| pass 2: distance from 9 | 3 | 4 | 2 | 5 | 5 | 6 | 6 | 1 | 0 |

Pass 1 ends at town 9 (distance 5), the farthest town from 4. Pass 2 starts there and ends at town 6 (distance 6). The diameter is 6 roads.

The path walked back from 6 to 9: 6 - 5 - 2 - 1 - 3 - 8 - 9. Its middle is town 1, the centre.

The same answer by dynamic programming, root 1. Heights are measured in roads; `through` is the longest path whose highest town is the one in the row.

| town | children | longest chain down (height) | two longest chains from its children | longest path with this town on top |
|:---:|:---|:---:|:---|:---:|
| 9 | none | 0 | none | 0 |
| 7 | none | 0 | none | 0 |
| 6 | none | 0 | none | 0 |
| 8 | 9 | 1 | 1 | 1 |
| 5 | 6, 7 | 1 | 1 and 1 | 2 |
| 4 | none | 0 | none | 0 |
| 3 | 8 | 2 | 2 | 2 |
| 2 | 4, 5 | 2 | 2 and 1 | 3 |
| 1 | 2, 3 | 3 | 3 and 3 | 6 |

The largest value in the last column is 6, which agrees with the two passes. It sits at town 1: the two longest chains below town 1 go through 2 and through 3 and each has 3 roads.
