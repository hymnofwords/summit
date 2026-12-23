```output
| free edges (share of all edges) | graphs tried | ordinary BFS gives wrong distances | 0-1 BFS gives wrong distances |
|---:|---:|---:|---:|
| 10% | 3000 | 723 | 0 |
| 30% | 3000 | 1515 | 0 |
| 50% | 3000 | 1868 | 0 |
| 70% | 3000 | 1977 | 0 |
| 90% | 3000 | 2072 | 0 |

| nodes | edges | free edges | times a node is taken, 0-1 rule | times a node is taken, everything at the back |
|---:|---:|---:|---:|---:|
| 100000 | 400000 | 20% | 108224 | 233217 |
| 100000 | 400000 | 50% | 129972 | 315139 |
| 100000 | 400000 | 80% | 114864 | 217496 |

Counting every edge as 1 is wrong as soon as free edges exist. Putting every node at the back still ends with the right distances, because a node is queued again whenever it improves, but it may take nodes out of the queue more often. The 0-1 rule takes each node out about once.
```

Exit code: 0
