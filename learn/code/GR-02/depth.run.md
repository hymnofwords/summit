```output
| shape | nodes | recursion depth of a true depth-first search | largest explicit stack (mark when pushed) |
|:---|---:|---:|---:|
| path 1-2-...-n | 100000 | 100000 | 1 |
| star around node 1 | 100000 | 2 | 99999 |
| random tree (each node joins an earlier one) | 100000 | 29 | 25 |
| binary tree (node i joins i / 2) | 100000 | 17 | 16 |
| grid 316 by 316 (roads between neighbouring cells) | 99856 | 99856 | 49770 |
```

Exit code: 0
