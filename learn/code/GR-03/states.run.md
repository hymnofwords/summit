```output
| breaks allowed k | states in all | states the search visited | fewest steps |
|---:|---:|---:|---:|
| 0 | 3600 | 2687 | 124 |
| 1 | 7200 | 6275 | 118 |
| 2 | 10800 | 9875 | 118 |
| 4 | 18000 | 17075 | 118 |
| 8 | 32400 | 31475 | 118 |
| 16 | 61200 | 60275 | 118 |

The state count grows in step with k, so a search over (cell, breaks used) costs about k + 1 times as much as a plain search. The answer can only get smaller, and it stops improving once a straight route exists.
```

Exit code: 0
