Edge weights: each node shows the weight of the edge to its parent.

| v | parent | edge weight | depth | weighted depth |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 0 | 0 | 0 | 0 |
| 2 | 1 | 4 | 1 | 4 |
| 3 | 1 | 1 | 1 | 1 |
| 4 | 2 | 2 | 2 | 6 |
| 5 | 2 | 7 | 2 | 11 |
| 6 | 3 | 3 | 2 | 4 |
| 7 | 6 | 5 | 3 | 9 |
| 8 | 7 | 6 | 4 | 15 |

For 8 and 5 the LCA is 1. Edges: 4 + 2 - 0 = 6. Weight: 15 + 11 - 0 = 26.
