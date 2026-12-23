roads: 1-2, 1-3, 2-4, 3-4, 3-5, 4-6, 5-6, 6-7; node 8 has no road; start at 1

| take from queue | its neighbours | newly found (distance) | queue after |
|:---:|:---|:---|:---|
| 1 | 2, 3 | 2 (1), 3 (1) | 2 3 |
| 2 | 1, 4 | 4 (2) | 3 4 |
| 3 | 1, 4, 5 | 5 (2) | 4 5 |
| 4 | 2, 3, 6 | 6 (3) | 5 6 |
| 5 | 3, 6 | none | 6 |
| 6 | 4, 5, 7 | 7 (4) | 7 |
| 7 | 6 | none | empty |

Distances from node 1, nodes 1 to 8: 0 1 1 2 2 3 4 -1 
The queue always holds nodes of at most two different distances, in increasing order; node 8 was never reached, so it keeps -1.
