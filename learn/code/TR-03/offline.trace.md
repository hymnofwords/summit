Queries (4, 5), (4, 8), (7, 8). Nodes are finished in the order below; a query is answered when its second end finishes.

| finished node | answered | answer | then it joins |
|:---:|:---:|:---:|:---:|
| 4 | | | 2 |
| 5 | (4, 5) | 2 | 2 |
| 2 | | | 1 |
| 8 | (4, 8) | 1 | 7 |
| 7 | (7, 8) | 7 | 6 |
| 6 | | | 3 |
| 3 | | | 1 |
| 1 | | | |
