start 11010: pairs (a 1 somewhere before a 0) = 5.

| move | swap at | string after | pairs left |
|---:|---|---|---:|
| 1 | places 2 and 3 | 10110 | 4 |
| 2 | places 1 and 2 | 01110 | 3 |
| 3 | places 4 and 5 | 01101 | 2 |
| 4 | places 3 and 4 | 01011 | 1 |
| 5 | places 2 and 3 | 00111 | 0 |

5 moves, and the pair count dropped by exactly one each time. No sequence can do better, because no single swap removes two pairs.
