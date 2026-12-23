edges: 1-2, 1-3, 2-4, 2-5, 3-6, 3-7

| node | neighbours | children if node 1 is the root | children if node 5 is the root |
|---:|:---|:---|:---|
| 1 | 2, 3 | 2, 3 | 3 |
| 2 | 1, 4, 5 | 4, 5 | 1, 4 |
| 3 | 1, 6, 7 | 6, 7 | 6, 7 |
| 4 | 2 | none (a leaf) | none (a leaf) |
| 5 | 2 | none (a leaf) | 2 |
| 6 | 3 | none (a leaf) | none (a leaf) |
| 7 | 3 | none (a leaf) | none (a leaf) |

Leaves with root 1: 4, 5, 6, 7. Leaves with root 5: 4, 6, 7. The shape is the same; only the direction "down" changed.
