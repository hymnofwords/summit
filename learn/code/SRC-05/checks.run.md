```output
| numbers to choose from | one by one (worst case) | binary search |
|---:|---:|---:|
| 1000 | 1000 | 10 |
| 1000000 | 1000000 | 20 |
| 1000000000 | 1000000000 | 30 |
| 1000000000000 | 1000000000000 | 40 |
| 1000000000000000000 | 1000000000000000000 | 60 |

| real range width | wanted accuracy | rounds needed (width / 2^rounds <= accuracy) |
|---:|---:|---:|
| 1000 | 0.001 | 20 |
| 1e+06 | 1e-06 | 40 |
| 1e+09 | 1e-06 | 50 |
| 1e+09 | 1e-09 | 60 |
```

Exit code: 0
