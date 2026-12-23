| edge read | list of 1 | list of 2 | list of 3 | list of 4 | list of 5 |
|:---:|:---|:---|:---|:---|:---|
| 1-2 | [2] | [1] | [] | [] | [] |
| 1-3 | [2,3] | [1] | [1] | [] | [] |
| 2-3 | [2,3] | [1,3] | [1,2] | [] | [] |
| 3-4 | [2,3] | [1,3] | [1,2,4] | [3] | [] |
| 4-5 | [2,3] | [1,3] | [1,2,4] | [3,5] | [4] |

Each edge is written twice, so the lists hold 10 entries for 5 edges.
To visit the neighbours of node 3: read its list, which is 3 entries long.
