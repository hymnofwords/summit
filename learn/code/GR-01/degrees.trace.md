5 nodes, 5 edges; the last one, 2-2, is a loop

| edge read | degree of 1 | 2 | 3 | 4 | 5 | sum of degrees | 2 x edges so far |
|:---:|---:|---:|---:|---:|---:|---:|---:|
| 1-2 | 1 | 1 | 0 | 0 | 0 | 2 | 2 |
| 1-3 | 2 | 1 | 1 | 0 | 0 | 4 | 4 |
| 2-3 | 2 | 2 | 2 | 0 | 0 | 6 | 6 |
| 3-4 | 2 | 2 | 3 | 1 | 0 | 8 | 8 |
| 2-2 | 2 | 4 | 3 | 1 | 0 | 10 | 10 |

Largest degree 4 (node 2: the edges 1-2 and 2-3 plus the loop counted twice). Isolated nodes: 1 (node 5). Sum 10 = 2 x 5.
