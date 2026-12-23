directed edges, in input order: 3->1  1->2  3->4  1->3  2->4  3->2  

**Step 1: count the edges that leave each node** (stored one place to the right).

| node | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|
| out-degree | 2 | 1 | 3 | 0 |

**Step 2: running totals give the first place of each node.**

| node | 1 | 2 | 3 | 4 | end |
|---|---:|---:|---:|---:|---:|
| start | 0 | 2 | 3 | 6 | 6 |

**Step 3: drop every edge into the next free place of its node.**

| edge | node | goes to place | the array after the step |
|:---:|:---:|---:|:---|
| 3->1 | 3 | 3 | . . . 1 . . |
| 1->2 | 1 | 0 | 2 . . 1 . . |
| 3->4 | 3 | 4 | 2 . . 1 4 . |
| 1->3 | 1 | 1 | 2 3 . 1 4 . |
| 2->4 | 2 | 2 | 2 3 4 1 4 . |
| 3->2 | 3 | 5 | 2 3 4 1 4 2 |

Neighbours of node 3: places 3 to 5 of the array: 1 4 2 (in the order the edges were given).
