```output
| shape (100000 nodes, 1000 random queries) | average depth of a node | average steps per query | largest steps in one query |
|:---|---:|---:|---:|
| path | 49999.5 | 67513.2 | 99986 |
| random (parent is a random earlier node) | 11.0 | 23.3 | 39 |
| complete binary tree | 14.7 | 30.4 | 34 |
| long and thin (parent is one of the last three) | 25035.7 | 32716.8 | 50080 |
```

Exit code: 0
