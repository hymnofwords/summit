grid:

| 1 | 2 | -3 | 4 |
|---:|---:|---:|---:|
| -5 | 6 | 1 | -2 |
| 2 | -1 | 5 | 3 |

best[r][c] = cell + the better of (above, left):

| 1 | 3 | 0 | 4 |
|---:|---:|---:|---:|
| -4 | 9 | 10 | 8 |
| -2 | 8 | 15 | 18 |

Best route sum: 18. Route found by walking back from the corner: (1,1)=1 (1,2)=2 (2,2)=6 (2,3)=1 (3,3)=5 (3,4)=3
